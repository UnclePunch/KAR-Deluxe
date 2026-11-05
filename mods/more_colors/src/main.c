#include "hoshi/mod.h"

#include "colors.h"
#include "shuffle.h"

// Callbacks
void OnBoot()
{
    // Colors_Init();
    Colors_InitColorShuffler();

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
    Colors_CreateColorShuffler();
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