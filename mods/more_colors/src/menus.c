
#include "text.h"
#include "os.h"
#include "hsd.h"
#include "preload.h"
#include "scene.h"
#include "inline.h"
#include "audio.h"
#include "game.h"
#include <string.h>

#include "colors.h"
#include "airride.h"
#include "code_patch/code_patch.h"

#include "hoshi/settings.h"

extern KirbyColor g_kirby_colors_default[];
extern int g_kirby_colors_default_num;

void Kicon_CopyTextures(MatAnimDesc *src_matanimdesc, HSD_Archive *ifall_archive)
{
    // load if not present
    if (!ifall_archive)
        Gm_LoadGameFile(&ifall_archive, COLORTEX_FILENAME); // get custom icons from file

    // get custom texanim
    HSD_TexAnim *dst_texanim = Archive_GetPublicAddress(ifall_archive, "ScInfPlicon_texanim");

    // copy vanilla textures to custom texanim
    for (int j = 0; (j * 50) < dst_texanim->n_imagetbl; j++)
        memcpy(&dst_texanim->imagetbl[j * 50], &src_matanimdesc->texture_anim->imagetbl[j * 8], sizeof(void *) * 8); // copy over vanilla image data pointers
    for (int j = 0; (j * 50) < dst_texanim->n_tluttbl; j++)
        memcpy(&dst_texanim->tluttbl[j * 50], &src_matanimdesc->texture_anim->tluttbl[j * 8], sizeof(void *) * 8); // copy over vanilla tlut

    // replace texanim pointer
    src_matanimdesc->texture_anim = dst_texanim;
}
void Board_SetColors(int color_idx, JOBJ *border_j, JOBJ *score_j, JOBJ *plynum_j)
{
    KirbyColor *color = &g_kirby_colors_default[color_idx];

    Select_SetUIColor(border_j, 0, 1, color->select_ply);                      // main
    Select_SetUIColor(border_j, 0, 2, color->contrast_a);               // dark
    Select_SetUIColor(plynum_j, 0, 0, color->contrast_b);               // PX
    Select_SetUIColor(plynum_j, 0, 1, color->select_ply);                      // hmn icon
    Select_SetUIColor(score_j, 0, 0, color->model[KIRBYPART_BODY]);     // score fill
    // Select_SetUIColor(score_j, 0, 1, color->model[KIRBYPART_SHOE]);     // score text
    Select_SetUIColor(score_j, 0, 2, color->contrast_b);                // score border
}


// MnSelstadium
JOBJSet **g_ScMenSelstadiumKicon_scene_models;
void Stadium_IndexCustomKicon()
{
    HSD_Archive *archive;
    Gm_LoadGameFile(&archive, "MnSelstadiumAllr.dat");
    g_ScMenSelstadiumKicon_scene_models = Archive_GetPublicAddress(archive, "ScMenSelstadiumKicon_scene_models");
}
CODEPATCH_HOOKCREATE(0x8016426c, "", Stadium_IndexCustomKicon, "", 0)
int Stadium_OnKiconUpdate(RiderKind *kind, int color_idx)
{
    // recreate the Kicon every time, if its kirby use our custom icon
    StadiumSelect_DestroyKicon();

    // if its not kirby, create the original icon and return
    if (kind != RDKIND_KIRBY)
    {
        StadiumSelect_CreateKicon();
        return 0;
    }
    else
    {
        // we are kirby, so create our custom icon and adjust the colors accordingly
        GOBJ *g = MenuElement_Create(g_ScMenSelstadiumKicon_scene_models[0]->jobj);
        GObj_AddProc(g, (void *)0x80164210, 1);
        // JObj_AddSetAnim(g->hsd_object, 0, g_ScMenSelstadiumKicon_scene_models[0], 0.0f, 0.0f);
        MenuElement_AddData(g, 182);
        Gm_GetMenuData()->stadium.Kicon_gobj = g;

        Colors_ApplyToModel(g->hsd_object, KIRBYMODEL_SELSTADIUMKICON, color_idx);
        MenuElement_Show(g);
    
        return 1;
    }
}
CODEPATCH_HOOKCONDITIONALCREATE(0x80164140, "", Stadium_OnKiconUpdate, "", 0, "", 0x801641c0)

// Air Ride Results Screen
JOBJSet **g_ScMenResultKicon_scene_models;
void Results_IndexCustomKicon()
{
    HSD_Archive *archive;
    Gm_LoadGameFile(&archive, "MnResultAllr.dat");
    g_ScMenResultKicon_scene_models = Archive_GetPublicAddress(archive, "ScMenResultKicon_scene_models");
}
CODEPATCH_HOOKCREATE(0x801662d8, "", Results_IndexCustomKicon, "", 0)

