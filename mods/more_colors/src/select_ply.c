#include "text.h"
#include "os.h"
#include "hsd.h"
#include "preload.h"
#include "scene.h"
#include "inline.h"
#include "audio.h"
#include "game.h"
#include "obj.h"
#include <string.h>
#include <stddef.h>

#include "colors.h"
#include "airride.h"
#include "city.h"
#include "menus.h"
#include "ingame.h"
#include "code_patch/code_patch.h"
#include "text_joint/text_joint.h"

#include "hoshi/func.h"

#include "select_ply.h"

#include "wide/wide.h"

// exports
extern WideExport *g_wide_export;

// extern
extern KirbyColor g_ply_kirby_colors[4];
extern KirbyColor g_kirby_colors_default[];
extern int g_kirby_colors_default_num;

// player preview cobj and lights descs
static COBJDesc g_rider_cobj_desc = (COBJDesc){
    .class_name = 0,
    .flags = 0,
    .projection_type = PROJ_ORTHO,
    .viewport_left = 0,
    .viewport_right = 640,
    .viewport_top = 0,
    .viewport_bottom = 480,
    .scissor_lr = 640,
    .scissor_tb = 480,
    .eye_desc = &(WOBJDesc){.pos = (Vec3){0, 0, 50}},
    .interest_desc = &(WOBJDesc){.pos = (Vec3){0, 0, 0}},
    .roll = 0,
    .vector = 0,
    .near = 1,
    .far = 1000,
    .projection_param.ortho.top = PLYSEL_ORTHOCAM_HEIGHT,
    .projection_param.ortho.bottom = -PLYSEL_ORTHOCAM_HEIGHT,
    .projection_param.ortho.left = -PLYSEL_ORTHOCAM_WIDTH,
    .projection_param.ortho.right = PLYSEL_ORTHOCAM_WIDTH,
};
static LightGroup *g_rider_lobj_group_arr[] = {
    &(LightGroup){
        .lobj_desc = &(LObjDesc){
            .flags = LOBJ_DIFFUSE,
            .attnflags = 0,
            .color = (GXColor){204, 204, 204, 0},
        },
    },
    &(LightGroup){
        .lobj_desc = &(LObjDesc){
            .flags = LOBJ_INFINITE | LOBJ_DIFFUSE | LOBJ_SPECULAR,
            .attnflags = 0,
            .color = (GXColor){255, 255, 255, 0},
            .position = &(WOBJDesc){.pos = (Vec3){-8.75, 17.5, 22.75}},
            .u.shininess = &(f32){16.f},
        },
    },
    &(LightGroup){
        .lobj_desc = &(LObjDesc){
            .flags = LOBJ_POINT | LOBJ_DIFFUSE | LOBJ_SPECULAR | LOBJ_HIDDEN,
            .attnflags = 0,
            .color = (GXColor){255, 255, 255, 0},
            .position = &(WOBJDesc){.pos = (Vec3){0, 0.525, 17.5}},
            .u.point = (void *)&(int[]){0x3f7d70a4, 0x44dac000, 3},
        },
    },
    0,
};

static int stc_canvas_idx;

