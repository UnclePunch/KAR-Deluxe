#include "hoshi/mod.h"

#include "colors.h"
#include "select_ply.h"


// Callbacks
void OnBoot()
{
    Colors_Init();
    SelectPly_InitModelView();
    return;
}

void OnSaveLoaded()
{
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
    NULL,
};

ModDesc mod_desc = {
    .name = "More Colors",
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