int AirRideResults_OnKiconBoardCreate(RiderKind *kind, int color_idx, GOBJ **out_g, JOBJ **out_j)
{
    // if its not kirby, create the original icon and return
    if (kind != RDKIND_KIRBY)
        return 0;
    else
    {
        // we are kirby, so create our custom icon and adjust the colors accordingly
        GOBJ *g = MenuElement_CreateDefineGX(g_ScMenResultKicon_scene_models[0]->jobj, 2, 0);
        GObj_AddProc(g, (void *)0x80166118, 1);

        Colors_ApplyToModel(g->hsd_object, KIRBYMODEL_MNRESULTSKICON, color_idx);
    
        *out_g = g;
        *out_j = g->hsd_object;
        return 1;
    }
}
CODEPATCH_HOOKCONDITIONALCREATE(0x80166310, STACKFRAME_CREATE "mr 3, 27\n\t" "mr 4, 28\n\t" "addi 5, 1, 0x8\n\t" "addi 6, 1, 0xC\n\t", AirRideResults_OnKiconBoardCreate, "lwz 30, 0x8 (1)\n\t" "lwz 29, 0xC (1)\n\t" "subi	3, 31, 2556\n\t" STACKFRAME_DESTROY, 0, "", 0x80166380)
int AirRideResults_OnKiconAllRankCreate(RiderKind *kind, int color_idx, GOBJ **out_g, JOBJ **out_j)
{
    // if its not kirby, create the original icon and return
    if (kind != RDKIND_KIRBY)
        return 0;
    else
    {
        // we are kirby, so create our custom icon and adjust the colors accordingly
        GOBJ *g = MenuElement_CreateDefineGX(g_ScMenResultKicon_scene_models[0]->jobj, 2, 0);
        GObj_AddProc(g, (void *)0x801661d4, 1);

        Colors_ApplyToModel(g->hsd_object, KIRBYMODEL_MNRESULTSKICON, color_idx);
    
        *out_g = g;
        *out_j = g->hsd_object;
        return 1;
    }
}
CODEPATCH_HOOKCONDITIONALCREATE(0x80166480, STACKFRAME_CREATE "mr 3, 26\n\t" "mr 4, 28\n\t" "addi 5, 1, 0x8\n\t" "addi 6, 1, 0xC\n\t", AirRideResults_OnKiconAllRankCreate, "lwz 30, 0x8 (1)\n\t" "lwz 29, 0xC (1)\n\t" "subi	3, 31, 2556\n\t" STACKFRAME_DESTROY, 0, "", 0x801664e4)

void AirRideResults_SetPlyNumColor(JOBJ *j, int color_idx)
{
    KirbyColor *color = &g_kirby_colors_default[color_idx];

    Select_SetUIColor(j, 1, 0,  color->model[KIRBYPART_BODY]); // numbers
    Select_SetUIColor(j, 1, 1,  color->model[KIRBYPART_BODY]); // numbers
    Select_SetUIColor(j, 1, 2,  color->model[KIRBYPART_BODY]); // hmn icon
}
CODEPATCH_HOOKCREATE(0x801653a4, "mr 3,29\n\t"
                                 "mr 4,28\n\t",
                     AirRideResults_SetPlyNumColor, "", 0)
void AirRideResults_SetBoardColor(JOBJ *j, int color_idx)
{
    KirbyColor *color = &g_kirby_colors_default[color_idx];

    Select_SetUIColor(j, 0, 1, color->model[KIRBYPART_BODY]); //
}
void AirRideResults_SetAllRankColor(JOBJ *j, int color_idx)
{
    KirbyColor *color = &g_kirby_colors_default[color_idx];

    Select_SetUIColor(j, 0, 0, color->model[KIRBYPART_BODY]); //
}

// City Results Screen
CODEPATCH_HOOKCREATE(0x801724f0, "", Results_IndexCustomKicon, "", 0)