void HSD_Unlocate(HSD_Archive *archive)
{

    // loop through all pointers
    u32 *ptr;
    for (int i = 0; i < archive->header.nb_reloc; i++)
    {
        ptr = (u32 *)(archive->data + archive->reloc_info[i].offset); // get ram ptr to dat ptr
        *ptr -= (u32)archive->data;                                   // sub ram offset
    }

    // loop through all externs
    int ext_idx = 0;
    while (0)
    {
        char *ext = Archive_GetExtern(archive, ext_idx++);

        if (ext != NULL)
        {
            // find symbol data
            int offset = -1;
            for (int i = 0; i < archive->header.nb_extern; i++)
            {
                int comparison = strcmp(ext, archive->symbols + archive->extern_info[i].symbol);

                if (comparison == 0)
                {
                    offset = archive->extern_info[i].offset;
                    break;
                }
            }

            if (offset == -1)
                break;

            // revert to dat pointer
            while (offset != -1U && offset < archive->header.data_size)
            {
                offset = *(int *)((int)archive->data + offset);

                // OSReport("next: %x\n", next);
            }
        }
        if (ext == NULL)
            break;
    }

    // remove initialized flag
    archive->flags &= ~0x1;

    return;
}
void Preload_PreserveFile(char *file_name)
{
    // this function will unlocate a dat file and mark its preload entry as uninitialized
    // this will allow us to not have to reload this file next time we access the file,
    // as well as, allow us to shift its contents around in memory.
    // the file can NOT be in use when calling this function or bad things will happen

    int enable = OSDisableInterrupts();

    PreloadEntry *pe = Preload_GetEntryFromEntrynum(DVDConvertPathToEntrynum(file_name));

    if (pe &&                                             // exists on the table
        pe->load_state >= PRELOADENTRYSTATE_LOADED &&     // is completely loaded into memory
        pe->init_kind == PRELOADENTRYINITKIND_INITALIZED) // has been initialized
    {
        // OSReport("preserving %s (%p)\n", file_name, pe);

        // DE initialize archive? ROFL
        HSD_Unlocate(pe->header_data->alloc);

        pe->load_state = PRELOADENTRYSTATE_LOADED;
        pe->init_kind = PRELOADENTRYINITKIND_REQINIT;
    }

    OSRestoreInterrupts(enable);

    return;
}

// kirby state replacement functions
void Rider_CustomWaitAnim(RiderData *rd)
{
    if (!Rider_IsAnimEnded(rd))
        return;
    
    int was_hidden = rd->is_hidden;

    // not doing any wait variants, enter the original one each time
    Rider_CustomWaitEnter(rd);
    rd->is_hidden = was_hidden;
}
void Rider_CustomWaitEnter(RiderData *rd)
{
    Rider_StateChange(rd, 113, 0, 0, 0.0f, 1.0f, 0.0f);
    rd->cb.anim = Rider_CustomWaitAnim;
    rd->cb.iasa = 0;
    rd->cb.phys = 0;
    rd->cb.coll = 0;
    rd->is_no_jostle = 1;
}
void Rider_SelectEntryAnim(RiderData *rd)
{
    if (!Rider_IsAnimEnded(rd))
        return;
    
    // transition to wait anim
    Rider_CustomWaitEnter(rd);
}
void Rider_SelectEntryEnter(RiderData *rd)
{
    SelectPlyMotionKind motion_kind = (rd->ply < 2) ? SELPLYMOTIONKIND_SELECTENTRYR : SELPLYMOTIONKIND_SELECTENTRYL;

    Rider_StateChange(rd, 0, motion_kind, 0, 0.0f, 1.0f, 0.0f);
    rd->cb.anim = Rider_SelectEntryAnim;
    rd->cb.iasa = 0;
    rd->cb.phys = 0;
    rd->cb.coll = 0;
    rd->is_no_jostle = 1;
}

