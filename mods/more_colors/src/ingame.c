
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

    *out = g_kirby_colors_default[Select_ColorToAnim(rp->color_idx)].hud;
}

/////////
// HUD //
/////////

void HUD_IndexCustomIfAllFiles()
{
    stc_ifall_morecolors = 0;
    stc_plicon_texanim = 0;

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
CODEPATCH_HOOKCREATE(0x80112cdc, "", HUD_IndexCustomIfAllFiles, "", 0)

// void Game_ReplacePlIconAnim(GOBJ *g)
// {
//     HUDElementData *gp = g->userdata;
//     Game3dData *gd = Gm_Get3dData();
//     JOBJ *j = g->hsd_object;

//     JOBJSet **set;
//     int frame;
//     RiderKind kind = Ply_GetRiderKind2(gp->plicon.ply);

//     // get jobjset
//     switch (kind)
//     {
//     case RDKIND_KIRBY:
//     {
//         set = gd->ScInfPliconKirby_scene_models;
//         break;
//     }
//     case RDKIND_DEDEDE:
//     {
//         set = gd->ScInfPliconDedede_scene_models;
//         break;
//     }
//     case RDKIND_METAKNIGHT:
//     {
//         set = gd->ScInfPliconMetaKnight_scene_models;
//         break;
//     }
//     }

//     // get frame
//     if (Ply_CheckIfCPU(gp->plicon.ply))
//         frame = 50;
//     else
//         frame = Select_ColorToAnim(Ply_GetColor(gp->plicon.ply));

//     // add anim
//     JObj_AddSetAnim(j, 0, set[0], frame, 0);

//     // only expanding kirby's colors for now...
//     if (kind == RDKIND_KIRBY)
//     {
//         // override tobjanim with our own
//         TOBJ *t = JObj_GetDObjIndex(j, 1, 0)->mobj->tobj;
//         TOBJ_AddAnim(t, stc_plicon_texanim);
//     }

//     // set frame
//     JObj_SetFrameAndRate(j, frame, 0);

//     return;
// }
// CODEPATCH_HOOKCREATE(0x80120ffc, "mr 3,30\n\t", Game_ReplacePlIconAnim, "", 0x80121074) // init
// CODEPATCH_HOOKCREATE(0x801201e0, "mr 3,27\n\t", Game_ReplacePlIconAnim, "", 0x801202ac) // after hit

void HUD_ApplyPliconColors(GOBJ *g)
{
    HUDElementData *gp = g->userdata;
    int color_idx = Ply_GetColor(gp->plicon.ply);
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
        Select_SetUIColor(hud_g->hsd_object, 0, 0, g_kirby_colors_default[Select_ColorToAnim(Ply_GetColor(ply))].hud);
    }

    return;
}
CODEPATCH_HOOKCREATE(0x80014690, "", Game_LoadAdditionalAssets, "", 0)

void Game_OverloadIfAll()
{
    static char *stc_ifall_symbols[] = {
        "ScInfDamageP_scene_models",  // single player
        "ScInfDamageP2_scene_models", // 2 player split screen
        "ScInfDamageP4_scene_models", // 3 player split screen
        "ScInfDamageP4_scene_models", // 4 player split screen
    };

    //
    int view_num = Gm_GetPlyViewNum();
    if (view_num <= 0)
        return;

    MatAnimDesc *matanimdesc_vanilla;
    JOBJSet **jobjset;

    // main IfAll file
    Gm_LoadGameFile(&g_ifall_main_archive, "IfAll1cr.dat");
    g_ScInfPlicon_scene_models = Archive_GetPublicAddress(g_ifall_main_archive, "ScInfPlicon_scene_models");
    g_ScInfMapkirby4_scene_models = Archive_GetPublicAddress(g_ifall_main_archive, "ScInfMapkirby4_scene_models");
}
CODEPATCH_HOOKCREATE(0x80112cdc, "", HUD_IndexCustomIfAllFiles, "", 0)