int CityResults_OnKiconBoardCreate(RiderKind *kind, int color_idx, GOBJ **out_g, JOBJ **out_j)
{
    // if its not kirby, create the original icon and return
    if (kind != RDKIND_KIRBY)
        return 0;
    else
    {
        // we are kirby, so create our custom icon and adjust the colors accordingly
        GOBJ *g = MenuElement_CreateDefineGX(g_ScMenResultKicon_scene_models[0]->jobj, 2, 30);
        GObj_AddProc(g, (void *)0x801722dc, 1);

        Colors_ApplyToModel(g->hsd_object, KIRBYMODEL_MNRESULTSKICON, color_idx);
    
        *out_g = g;
        *out_j = g->hsd_object;
        return 1;
    }
}
CODEPATCH_HOOKCONDITIONALCREATE(0x80172530, STACKFRAME_CREATE "mr 3, 24\n\t" "mr 4, 27\n\t" "addi 5, 1, 0x8\n\t" "addi 6, 1, 0xC\n\t", CityResults_OnKiconBoardCreate, "lwz 29, 0x8 (1)\n\t" "lwz 28, 0xC (1)\n\t" "subi	3, 30, 3196\n\t" STACKFRAME_DESTROY, 0, "", 0x801725a0)
int CityResults_OnKiconAllRankCreate(RiderKind *kind, int color_idx, GOBJ **out_g, JOBJ **out_j)
{
    // if its not kirby, create the original icon and return
    if (kind != RDKIND_KIRBY)
        return 0;
    else
    {
        // we are kirby, so create our custom icon and adjust the colors accordingly
        GOBJ *g = MenuElement_CreateDefineGX(g_ScMenResultKicon_scene_models[0]->jobj, 2, 0);
        GObj_AddProc(g, (void *)0x801723ec, 1);

        Colors_ApplyToModel(g->hsd_object, KIRBYMODEL_MNRESULTSKICON, color_idx);
    
        *out_g = g;
        *out_j = g->hsd_object;
        return 1;
    }
}
CODEPATCH_HOOKCONDITIONALCREATE(0x801726e0, STACKFRAME_CREATE "mr 3, 26\n\t" "mr 4, 27\n\t" "addi 5, 1, 0x8\n\t" "addi 6, 1, 0xC\n\t", CityResults_OnKiconAllRankCreate, "lwz 30, 0x8 (1)\n\t" "lwz 29, 0xC (1)\n\t" "subi	3, 31, 3196\n\t" STACKFRAME_DESTROY, 0, "", 0x80172744)

void CityResults_SetBoardColor()
{
    MnResultsCityBoard4Data *board_data = Gm_GetMenuData()->city_results.board_gobj->userdata;

    Board_SetColors(board_data->ply[0].color_idx,
                    board_data->ply[0].border_j,
                    board_data->ply[0].score_j,
                    board_data->ply[0].plynum_j);
}
CODEPATCH_HOOKCREATE(0x801736c4, "", CityResults_SetBoardColor, "", 0)
void CityResults_SetBoard2Color(int ply)
{
    MnResultsCityBoard4Data *board_data = Gm_GetMenuData()->city_results.board2_gobj->userdata;

    Board_SetColors(board_data->ply[ply].xc,
                    board_data->ply[ply].border_j,
                    board_data->ply[ply].score_j,
                    board_data->ply[ply].plynum_j);
}
CODEPATCH_HOOKCREATE(0x80174774, "li 3,120\n\t"
                                 "divw 3,31,3\n\t",
                     CityResults_SetBoard2Color,
                     "", 0)
void CityResults_SetBoard4Color(int ply)
{
    MnResultsCityBoard4Data *board_data = Gm_GetMenuData()->city_results.board4_gobj->userdata;

    Board_SetColors(board_data->ply[ply].color_idx,
                    board_data->ply[ply].border_j,
                    board_data->ply[ply].score_j,
                    board_data->ply[ply].plynum_j);
}
CODEPATCH_HOOKCREATE(0x801759b8, "li 3,120\n\t"
                                 "divw 3,31,3\n\t",
                     CityResults_SetBoard4Color,
                     "", 0)
void CityResults_SetAllRankColor(JOBJ *j, int color_idx)
{
    KirbyColor *color = &g_kirby_colors_default[color_idx];

    Select_SetUIColor(j, 0, 1, color->model[KIRBYPART_BODY]);   // background
    Select_SetUIColor(j, 0, 2, color->contrast_a);              // plynum
}

