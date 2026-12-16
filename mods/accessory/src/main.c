#include "hoshi/mod.h"
#include "hoshi/settings.h"

#include "accessory.h"

#define VERSION_MAJOR 1
#define VERSION_MINOR 0

static AccessoryExport export = {
    .Accessory_Create = Accessory_Create,
};

void OnBoot()
{
    Hoshi_ExportMod(&export);
    Accessory_Init();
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
void On3DLoadEnd()
{
    return;
}

ModCredit *mod_credits[] = {
    &(ModCredit) {
        .role = "Melee Dynamics Port",
        .names = (char *[]){ "Ploaj", NULL },
    },
    NULL,
};

ModDesc mod_desc = {
    .name = "Accessory",
    .author = "UnclePunch",
    .version.major = VERSION_MAJOR,
    .version.minor = VERSION_MINOR,
    .affects_gameplay = false,
    .credits = mod_credits,
    .option_desc = 0,
    .OnBoot = OnBoot,
    .OnSceneChange = OnSceneChange,
    .OnSaveLoaded = OnSaveLoaded,
    .On3DLoadEnd = On3DLoadEnd,
};