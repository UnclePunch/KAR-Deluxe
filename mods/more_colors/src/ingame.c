
#include "os.h"
#include "hsd.h"
#include "preload.h"
#include "scene.h"
#include "inline.h"
#include "game.h"
#include "hud.h"
#include <string.h>

#include "colors.h"
#include "airride.h"
#include "code_patch/code_patch.h"
#include "ingame.h"

#include "hoshi/func.h"
#include "hoshi/settings.h"

extern KirbyColor g_kirby_colors_default[];
extern int g_kirby_colors_default_num;

HSD_Archive *g_ifall_splitscreen_archive;
JOBJSet **g_ScInfDamageP_scene_models;
HSD_Archive *g_ifall_main_archive;
JOBJSet **g_ScInfPlicon_scene_models;
JOBJSet **g_ScInfMapkirby4_scene_models;

GXColor stc_cpu_ui_color = {153, 153, 153, 255};

//////////////////
// Player Model //
//////////////////

void KirbyModel_ApplyColors(RiderData *rd)
{
    Colors_ApplyToModel(rd->gobj->hsd_object, KIRBYMODEL_RDKIRBY, rd->color_idx);
    return;
}
CODEPATCH_HOOKCREATE(0x801a5d38, "mr 3,31\n\t", KirbyModel_ApplyColors, "", 0)
CODEPATCH_HOOKCREATE(0x80198e28, "mr 3,27\n\t", KirbyModel_ApplyColors, "", 0)

void Machine_GetArrowColor(GOBJ *rider_gobj, GXColor *out)
{
    RiderData *rp = rider_gobj->userdata;

    *out = g_kirby_colors_default[Select_ColorToAnim(rp->color_idx)].game_hud;
}

/////////
// HUD //
/////////

void HUD_IndexCustomIfAllFiles()
{
    int ply_view_num = Gm_GetPlyViewNum();

    u8 ply_num = 1;
    char *ply_num_char = "";
    if (ply_view_num == 2)
    {
        ply_num = 2;
        ply_num_char = "2";
    }
    else if (ply_view_num > 3)
    {
        ply_num = 4;
        ply_num_char = "4";
    }

    char file_buf[32], symbol_buf[32];
    sprintf(file_buf, "IfAll1%dr.dat", ply_num);
    sprintf(symbol_buf, "ScInfDamageP%s_scene_models", ply_num_char);
    Gm_LoadGameFile(&g_ifall_splitscreen_archive, file_buf);
    g_ScInfDamageP_scene_models = Archive_GetPublicAddress(g_ifall_splitscreen_archive, symbol_buf);

    // main IfAll file
    Gm_LoadGameFile(&g_ifall_main_archive, "IfAll1cr.dat");
    g_ScInfPlicon_scene_models = Archive_GetPublicAddress(g_ifall_main_archive, "ScInfPlicon_scene_models");
    g_ScInfMapkirby4_scene_models = Archive_GetPublicAddress(g_ifall_main_archive, "ScInfMapkirby4_scene_models");
}
CODEPATCH_HOOKCREATE(0x80112ccc, "", HUD_IndexCustomIfAllFiles, "", 0)

void HUD_ApplyPliconColors(GOBJ *g)
{
    HUDElementData *gp = g->userdata;

    int color_idx;
    if (Ply_CheckIfCPU(gp->plicon.ply))
        color_idx = -1;
    else
        color_idx = Ply_GetColor(gp->plicon.ply);
        
    Colors_ApplyToModel(g->hsd_object, KIRBYMODEL_PLICON, color_idx);
}
CODEPATCH_HOOKCREATE(0x8012107c, "mr 3,30\n\t", HUD_ApplyPliconColors, "", 0) // init
// CODEPATCH_HOOKCREATE(0, "mr 3,27\n\t", HUD_ApplyPliconColors, "", 0) // after hit

JOBJSet **HUD_GetCustomPliconJObjSet()
{
    return g_ScInfPlicon_scene_models;
}
CODEPATCH_HOOKCREATE(0x80120f10, "", HUD_GetCustomPliconJObjSet, "mr 25, 3\n\t" "b 0x8\n\t", 0)

JOBJSet **HUD_GetCustomMapkirby4JObjSet()
{
    return g_ScInfMapkirby4_scene_models;
}
CODEPATCH_HOOKCREATE(0x80126948, "", HUD_GetCustomMapkirby4JObjSet, "mr 26, 3\n\t" "b 0x8\n\t", 0)

void HUD_ApplyMapkirby4Color(GOBJ *hud_g, int ply)
{
    if (!Ply_CheckIfCPU(ply) && Ply_GetRiderKind2(ply) == RDKIND_KIRBY)
    {
        // change color
        Select_SetUIColor(hud_g->hsd_object, 0, 0, g_kirby_colors_default[Select_ColorToAnim(Ply_GetColor(ply))].game_hud);
    }

    return;
}
CODEPATCH_HOOKCREATE(0x80126a0c, "mr 3, 30\n\t" "mr 4, 29\n\t", HUD_ApplyMapkirby4Color, "", 0)