// void Game_ReplacePlIconAnim(GOBJ *g)
// {
//     HUDElementData *gp = g->userdata;
//     Game3dData *gd = Gm_Get3dData();
//     JOBJ *j = g->hsd_object;

//     JOBJSet **set;
//     int frame;
//     RiderKind kind = Ply_GetRiderKind2(gp->plicon.ply);

//     // get jobjset
//     switch (kind)
//     {
//     case RDKIND_KIRBY:
//     {
//         set = gd->ScInfPliconKirby_scene_models;
//         break;
//     }
//     case RDKIND_DEDEDE:
//     {
//         set = gd->ScInfPliconDedede_scene_models;
//         break;
//     }
//     case RDKIND_METAKNIGHT:
//     {
//         set = gd->ScInfPliconMetaKnight_scene_models;
//         break;
//     }
//     }

//     // get frame
//     if (Ply_CheckIfCPU(gp->plicon.ply))
//         frame = 50;
//     else
//         frame = Select_ColorToAnim(Ply_GetColor(gp->plicon.ply));

//     // add anim
//     JObj_AddSetAnim(j, 0, set[0], frame, 0);

//     // only expanding kirby's colors for now...
//     if (kind == RDKIND_KIRBY)
//     {
//         // override tobjanim with our own
//         TOBJ *t = JObj_GetDObjIndex(j, 1, 0)->mobj->tobj;
//         TOBJ_AddAnim(t, stc_plicon_texanim);
//     }

//     // set frame
//     JObj_SetFrameAndRate(j, frame, 0);

//     return;
// }
// CODEPATCH_HOOKCREATE(0x80120ffc, "mr 3,30\n\t", Game_ReplacePlIconAnim, "", 0x80121074) // init
// CODEPATCH_HOOKCREATE(0x801201e0, "mr 3,27\n\t", Game_ReplacePlIconAnim, "", 0x801202ac) // after hit

void HUD_ApplyPliconColors(GOBJ *g)
{
    HUDElementData *gp = g->userdata;
    int color_idx = Ply_GetColor(gp->plicon.ply);
    Colors_ApplyToModel(g->hsd_object, KIRBYMODEL_PLICON, g_kirby_colors_default[color_idx].model);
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
        Select_SetUIColor(hud_g->hsd_object, 0, 0, g_kirby_colors_default[Select_ColorToAnim(Ply_GetColor(ply))].hud);
    }

    return;
}
CODEPATCH_HOOKCREATE(0x80126a0c, "mr 3, 30\n\t" "mr 4, 29\n\t", HUD_ApplyMapkirby4Color, "", 0)

void HUD_SetHPBarColor(HUDElementData *hd)
{
    if (Ply_GetRiderKind2(hd->ply) != RDKIND_KIRBY)
        return;

    Select_SetUIColor(hd->hp_bar.kirby_jobj, 0, 0, g_kirby_colors_default[Select_ColorToAnim(Ply_GetColor(hd->ply))].hud);
}
CODEPATCH_HOOKCREATE(0x8011edd8, "mr 3,30\n\t", HUD_SetHPBarColor, "", 0x8011ee00)

void HUD_SetMapIconColor(int ply, JOBJ *j)
{
    GXColor color;

    if (Ply_CheckIfCPU(ply))
        color = stc_cpu_ui_color;
    else
        color = g_kirby_colors_default[Select_ColorToAnim(Ply_GetColor(ply))].hud;

    Select_SetUIColor(j, 0, 0, color);
}
CODEPATCH_HOOKCREATE(0x8011e13c, "mr 3,26\n\t"
                                 "mr 4,28\n\t",
                     HUD_SetMapIconColor, "", 0)
CODEPATCH_HOOKCREATE(0x8011dc70, "mr 3,31\n\t"
                                 "mr 4,30\n\t",
                     HUD_SetMapIconColor, "", 0)

