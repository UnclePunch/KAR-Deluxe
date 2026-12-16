#include "hoshi/mod.h"
#include "hoshi/settings.h"

#include "wide/wide.h"

#include "motion.h"

#define VERSION_MAJOR 1
#define VERSION_MINOR 0

extern int tilt_disabled;
extern int fovspeed_disabled;
extern int shake_disabled;
extern int fov_level;
extern int rotate_level;
extern int border_enabled;

WideExport *wide_export = 0;

OptionDesc mod_settings = {
    // Menu
    .name = "Motion Settings",
    .description = "Reduce camera motion.",
    .pri = MENUPRI_HIGH,
    .kind = OPTKIND_MENU,
    .menu_ptr = &(MenuDesc){
        .option_num = 6,
        .options =
            {
                &(OptionDesc){
                    .name = "Camera Tilt",
                    .description = "Steering tilts the camera.",
                    .kind = OPTKIND_VALUE,
                    .val = &tilt_disabled,
                    .value_num = 2,
                    .value_names = (char *[]){
                        "On",
                        "Off",
                    },
                },
                &(OptionDesc){
                    .name = "Camera Shake",
                    .description = "Camera shakes during gameplay.",
                    .kind = OPTKIND_VALUE,
                    .val = &shake_disabled,
                    .value_num = 2,
                    .value_names = (char *[]){
                        "On",
                        "Off",
                    },
                },
                &(OptionDesc){
                    .name = "Speed Effects",
                    .description = "Field of view changes during gameplay.",
                    .kind = OPTKIND_VALUE,
                    .val = &fovspeed_disabled,
                    .value_num = 2,
                    .value_names = (char *[]){
                        "On",
                        "Off",
                    },
                },
                &(OptionDesc){
                    .name = "Rotation Speed",
                    .description = "How quickly the camera turns.",
                    .kind = OPTKIND_VALUE,
                    .val = &rotate_level,
                    .value_num = 5,
                    .value_names = (char *[]){
                        "Very Slow",
                        "Slow",
                        "Normal",
                        "Fast",
                        "Very Fast",
                    },
                },
                &(OptionDesc){
                    .name = "Field of View",
                    .description = "The width of your view.",
                    .kind = OPTKIND_VALUE,
                    .val = &fov_level,
                    .value_num = 3,
                    .value_names = (char *[]){
                        "Low",
                        "Normal",
                        "High",
                    },
                },
                &(OptionDesc){
                    .name = "Border",
                    .description = "Place a border onscreen.",
                    .kind = OPTKIND_VALUE,
                    .val = &border_enabled,
                    .value_num = 2,
                    .value_names = (char *[]){
                        "Off",
                        "On",
                    },
                },
            },
    },
};

void OnBoot()
{
    return;
}
void OnSceneChange()
{

    return;
}
void OnSaveLoaded()
{
    // get exports from widescreen mod
    wide_export = (WideExport *)Hoshi_ImportMod("Widescreen", WIDE_VERSION_MAJOR, WIDE_VERSION_MINOR);

    Motion_Init();

    return;
}
void On3DLoadEnd()
{
    Motion_BorderCreate();
}
void On3DPauseEnd(int pause_ply)
{
}

ModDesc mod_desc = {
    .name = "Motion Settings",
    .author = "UnclePunch",
    .version.major = VERSION_MAJOR,
    .version.minor = VERSION_MINOR,
    .affects_gameplay = false,
    .option_desc = &mod_settings,
    .OnBoot = OnBoot,
    .OnSceneChange = OnSceneChange,
    .OnSaveLoaded = OnSaveLoaded,
    .On3DLoadEnd = On3DLoadEnd,
    .On3DPauseEnd = On3DPauseEnd,
};