// custom player select screen functions
void SelectPly_UpdateModelColor(int ply, int color)
{
    GOBJ *r = Ply_GetRiderGObj(ply);

    if (!r)
        return;

    // apply color
    if (color < g_kirby_colors_default_num)
        Colors_ApplyToModel(r->hsd_object, KIRBYMODEL_RDKIRBY, color);
}
void SelectPlyText_Think(GOBJ *g)
{
    SelectPlyTextData *gp = g->userdata;
    CitySelectBoardData *md = stc_scene_menu_common->city_select.board_gobj->userdata;
    
    static Vec2 text_offset = (Vec2){-7.2, 0.8};
    JObj_GetChildPosition(md->ply[gp->ply].active_j, 5, &gp->t->trans);
    gp->t->trans.X += text_offset.X;
    gp->t->trans.Y += text_offset.Y;
    gp->t->trans.Y *= -1;

    int color_idx = md->ply[gp->ply].color_idx;
    KirbyColor *color = &g_kirby_colors_default[color_idx];
    Text_SetText(gp->t, 0, color->name);
    Text_SetColor(gp->t, 0, &color->contrast_a);

    gp->t->hidden = (md->ply[gp->ply].p_kind != PKIND_HMN) ? 1 : 0;

    OSReport("ply %d text at pos %.2f %.2f\n", gp->ply, gp->t->trans.X, gp->t->trans.Y);
}
void SelectPlyText_Free(SelectPlyTextData *gp)
{
    Text_Destroy(gp->t);
    HSD_Free(gp);
}
void SelectPly_OnPlayerJoin(int ply)
{
    GOBJ *r = Ply_GetRiderGObj(ply);
    if (!r)
        return;

    RiderData *rd = r->userdata;
    ScMenuCommon *md = Gm_GetMenuData();

    // get joint we want to place the rider at
    Vec3 board_joint_pos, ply_pos;    
    CitySelect_GetPlyElementPosition(ply, 13, &board_joint_pos);
    // JObj_GetChildPosition(md->city_select.board_gobj->hsd_object, 1 + ((ply * 7) + 6), &board_joint_pos);
    // OSReport("ply %d board_pos %.2f, %.2f\n", ply, board_joint_pos.X, board_joint_pos.Y);

    // project board position to ortho cam pos
    COBJ_ProjectPoint(md->cam_gobj->hsd_object, &board_joint_pos, &ply_pos, 0);

    // adjust the projected point because we center our camera at 0,0 instead 320,240
    float aspect_mult = (g_wide_export) ? g_wide_export->Wide_GetAspectMult() : 1;
    ply_pos.X = (ply_pos.X - ((640.f * aspect_mult) / 2.f));
    ply_pos.Y = -(ply_pos.Y - (480.f / 2.f));
    // OSReport("ply %d board_ortho_pos %.2f, %.2f\n", ply, ply_pos.X, ply_pos.Y);

    ply_pos.X *= PLYSEL_ORTHOCAM_WIDTH / (640.f / 2.f);
    ply_pos.Y *= PLYSEL_ORTHOCAM_HEIGHT / (480.f / 2.f);
    // OSReport("ply %d board_ortho_pos corrected %.2f, %.2f\n", ply, ply_pos.X, ply_pos.Y);

    // adjust X offset per ply
    float x_mult = (ply < 2) ? 1 : -1;

    ply_pos.X += x_mult * 1.1;
    ply_pos.Y += -1.1;
    rd->pos = ply_pos;
    // OSReport("ply %d pos (%p) %.2f, %.2f\n", ply, &rd->pos, rd->pos.X, rd->pos.Y);

    void (*Rider_UpdateRotationAndUpVector)(RiderData *rd, Vec3 *rot, Vec3 *up) = (void *)0x801907e8;
    Rider_UpdateRotationAndUpVector(rd, 
                                    &(Vec3){sin(PLYSEL_KIRBY_ROTATION * x_mult), 0, cos(PLYSEL_KIRBY_ROTATION * x_mult)},
                                    &(Vec3){0, 1, 0});


    if (PLYSEL_USECUSTOMANIM)
        Rider_SelectEntryEnter(rd);
    else
        rd->is_hidden = 0;

}
void SelectPly_OnPlayerLeave(int ply)
{
    
    GOBJ *r = Ply_GetRiderGObj(ply);
    if (!r)
        return;

    RiderData *rd = r->userdata;

    if (PLYSEL_USECUSTOMANIM)
        Rider_InactiveEnter(rd);
    else
        rd->is_hidden = 1;
}
void SelectPly_CreateModelView()
{
    void (*Effect_Init)() = (void *)0x80233908;
    void (*Gm_Init3DLite)() = (void *)0x8000b82c;
    void (*GmTitle_LoadAssets)() = (void *)0x801384f4;
    void (*GmTitle_CreateCObjAndLObj)() = (void *)0x80138580;
    void (*GmTitle_CreateCObj)() = (void *)0x8013a288;
    void (*GmTitle_CreateLObj)() = (void *)0x8013b2e4;

    if (!PLYSEL_ENABLE)
        return;

    GOBJ* cur = (*stc_gobj_gxlink_head)[stc_gobj_init_data->gx_link_max + 1];
    while (cur != NULL) 
    {
        OSReport("%p\n", cur);
        cur = cur->next_gx;
    }

    AudioTrack_Init();

    // create camera to render riders
    GOBJ *cam_gobj = GOBJ_EZCreator(0, 0, 0, 
                                    0, 0, 
                                    HSD_OBJKIND_COBJ, &g_rider_cobj_desc,
                                    0, 0, 
                                    CObjThink_Common, (1 << GAMEGX_LIGHT) |
                                                        (1 << GAMEGX_RIDER) |
                                                        (1 << GAMEGX_PTCL1) |
                                                        (1 << GAMEGX_PTCL2),
                                                        6);
    // adjust for widescreen
    COBJ *c = cam_gobj->hsd_object;
    if (g_wide_export)
        g_wide_export->CObj_AdjustWideOrtho(c);

    // create lights
    GOBJ *light_gobj = GOBJ_EZCreator(1, 1, 0, 
                                        0, 0, 
                                        HSD_OBJKIND_LOBJ, &g_rider_lobj_group_arr,
                                        0, 0, 
                                        LObj_GX, GAMEGX_LIGHT, 1);

    Gm_Init3DLite();
    // Effect_Init();

    // create text canvas
    if (PLYSEL_DISPLAYCOLORNAME)
        stc_canvas_idx = Text_CreateCanvas(0, -1, 41, 17, 0, 2, 63, -1);

    if (PLYSEL_ASYNCLOAD)
    {
        // create gobj that waits until files are loaded then creates riders
        GOBJ *create_rider_g = GOBJ_EZCreator(0, 0, 0, 
                                                0, 0, 
                                                0, 0,
                                                SelectPly_RiderCreateThink, 0, 
                                                0, 0, 0);
        
        // run once now in case all the files are finished loading
        SelectPly_RiderCreateThink(create_rider_g);
    }
    else
        SelectPly_RiderCreateAll();
}

