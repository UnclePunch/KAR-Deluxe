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

ModDesc mod_desc = {
    .name = "More Colors",
    .author = "UnclePunch",
    .version.major = 1,
    .version.minor = 1,
    .affects_gameplay = false,
    .OnBoot = OnBoot,
    .OnSaveLoaded = OnSaveLoaded,
    .On3DLoadEnd = On3DLoadEnd,
    .OnSceneChange = OnSceneChange,
    .OnPlayerSelectLoad = OnPlayerSelectLoad,
};