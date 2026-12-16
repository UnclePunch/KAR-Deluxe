/*---------------------------------------------------------------------------*
    Entrypoint for the music_settings module.

 *---------------------------------------------------------------------------*/

#include "hoshi/settings.h"
#include "hoshi/mod.h"

#include "wide.h"
#include "gamehud.h"
#include "menu.h"

#include "starpole/starpole.h"

StarpoleExport *starpole_export = 0;

WideExport wide_export = {
    .HUDAdjust_Element = HUDAdjust_Element,
    .HUDAdjust_Camera = HUDAdjust_Camera,
    .Wide_GetAspectMult = Wide_GetAspectMult,
    .CObj_AdjustWideOrtho = CObj_AdjustWideOrtho,
};

void OnBoot()
{
    Wide_Init();
    HUDAdjust_Init();
    MainMenuAdjust_Init();

    Hoshi_ExportMod((void *)&wide_export);

    return;
}

void OnSaveLoaded()
{
    starpole_export = (StarpoleExport *)Hoshi_ImportMod("Starpole Communication", 1, 0);
    
    // set aspect ratio
    if (starpole_export && starpole_export->dolphin_data) 
        *stc_cobj_aspect = ORIG_ASPECT * starpole_export->dolphin_data->aspect_mult;
}

void OnSceneChange()
{
    Wide_CreatePillarbox();
}
void On3DLoadStart()
{
    Wide_On3DLoadStart();
    return;
}
void On3DLoadEnd()
{
    Wide_CreateDebugHUDGObj();
}

extern WideKind wide_kind;

OptionDesc mod_settings = {
    .name = "Aspect Ratio",
    .description = "Adjust the width of the screen.",
    .pri = MENUPRI_LOW,
    .kind = OPTKIND_VALUE,
    .val = (int *)&wide_kind,
    .value_num = 5,
    .value_names = (char *[]){"4:3", "16:9", "16:10", "21:9", "32:9",},
    .on_change = Wide_OnOptionChange,
};

ModCredit *mod_credits[] = {
    &(ModCredit) {
        .role = "UI Adjustments",
        .names = (char *[]){ "VirtualTurtle", NULL },
    },
    NULL,
};

ModDesc mod_desc = {
    .name = "Widescreen",
    .author = "UnclePunch",
    .version.major = WIDE_VERSION_MAJOR,
    .version.minor = WIDE_VERSION_MINOR,
    .affects_gameplay = false,
    .credits = mod_credits,
    .option_desc = &mod_settings,
    .OnBoot = OnBoot,
    .OnSaveLoaded = OnSaveLoaded,
    .OnSceneChange = OnSceneChange,
    .On3DLoadStart = On3DLoadStart,
    .On3DLoadEnd = On3DLoadEnd,
};