void SelectPly_RiderCreateAll()
{
    lbLoadArchive(0, "RdKirby.dat", &stc_rdDataKirby[RDKIND_KIRBY], "rdDataKirby", 0); // index RdKirby
    lbLoadArchive(0, "RdKirbyMotionSelect.dat", &stc_rdDataKirby[RDKIND_KIRBY]->anim[0].rdMotion, "rdMotionKirbySelect", 0);   // index custom set of animations

    // create riders
    for (int ply = 0; ply < 4; ply++)
    {  
        RiderDesc rd_desc = {
            .kind = RDKIND_KIRBY,
            .ply = ply,
            .start_machine = -1,
            .x0c = 0,
            .pos = (Vec3){0, 0, 0},
            .rot = (Vec3){0, 0, 1},
            .up = (Vec3){0, 1, 0},
            .x34 = 1.0f,
            .stats = {0, 0, 0, 0, 0, 0, 0, 0, 0},
            .is_load_demo_motion = 1,
        };

        // init position (Rider_InitWalk references this)
        Ply_SetPosition(ply, &rd_desc.pos);

        GOBJ *r = Rider_Create(&rd_desc);
        RiderData *rd = r->userdata;

        // store gobj pointer
        PlayerData *pd = &stc_playerdata[ply];
        pd->rider_gobj = r;

        GOBJ *board_gobj = Gm_GetMenuData()->city_select.board_gobj;
        CitySelectBoardData *bd = board_gobj->userdata;

        // decide initial state based on p_kind
        switch (bd->ply[ply].p_kind)
        {
            case(PKIND_NONE):
            case(PKIND_CPU):
            case(PKIND_DEMO):
            case(PKIND_BOSS):
                SelectPly_OnPlayerLeave(ply);
                break;
            case(PKIND_HMN):
            {
                SelectPly_OnPlayerJoin(ply);
                
                // enter wait anim
                GOBJ *r = Ply_GetRiderGObj(ply);
                RiderData *rd = r->userdata;
                if (PLYSEL_USECUSTOMANIM)
                {
                    if (PLYSEL_ASYNCLOAD_KIRBYJOINWAITSTATE)
                        Rider_CustomWaitEnter(rd);
                    else
                        Rider_SelectEntryEnter(rd);
                }
                else
                    Rider_WaitEnter(rd);

                // update model color
                SelectPly_UpdateModelColor(ply, bd->ply[ply].color_idx);
                break;
            }
        }

        if (PLYSEL_DISPLAYCOLORNAME)
        {
            // create color text updater
            GOBJ *plytext_g = GOBJ_EZCreator(0, 0, 0, 
                                    sizeof(SelectPlyTextData), SelectPlyText_Free,
                                    HSD_OBJKIND_NONE, 0, 
                                    SelectPlyText_Think, 4,
                                    0, 0, 0);
            SelectPlyTextData *plytext_data = plytext_g->userdata;

            // throw some text on joint 5
            float scale = 1.2;
            Text *t = Text_CreateText(0, stc_canvas_idx);
            t->trans = (Vec3){0, 0, 0};
            t->viewport_scale = (Vec2){0.05 * scale, 0.05 * scale};
            t->align = TEXTALIGN_LEFT;
            t->kerning = 1;
            t->use_aspect = 1;
            t->aspect = (Vec2){185, 30};
            Text_AddSubtext(t, 0, 0, "");

            plytext_data->ply = ply;
            plytext_data->t = t;
        }

    }
}
void SelectPly_RiderCreateThink(GOBJ *g)
{
    if (PLYSEL_ASYNCLOAD_WAITALL)
    {
        if (Preload_GetStatusByFlags(PRELOADFLAG_ALL) != 2)
            return;
    }
    else
    {
        // int level = OSDisableInterrupts();

        PreloadEntry *pe_model = Preload_GetEntryFromEntrynum(DVDConvertPathToEntrynum("RdKirby.dat"));
        PreloadEntry *pe_motion = Preload_GetEntryFromEntrynum(DVDConvertPathToEntrynum("RdKirbyMotionSelect.dat"));
        
        int is_loaded = ((pe_model && pe_model->load_state >= PRELOADENTRYSTATE_LOADED) && 
                        (pe_motion && pe_motion->load_state >= PRELOADENTRYSTATE_LOADED));
        
        // OSRestoreInterrupts(level);

        if (!is_loaded)
            return;
    }


    SelectPly_RiderCreateAll();
    GObj_Destroy(g);
}