void HUD_SetHPBarColor(HUDElementData *hd)
{
    if (Ply_GetRiderKind2(hd->ply) != RDKIND_KIRBY)
        return;

    Select_SetUIColor(hd->hp_bar.kirby_jobj, 0, 0, g_kirby_colors_default[Select_ColorToAnim(Ply_GetColor(hd->ply))].game_hud);
}
CODEPATCH_HOOKCREATE(0x8011edd8, "mr 3,30\n\t", HUD_SetHPBarColor, "", 0x8011ee00)

void HUD_SetMapIconColor(int ply, JOBJ *j)
{
    GXColor color;

    if (Ply_CheckIfCPU(ply))
        color = stc_cpu_ui_color;
    else
        color = g_kirby_colors_default[Select_ColorToAnim(Ply_GetColor(ply))].game_hud;

    Select_SetUIColor(j, 0, 0, color);
}
CODEPATCH_HOOKCREATE(0x8011e13c, "mr 3,26\n\t"
                                 "mr 4,28\n\t",
                     HUD_SetMapIconColor, "", 0)
CODEPATCH_HOOKCREATE(0x8011dc70, "mr 3,31\n\t"
                                 "mr 4,30\n\t",
                     HUD_SetMapIconColor, "", 0)

void HUD_SetPlyNm2Color(int ply, JOBJ *j, int color_idx)
{
    KirbyColor *color = &g_kirby_colors_default[color_idx]; 

    if (Ply_GetRiderKind2(ply) == RDKIND_KIRBY)
        Select_SetUIColor(j, 1, 0, color->game_hud);  // kirby face

    Select_SetUIColor(j, 2, 0, color->game_hud); // numbers
    Select_SetUIColor(j, 2, 1, color->game_hud); // numbers
}
CODEPATCH_HOOKCREATE(0x80126284, "mr 3, 26\n\t"
                                 "lwz 4, 0x28 (29)\n\t"
                                 "mr 5,28\n\t",
                     HUD_SetPlyNm2Color, "", 0)

void HUD_SetPlyNumColor(int ply, JOBJ *j)
{
    GXColor color;

    if (Ply_CheckIfCPU(ply))
        color = stc_cpu_ui_color;
    else
        color = g_kirby_colors_default[Select_ColorToAnim(Ply_GetColor(ply))].game_hud;

    Select_SetUIColor(j, 0, 0, color);
}
CODEPATCH_HOOKCREATE(0x8011fe90, "mr 3,31\n\t"
                                 "mr 4,28\n\t",
                     HUD_SetPlyNumColor, "", 0)

void HUD_SetKirbyWalkColor(int ply, JOBJ *j)
{
    GXColor color;

    if (Ply_CheckIfCPU(ply))
        color = stc_cpu_ui_color;
    else
        color = g_kirby_colors_default[Select_ColorToAnim(Ply_GetColor(ply))].game_hud;

    Select_SetUIColor(j, 0, 1, color);
}
CODEPATCH_HOOKCREATE(0x80124670, "mr 3,26\n\t"
                                 "mr 4,29\n\t",
                     HUD_SetKirbyWalkColor, "", 0)

// DamageP
static RiderKind damagep_rider_kind = -1;           // global variable accessed when creating DamageP because it isnt passed
static int damagep_rider_color = -1;                // global variable accessed when creating DamageP because it isnt passed

extern void HUD_CreatePlyDamageP_Orig(int ply, RiderKind kind, int color_idx);
__asm__(
    ".section .text\n"
    ".balign 4\n"
    ".globl HUD_CreatePlyDamageP \n"
    ".type  HUD_CreatePlyDamageP_Orig, @function\n"
    "HUD_CreatePlyDamageP_Orig:\n"
    "    stwu	1, -0x0010 (1)\n"      // the original first instruction
    "    b    HUD_CreatePlyDamageP+4\n"
    ".size HUD_CreatePlyDamageP_Orig, .-HUD_CreatePlyDamageP_Orig\n"
);
void HUD_CreatePlyDamageP_Hijack(int ply, RiderKind kind, int color_idx)
{
    // remember rider_kind and color so we can reference this information when creating DamageP
    damagep_rider_kind = kind;          
    damagep_rider_color = color_idx;

    HUD_CreatePlyDamageP_Orig(ply, kind, color_idx);

    damagep_rider_kind = -1;        // null
}

JOBJSet **HUD_GetCustomDamagePJObjSet(JOBJSet **set_in)
{
    if (damagep_rider_kind == RDKIND_KIRBY)
        return g_ScInfDamageP_scene_models;
    else
        return set_in;
}
CODEPATCH_HOOKCREATE(0x8012a6fc, "mr 3,30\n\t", HUD_GetCustomDamagePJObjSet, "mr 30,3\n\t" 
                                                                  "lis 3, 0x804B\n\t", 0)
