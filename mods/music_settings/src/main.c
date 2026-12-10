/*---------------------------------------------------------------------------*
    Entrypoint for the music_settings module.

 *---------------------------------------------------------------------------*/
#include <stddef.h>

#include "hoshi/settings.h"
#include "hoshi/mod.h"

#include "musicsettings.h"
#include "music_change.h"

#include "music/music.h"
#include "wide/wide.h"

WideExport *wide_export;
MusicExport export = {
    .SongData_PlayRandomSong = SongData_PlayRandomSong,
    .SongData_PlayRandomStageSong = SongData_PlayRandomStageSong,
};

void OnBoot()
{
    MusicSettings_Init();
    MusicChange_Init();

    Hoshi_ExportMod(&export);

    return;
}
void OnSceneChange()
{
    return;
}
void OnSaveInit()
{
    MusicSettings_SaveSetDefault();

    // get exports from widescreen mod
    wide_export = (WideExport *)Hoshi_ImportMod("Widescreen", WIDE_VERSION_MAJOR, WIDE_VERSION_MINOR);
    return;
}
void OnSaveLoaded()
{
    MusicSettings_OnSaveLoaded();
    return;
}
void OnMainMenuLoad()
{
    MainMenu_LoadMusicPrompt();
}
void On3DLoad()
{
    MusicChange_On3DLoad();
}
void On3DPauseEnd(int pauser_ply)
{
    MusicChange_Create();
}
void On3DUnpause(int pauser_ply)
{
    MusicChange_Destroy();
}

ModCredit *mod_credits[] = {
    &(ModCredit) {
        .role = "UI Design",
        .names = (char *[]){ "TacoTikiTaco", NULL },
    },
    NULL,
};

ModDesc mod_desc = {
    .name = "Music Settings",
    .author = "UnclePunch",
    .version.major = MUSIC_VERSION_MAJOR,
    .version.minor = MUSIC_VERSION_MAJOR,
    .affects_gameplay = false,
    .save_size = sizeof(struct MusicSettingsSave),
    .credits = mod_credits,
    .OnBoot = OnBoot,
    .OnSceneChange = OnSceneChange,
    .OnSaveInit = OnSaveInit,
    .OnSaveLoaded = OnSaveLoaded,
    .OnMainMenuLoad = OnMainMenuLoad,
    .On3DLoadEnd = On3DLoad,
    .On3DPauseEnd = On3DPauseEnd,
    .On3DUnpause = On3DUnpause,
};