// MnBestrap - todo: implement Bestrap_OnKiconUpdate
JOBJSet **ScMenSboardKicon_scene_models;
void Bestrap_IndexKicon()
{
    HSD_Archive *archive;
    Gm_LoadGameFile(&archive, "MnBestrapAllr.dat");
    ScMenSboardKicon_scene_models = Archive_GetPublicAddress(archive, "ScMenSboardKicon_scene_models");
}
CODEPATCH_HOOKCREATE(0x80186b88, "", Bestrap_IndexKicon, "", 0)
int Bestrap_OnKiconUpdate(int row, int col, RiderKind *kind, int color_idx)
{
    // recreate the Kicon every time, if its kirby use our custom icon
    StadiumSelect_DestroyKicon();

    // if its not kirby, create the original icon and return
    if (kind != RDKIND_KIRBY)
    {
        StadiumSelect_CreateKicon();
        return 0;
    }
    else
    {
        // we are kirby, so create our custom icon and adjust the colors accordingly
        GOBJ *g = MenuElement_Create(g_ScMenSelstadiumKicon_scene_models[0]->jobj);
        GObj_AddProc(g, (void *)0x80164210, 1);
        // JObj_AddSetAnim(g->hsd_object, 0, g_ScMenSelstadiumKicon_scene_models[0], 0.0f, 0.0f);
        MenuElement_AddData(g, 182);
        Gm_GetMenuData()->stadium.Kicon_gobj = g;

        Colors_ApplyToModel(g->hsd_object, KIRBYMODEL_SELSTADIUMKICON, color_idx);
        MenuElement_Show(g);
    
        return 1;
    }
}
// CODEPATCH_HOOKCONDITIONALCREATE(0x80186e04, "mr 29, 3\n\t" "mr 29, 3\n\t", Bestrap_OnKiconUpdate, "rlwinm.	0, 25, 0, 30, 30\n\t", 0, "", 0x)

// MnRadar
void MnRadar_SetPlyNmColor(JOBJ *j, int color_idx)
{
    KirbyColor *color = &g_kirby_colors_default[color_idx];

    Select_SetUIColor(j, 1, 0, color->model[KIRBYPART_BODY]);  // kirby face
    Select_SetUIColor(j, 1, 2, color->model[KIRBYPART_BODY]); // numbers
    Select_SetUIColor(j, 1, 3, color->model[KIRBYPART_BODY]); // numbers
}
CODEPATCH_HOOKCREATE(0x8016087c, "mr 3,28\n\t"
                                 "mr 4,27\n\t",
                     MnRadar_SetPlyNmColor, "", 0)

void Menus_Init()
{
    CODEPATCH_HOOKAPPLY(0x801724f0);                                   // city results screen - Kicon load and index
    CODEPATCH_HOOKAPPLY(0x80172530);                                   // city results screen - Kicon board create
    CODEPATCH_HOOKAPPLY(0x801726e0);                                   // city results screen - Kicon allrank create
    CODEPATCH_HOOKAPPLY(0x801736c4);                                   // city results screen - Board
    CODEPATCH_HOOKAPPLY(0x80174774);                                   // city results screen - Board2
    CODEPATCH_HOOKAPPLY(0x801759b8);                                   // city results screen - Board4
    CODEPATCH_REPLACECALL(0x80171c1c, CityResults_SetAllRankColor);    // city results screen - AllRank
    
    CODEPATCH_HOOKAPPLY(0x80186b88);                                   // bestrap - kicon load
    // CODEPATCH_HOOKAPPLY(0x);                                   // bestrap - kicon update

    CODEPATCH_HOOKAPPLY(0x8016426c);                                   // stadium - Kicon index
    CODEPATCH_HOOKAPPLY(0x80164140);                                   // stadium - Kicon update
    
    CODEPATCH_HOOKAPPLY(0x801662d8);                                   // Air Ride Results - Kicon load
    CODEPATCH_HOOKAPPLY(0x80166310);                                   // Air Ride Results - Kicon board create
    CODEPATCH_HOOKAPPLY(0x80166480);                                   // Air Ride Results - Kicon all rank create
    CODEPATCH_HOOKAPPLY(0x801653a4);                                   // Air Ride Results - PlyNum
    CODEPATCH_REPLACECALL(0x801649ec, AirRideResults_SetBoardColor);   // Air Ride Results - Board
    CODEPATCH_REPLACECALL(0x80166ec4, AirRideResults_SetAllRankColor); // Air Ride Results - AllRank

    CODEPATCH_HOOKAPPLY(0x8016087c); // MnRadar - PlyNum

    //

    // Kicon stride
    // CODEPATCH_REPLACEINSTRUCTION(0x80166348, 0x1c830000 | stc_ui_colors_num); // air ride select
    // CODEPATCH_REPLACEINSTRUCTION(0x801664f8, 0x1c000000 | stc_ui_colors_num); // air ride select
}