/////////////////////
// Game Code Hooks //
/////////////////////

void SelectPly_OnMinorLoadStart()
{
    // clear rider gobj pointers when entering player select
    memset(stc_playerdata, 0, sizeof(PlayerData) * 5);
}
CODEPATCH_HOOKCREATE(0x8003b2d0, "", SelectPly_OnMinorLoadStart, "", 0)

void SelectPly_ShuffleInputCheck()
{
    return;

    for (int ply = 0; ply < 4; ply++)
    {
        GOBJ *cursor0_gobj = Gm_GetMenuData()->city_select.cursor0_gobj[ply];
        CitySelectCursor0Data *cd = cursor0_gobj->userdata;

        // if hovering over our own player and we are ready, check to shuffle colors on A press
        if (cd->ply == ply && cd->selected_state == 0)
        {
            int down = Pad_GetDown(ply);

            if (down & PAD_BUTTON_A)
            {
                // generate random colors for body, face, and shoes
                KirbyColor kirby_colors;
                for (int i = 0; i < KIRBYPART_NUM; i++)
                {
                    kirby_colors.model[i].r = HSD_Randi(256);
                    kirby_colors.model[i].g = HSD_Randi(256);
                    kirby_colors.model[i].b = HSD_Randi(256);
                    kirby_colors.model[i].a = 255;

                    // static char *part_names[] = {
                    //     "body",
                    //     "face",
                    //     "shoes",
                    // };

                    // OSReport("Generated %s color: (%d, %d, %d, %d)\n", part_names[i], rand_colors[i].r, rand_colors[i].g, rand_colors[i].b, rand_colors[i].a);
                }

                // generate contrasting colors of the main body
                kirby_colors.bright_kind = RGB_GetContrastColors(kirby_colors.model[KIRBYPART_BODY], 
                                                                &kirby_colors.contrast_a, 
                                                                &kirby_colors.contrast_b);
            
                // copy to global struct so other data can reference our colors
                memcpy(&g_ply_kirby_colors[ply], &kirby_colors, sizeof(kirby_colors));

                // apply to model
                GOBJ *r = Ply_GetRiderGObj(ply);
                // Colors_ApplyToModel(r->hsd_object, KIRBYMODEL_RDKIRBY, kirby_colors.model);

                // apply to ply select model
                CitySelect_UpdatePlayerBoard(ply, PKIND_HMN, 0);

                // play sound effect
                SFX_Play(FGMMENU_CS_KETTEI); 
            }
        }
    }
}
CODEPATCH_HOOKCREATE(0x80037aa4, "", SelectPly_ShuffleInputCheck, "", 0)

