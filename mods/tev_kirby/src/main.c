#include "hoshi/mod.h"
#include "hoshi/settings.h"

#include "test.h"

#define VERSION_MAJOR 1
#define VERSION_MINOR 0

void OnBoot()
{
    Test_Init();
    return;
}
void OnSceneChange()
{
    return;
}
void OnSaveLoaded()
{
    return;
}

ModDesc mod_desc = {
    .name = "Test",
    .author = "UnclePunch",
    .version.major = VERSION_MAJOR,
    .version.minor = VERSION_MINOR,
    .affects_gameplay = true,
    .option_desc = 0,
    .OnBoot = OnBoot,
    .OnSceneChange = OnSceneChange,
    .OnSaveLoaded = OnSaveLoaded,
};