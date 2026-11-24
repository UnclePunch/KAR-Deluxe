#include "hoshi/mod.h"

#include "colors.h"
#include "select_ply.h"

#include "wide/wide.h"

WideExport *g_wide_export;

// Callbacks
void OnBoot()
{
    Colors_Init();
    SelectPly_InitModelView();
    return;
}

void OnSaveLoaded()
{
    g_wide_export = Hoshi_ImportMod("Widescreen", WIDE_VERSION_MAJOR, WIDE_VERSION_MINOR);
    return;
}

void OnSceneChange()
{
    return;
}

void On3DLoadEnd()
{
    return;
}

void OnPlayerSelectLoad()
{
    SelectPly_CreateModelView();
    return;
}


ModCredit *mod_credits[] = {
    &(ModCredit) {
        .role = "Kirby Model Adjustments",
        .names = (char *[]){ "Ploaj", NULL },
    },
    &(ModCredit) {
        .role = "UI Adjustments",
        .names = (char *[]){ "TacoTikiTaco", NULL },
    },
    &(ModCredit) {
        .role = "Player Select Animation",
        .names = (char *[]){ "heynow", NULL },
    },
    NULL,
};

ModDesc mod_desc = {
    .name = "Kirby Color Expansion",
    .author = "UnclePunch",
    .version.major = 1,
    .version.minor = 1,
    .affects_gameplay = false,
    .credits = mod_credits,
    .OnBoot = OnBoot,
    .OnSaveLoaded = OnSaveLoaded,
    .On3DLoadEnd = On3DLoadEnd,
    .OnSceneChange = OnSceneChange,
    .OnPlayerSelectLoad = OnPlayerSelectLoad,
};