void HUD_ApplyCustomDamagePColors(GOBJ *g)
{
    if (damagep_rider_kind == RDKIND_KIRBY)
        Colors_ApplyToModel(g->hsd_object, KIRBYMODEL_DAMAGEP, damagep_rider_color);
}
CODEPATCH_HOOKCREATE(0x8012a94c, "mr 3,31\n\t", HUD_ApplyCustomDamagePColors, "", 0)

void Game_Init()
{
    // // Player Model
    // Hoshi_AddPreloadGameFile(COLORTEX_FILENAME, PRELOADHEAPKIND_ALLM);
    // CODEPATCH_HOOKAPPLY(0x801a5c60);                            // redirect
    // CODEPATCH_HOOKAPPLY(0x8019061c);                            // Insert hook to overload RdKirby data
    // CODEPATCH_REPLACEINSTRUCTION(0x801a6948, 0x38a00000 | 50);  // fire ability textures start
    // CODEPATCH_REPLACEINSTRUCTION(0x801a7b70, 0x38a00000 | 100); // bird ability textures start

    // Player Model
    CODEPATCH_HOOKAPPLY(0x801a5d38); // rider load
    CODEPATCH_HOOKAPPLY(0x80198e28); // mid-game change

    // Machine Arrow
    CODEPATCH_REPLACEFUNC(0x80192720, Machine_GetArrowColor);

    // CODEPATCH_HOOKAPPLY(0x80014690);                        // Insert hook to load custom assets in game
    // CODEPATCH_HOOKAPPLY(0x80112d9c);                        // Insert hook to overload IfAll data
    // CODEPATCH_HOOKAPPLY(0x80120ffc);                        // insert hook to use custom Plicon matanim - init
    // CODEPATCH_HOOKAPPLY(0x801201e0);                        // insert hook to use custom Plicon matanim - after hit
    // // CODEPATCH_REPLACEINSTRUCTION(0x8012101c, 0x3b600000 | 50); // Plicon stride (cpu starts at 50)
    // // CODEPATCH_REPLACEINSTRUCTION(0x80120200, 0x3be00000 | 50); // Plicon stride (cpu starts at 50)
    // CODEPATCH_REPLACEFUNC(0x80010fac, HUD_GetDamagePFrame); // new damage frame lookup
    // CODEPATCH_REPLACEINSTRUCTION(0x8012a700, 0x60000000);   // null original damage frame lookup
    
    // HUD
    Hoshi_AddPreloadGameFile("IfAll1cr.dat", PRELOADHEAPKIND_STAY, 1);
    CODEPATCH_HOOKAPPLY(0x80112ccc);                        // IfAll1Xr.dat load
    CODEPATCH_HOOKAPPLY(0x8012107c);                        // Plicon
    CODEPATCH_HOOKAPPLY(0x8011edd8);                        // HP bar
    CODEPATCH_HOOKAPPLY(0x8011dc70);                        // map icon
    CODEPATCH_HOOKAPPLY(0x8011e13c);                        // map icon
    CODEPATCH_HOOKAPPLY(0x80126284);                        // PlyNm2
    CODEPATCH_HOOKAPPLY(0x8011fe90);                        // PlyNum
    CODEPATCH_HOOKAPPLY(0x80124670);                        // KirbyWalk

    CODEPATCH_HOOKAPPLY(0x8012a6fc);                        // get custom DamageP_scene_models
    CODEPATCH_HOOKAPPLY(0x8012a94c);                        // apply custom DamageP_scene_models colors
    CODEPATCH_HOOKAPPLY(0x80120f10);                        // get custom Plicon_scene_models
    CODEPATCH_HOOKAPPLY(0x80126948);                        // get custom ScInfMapkirby4_scene_models
    CODEPATCH_HOOKAPPLY(0x80126a0c);                        // set ScInfMapkirby4 color
    CODEPATCH_REPLACEFUNC(HUD_CreatePlyDamageP, HUD_CreatePlyDamageP_Hijack);

    // HUD/
    /*
    IfAll1c:
        ScInfMapkirby4_scene_models         map face icon 8011dcac - done
        ScInfPlynum_scene_models            PX overhead indicator 8011f8a8 - done
        ScInfPlicon_scene_models            peripheral face icon 801202cc
    IfAll12s:
        ScInfDamageP2_scene_modes           damage indicator - change rider kind stride, done
        ScInfHp2_scene_models               hp bar 8011eff4 - change CPU's ID, done
        ScInfPlynm2_scene_models            PX indicator static - done

    there are numerous files that contain these duplicated assets
    plan is to move all the data into a single new file, load it every game and replace matanim pointers in the original file
    leave space in new matanim for original images and copy the pointers there?
    */
}