void HUD_SetPlyNm2Color(JOBJ *j, int color_idx)
{
    KirbyColor *color = &g_kirby_colors_default[color_idx]; 

    Select_SetUIColor(j, 1, 0, color->hud);  // kirby face
    Select_SetUIColor(j, 2, 0, color->hud); // numbers
    Select_SetUIColor(j, 2, 1, color->hud); // numbers
}
CODEPATCH_HOOKCREATE(0x80126284, "lwz 3, 0x28 (29)\n\t"
                                 "mr 4,28\n\t",
                     HUD_SetPlyNm2Color, "", 0)

void HUD_SetPlyNumColor(int ply, JOBJ *j)
{
    GXColor color;

    if (Ply_CheckIfCPU(ply))
        color = stc_cpu_ui_color;
    else
        color = g_kirby_colors_default[Select_ColorToAnim(Ply_GetColor(ply))].hud;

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
        color = g_kirby_colors_default[Select_ColorToAnim(Ply_GetColor(ply))].hud;

    Select_SetUIColor(j, 0, 1, color);
}
CODEPATCH_HOOKCREATE(0x80124670, "mr 3,26\n\t"
                                 "mr 4,29\n\t",
                     HUD_SetKirbyWalkColor, "", 0)

void HUD_GetDamagePFrame(int attacker_ply, RiderKind victim_kind, int victim_color_idx)
{
    static void (*HUD_CreateDamageP)(int attacker_ply, int r4, int frame) = (void *)0x80113f10;
    static u8 *stc_DamageP_frame_lookup = (u8 *)0x804a91e0;

    int frame;

    // custom color
    if (victim_color_idx > 7)
        frame = victim_kind * 50 + victim_color_idx; // each rider has 50 colors, simple
    // original color
    else
    {
        // vanilla riders' damage icons have a stride of 10, so get the original index
        int index = victim_kind * 10 + victim_color_idx;

        // the textures are not directly mapped to the color index, so lookup the correct frame using a dol struct... (8012a6f4)
        int vanilla_frame = stc_DamageP_frame_lookup[index];

        // finally convert this vanilla frame index to an index in our IfAllMoreColors texanim, where the stride is 50
        frame = vanilla_frame - (victim_kind * 10) + (victim_kind * 50);
    }

    // OSReport("DamageP: displaying texture %d\n", frame);

    HUD_CreateDamageP(attacker_ply, 0, frame);

    return;
}

JOBJSet **HUD_GetCustomDamagePJObjSet()
{
    return g_ScInfDamageP_scene_models;
}
CODEPATCH_HOOKCREATE(0x8012a6fc, "", HUD_GetCustomDamagePJObjSet, "mr 30,3\n\t" 
                                                                  "lis 3, 0x804B\n\t", 0)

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
    Hoshi_AddPreloadGameFile("IfAll1cr.dat", PRELOADHEAPKIND_STAY);
    CODEPATCH_HOOKAPPLY(0x80112cdc);                        // IfAll1Xr.dat load
    CODEPATCH_HOOKAPPLY(0x8012107c);                        // Plicon
    CODEPATCH_HOOKAPPLY(0x8011edd8);                        // HP bar
    CODEPATCH_HOOKAPPLY(0x8011dc70);                        // map icon
    CODEPATCH_HOOKAPPLY(0x8011e13c);                        // map icon
    CODEPATCH_HOOKAPPLY(0x80126284);                        // PlyNm2
    CODEPATCH_HOOKAPPLY(0x8011fe90);                        // PlyNum
    CODEPATCH_HOOKAPPLY(0x80124670);                        // KirbyWalk

    CODEPATCH_HOOKAPPLY(0x8012a6fc);                        // get custom DamageP_scene_models
    CODEPATCH_HOOKAPPLY(0x80120f10);                        // get custom Plicon_scene_models
    CODEPATCH_HOOKAPPLY(0x80126948);                        // get custom ScInfMapkirby4_scene_models
    CODEPATCH_HOOKAPPLY(0x80126a0c);                        // set ScInfMapkirby4 color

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