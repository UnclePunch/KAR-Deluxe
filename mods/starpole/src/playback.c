#include "datatypes.h"
#include "os.h"
#include "inline.h"
#include "scene.h"
#include "hoshi/func.h"

#include "playback.h"
#include "replay.h"
#include "starpole.h"
#include "dolphin.h"

#include "code_patch/code_patch.h"

extern StarpoleBuffer *starpole_buf;
extern StarpoleDataDolphin *dolphin_data;
OSThread playback_thread;
int g_is_entering_playback = false;            // used to detect a playback -> playback sequence. we spoof the major scene for conditional paths in 3d_minorload
int SetNextMajor_orig_instruction = 0;

MajorSceneDesc playback_major_desc = {
    .major_id = -1,
    .next_major_id = MJRKIND_MENU,
    .initial_minor_id = MNRKIND_3D,
    .cb_Enter = PlaybackMajor_Enter,
    .cb_ExitMinor = PlaybackMajor_ExitMinor,
};
MinorSceneDesc playback_minor_desc = {
    .idx = 0,
    .x1 = -1,
    .x2 = 1,
    .cb_Load = PlaybackMinor_Load,
    .cb_Exit = (void *)0x80014d5c,
    .cb_ThinkPreGObjProc = (void *)0x8001528c,
    .cb_ThinkPostGObjProc = 0,
    .cb_ThinkPostGObjProc2 = (void *)0x800152ac,
    .cb_ThinkPreRender = 0,
    .cb_ThinkPostRender = 0,
    .preload_kind = 4,
};

// EXI Function
int Playback_CheckForMatch()
{
    // request data
    if (Starpole_Imm(STARPOLE_CMD_CHECKPLAYBACK, 0) > 0)
        return 1;

    return 0;
}

// Thread
void Playback_Listen()
{
    if (!Starpole_IsPresent() || !REPLAY_ENABLE || (Dolphin_IsNetplay() && !DOLPHIN_DEBUG))
        return;

    if (Playback_CheckForMatch())
    {
        SFX_Play(FGMMENU_CS_KETTEI);

        BGM_Stop();

        // this is setting up to exit whatever scene we're in
        Scene_SetNextMajor(playback_major_desc.major_id);
        Scene_SetDirection(PAD_BUTTON_B);
        Scene_ExitMinor();
        Scene_ExitMajor();

        // stub out the SetNextMajor function so no MinorExit can change the scene before we get there
        SetNextMajor_orig_instruction = *(int *)Scene_SetNextMajor;
        CODEPATCH_REPLACEINSTRUCTION(Scene_SetNextMajor, 0x4e800020); 

        // Gm_GetGameData()->city_kind = 5;     // spoofing this as InCity so 3D_MinorExit clears the cache 
        g_is_entering_playback = true;
    }
}

// Scene
int Playback_IsMajor()
{
    return (Scene_GetCurrentMajor() == playback_major_desc.major_id);
}
void PlaybackMajor_Enter()
{
    // setup to enter the 3d minor
    Scene_SetNextMinor(MNRKIND_3D);

    // restore SetNextMajor
    CODEPATCH_REPLACEINSTRUCTION(Scene_SetNextMajor, SetNextMajor_orig_instruction); 

    g_is_entering_playback = false;
}
void PlaybackMajor_ExitMinor()
{
    // ignore if we're coming from a playback scene
    if (g_is_entering_playback)
        return;                     // dont do anything, the code in Playback_Listen will handle it all                           

    int dir = Scene_GetDirection();
    switch (dir)
    {
        case (PAD_BUTTON_B):
        Scene_SetNextMajor(MJRKIND_MENU);
        Scene_ExitMajor();
        break;
    }

}
void PlaybackMinor_Load()
{
    void (*MinorLoad_3D)() = (void *)0x8001442c;
    MinorLoad_3D();
}

void Playback_On3DLoad()
{
    // skip if not in the playback major
    if (!Playback_IsMajor())
        return;

    void (*Preload_CopyQueuedFields)() = (void *)0x800753a0;
    int (*Preload_DefragHeapWithCallback)(PreloadHeapKind kind, void (*cb)(), PreloadHeapKind r5) = (void *)0x800589e4;
    int (*Preload_SyncFreeUnneededEntries)(PreloadHeapKind kind) = (void *)0x80072a28;

    // the code gated by the value @ 80015218 when exiting the 3d scene
    // invalidates the preload cache and makes the game reload them next
    // time they're needed. this bit of code doesnt run when exiting stadium.
    // we can start a replay while a stadium was in progress, so to fix
    // this we just copied what the code is doing and execute it here lol.
    // 
    // tbh i dont fully understand why i need the stuff before Preload_Update() but it
    // didnt work without it.
    // 
    // without doing this, the heap would defrag while containing relocated dat files (bad)
    PreloadFields fields;
    memcpy(&fields, &stc_preload_table->queued.fields, sizeof(fields));
    Preload_CopyQueuedFields();
    stc_preload_table->queued.fields.is_cache_alloc1 = fields.is_cache_alloc1;
    stc_preload_table->queued.fields.is_cache_alloc2 = fields.is_cache_alloc2;
    Preload_Update();
    Preload_SyncFreeUnneededEntries(PRELOADHEAPKIND_ALLM);

    if (Replay_ReqMatch())
    {
        Preload_SetGrKind(starpole_buf->match.stage_kind);
        Preload_Update();
    }
}
void Playback_Init()
{
    if (!REPLAY_ENABLE)
        return;
        
    // Hoshi_InstallMinorScene(&playback_minor_desc);
    // playback_major_desc.initial_minor_id = playback_minor_desc.idx;

    Hoshi_InstallMajorScene(&playback_major_desc);
}