void SelectPly_UpdatePlyModel(int ply, int prev_p_kind, int p_kind, int color)
{
    if (!PLYSEL_ENABLE)
        return;

    if (prev_p_kind == PKIND_HMN && p_kind != PKIND_HMN)
        SelectPly_OnPlayerLeave(ply);
    else if (prev_p_kind != PKIND_HMN && p_kind == PKIND_HMN)
        SelectPly_OnPlayerJoin(ply);

    // if showing, update their color
    if (p_kind != PKIND_NONE)
        SelectPly_UpdateModelColor(ply, color);
}

void SelectPly_OnMinorExit()
{
    if (!PLYSEL_ENABLE)
        return;

    void (*Gm_Destroy3DLite)() = (void *)0x8000b884;
    Gm_Destroy3DLite();

    for (int i = 0; i < 4; i++)
    {
        GOBJ *r = Ply_GetRiderGObj(i);
        if (r)
        {
            GObj_Destroy(r);
            stc_playerdata[i].rider_gobj = 0;
        }
    }

    // de-locate the files so they can be re-used
    Preload_PreserveFile("RdKirby.dat");
    Preload_PreserveFile("RdKirbyMotionSelect.dat");
}
CODEPATCH_HOOKCREATE(0x8003b4b8, "", SelectPly_OnMinorExit, "", 0)

void SelectPlyCity_UpdatePlayerFromSettings(int ply)
{
    CitySelectBoardData *md = stc_scene_menu_common->city_select.board_gobj->userdata;

    // setting prev p_kind to PKIND_NONE so SelectPly_UpdatePlyModel detects a join
    md->ply[ply].p_kind = PKIND_NONE;
}
CODEPATCH_HOOKCREATE(0x80039754, "mr 3,26\n\t", SelectPlyCity_UpdatePlayerFromSettings, "", 0)

void SelectPly_InitModelView()
{
    if (!PLYSEL_ENABLE)
        return;

    // to-do, try to ensure this 
    Hoshi_AddPreloadGameFile("RdKirbyMotionSelect.dat", PRELOADHEAPKIND_ALLM, 10);

    CODEPATCH_HOOKAPPLY(0x80037aa4);

    CODEPATCH_HOOKAPPLY(0x8003b2d0);
    
    // CODEPATCH_HOOKAPPLY(0x80032304);
    // CODEPATCH_HOOKAPPLY(0x80032f9c);
    
    // // on player update
    // CODEPATCH_HOOKAPPLY(0x80159f24);
    // CODEPATCH_HOOKAPPLY(0x80159f94);
    
    // on minor exit
    CODEPATCH_HOOKAPPLY(0x8003b4b8);
    
    // city select return from settings
    CODEPATCH_HOOKAPPLY(0x80039754);

    // null stage has gravity of -1
    CODEPATCH_REPLACEINSTRUCTION(0x800cebf4, 0xc0028ee8);

    // increase rider file preload priorities from 4 -> 9 (map files are 8)
    CODEPATCH_REPLACEINSTRUCTION(0x80190688, 0x39200000 | 9);
    
    // CODEPATCH_HOOKAPPLY(0x8015a408);
}