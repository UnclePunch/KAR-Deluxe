
#include "text.h"
#include "os.h"
#include "camera.h"
#include "hsd.h"
#include "preload.h"
#include "scene.h"
#include "inline.h"
#include "audio.h"
#include "obj.h"
#include "game.h"

#include "test.h"

#include "fst/fst.h"
#include "code_patch/code_patch.h"
#include "hoshi/func.h"
#include "hoshi/settings.h"

HSD_Archive *g_archive;

void BingoResults_Enter()
{
    g_archive = Archive_LoadFile("kirby_tev.dat");
    if (!g_archive)
        return;

    HSD_SObjDesc *sobj_desc = Archive_GetPublicAddress(g_archive, "scene_data");
    if (!sobj_desc)
        return;



}
void BingoResults_Exit(void *data)
{

}
void BingoResults_Think()
{
    int down = Pad_GetDown(20);

    if (down & PAD_BUTTON_B)
    {
        SFX_Play(FGMMENU_CS_CANCEL);
        Scene_SetDirection(PAD_BUTTON_B);
        Scene_ExitMinor();
    }
}

MinorSceneDesc minor_scene = {
    .idx = -1,
    .x1 = -1,
    .cb_Load = BingoResults_Enter,
    .cb_Exit = BingoResults_Exit,
    .cb_ThinkPreGObjProc = BingoResults_Think,
    .preload_kind = 4,
};

void BingoMajor_OnEnter()
{
}
void BingoMajor_OnExitMinor()
{
    GameData *gd = Gm_GetGameData();
    int dir = Scene_GetDirection();
    int cur_minor = Scene_GetCurrentMinor();

    if (cur_minor == minor_scene.idx)
    {
        if (dir & PAD_BUTTON_B)
        {
            gd->main_menu.top_menu = MAINMENU_TOPMENU_OPTIONS;
            gd->main_menu.is_in_submenu = 1;
            gd->main_menu.cursor_val[0] = 4;
            gd->main_menu.cursor_val[1] = 0;

            Scene_SetNextMajor(MJRKIND_MENU);
            Scene_ExitMajor();
        }
    }

}
MajorSceneDesc major_desc = {
    .initial_minor_id = MNRKIND_CITYPLYSELECT,
    .cb_Enter = BingoMajor_OnEnter,
    .cb_ExitMinor = BingoMajor_OnExitMinor,
    .next_major_id = MJRKIND_MENU,
};

MajorKind Test_InstallScene()
{
    major_desc.initial_minor_id = Hoshi_InstallMinorScene(&minor_scene);
    Hoshi_InstallMajorScene(&major_desc);

    Hoshi_SetBootScene(major_desc.major_id, 255);
}

void Test_Init()
{
    Test_InstallScene();
}