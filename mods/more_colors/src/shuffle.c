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

#include "shuffle.h"

static GXColor stc_kirby_colors[][3] = {
    // pink
    {
        {255, 170, 189, 255},   // body
        {249, 121, 175, 255},   // cheek
        {251, 30, 0, 255},   // shoes
    },
    // yellow
    {
        {255, 235, 82, 255},   // body
        {255, 159, 82, 255},   // cheek
        {255, 152, 5, 255},   // shoes
    },
    // blue
    {
        {90, 201, 255, 255},   // body
        {74, 121, 255, 255},   // cheek
        {5, 91, 255, 255},   // shoes
    },
    // green
    {
        {169, 249, 127, 255},   // body
        {31, 174, 23, 255},   // cheek
        {0, 182, 36, 255},   // shoes
    },
    // white
    {
        {255, 255, 255, 255},   // body
        {247, 208, 206, 255},   // cheek
        {84, 86, 84, 255},   // shoes
    },
    // purple
    {
        {226, 95, 255, 255},   // body
        {198, 40, 206, 255},   // cheek
        {115, 0, 145, 255},   // shoes
    },
    // brown
    {
        {93, 60, 35, 255},   // body
        {129, 79, 38, 255},   // cheek
        {162, 110, 66, 255},   // shoes
    },
    // red
    {
        {255, 42, 53, 255},   // body
        {186, 6, 10, 255},   // cheek
        {103, 6, 0, 255},   // shoes
    },
};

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

// kirby state replacement functions
void Rider_WaitAnimCustom(RiderData *rd)
{
    if (!Rider_IsAnimEnded(rd))
        return;

    int was_hidden = rd->is_hidden;

    // not doing any wait variants, enter the original one each time
    Rider_StateChange(rd, 113, 488, 0, 0, 0.0f, 1.0f, 0.0f);

    rd->cb.anim = Rider_WaitAnimCustom;
    rd->cb.iasa = 0;
    rd->cb.phys = 0;
    rd->cb.coll = 0;

    rd->is_hidden = was_hidden;
}

// custom player select screen functions
void SelectPly_OnPlayerJoin(int ply)
{
    GOBJ *r = Ply_GetRiderGObj(ply);
    if (!r)
        return;

    RiderData *rd = r->userdata;
    ScMenuCommon *md = Gm_GetMenuData();

    // get joint we want to place the rider at
    Vec3 board_joint_pos, ply_pos;    
    JObj_GetChildPosition(md->city_select.board_gobj->hsd_object, 1 + ((ply * 7) + 6), &board_joint_pos);
    // OSReport("ply %d board_pos %.2f, %.2f\n", ply, board_joint_pos.X, board_joint_pos.Y);

    // project board position to ortho cam pos
    COBJ_ProjectPoint(md->cam_gobj->hsd_object, &board_joint_pos, &ply_pos, 0);
    ply_pos.Y = -(ply_pos.Y - (480.f / 2.f));
    // OSReport("ply %d board_ortho_pos %.2f, %.2f\n", ply, ply_pos.X, ply_pos.Y);

    ply_pos.X *= PLYSEL_ORTHOCAM_WIDTH / (640.f / 2.f);
    ply_pos.Y *= PLYSEL_ORTHOCAM_HEIGHT / (480.f / 2.f);
    // OSReport("ply %d board_ortho_pos corrected %.2f, %.2f\n", ply, ply_pos.X, ply_pos.Y);

    // adjust X offset per ply
    float x_mult = (ply < 2) ? 1 : -1;

    ply_pos.X += x_mult * 0.4;
    ply_pos.Y += -0.8;
    rd->pos = ply_pos;
    // OSReport("ply %d pos (%p) %.2f, %.2f\n", ply, &rd->pos, rd->pos.X, rd->pos.Y);

    void (*Rider_UpdateRotationAndUpVector)(RiderData *rd, Vec3 *rot, Vec3 *up) = (void *)0x801907e8;
    Rider_UpdateRotationAndUpVector(rd, 
                                    &(Vec3){sin(PLYSEL_KIRBY_ROTATION * x_mult), 0, cos(PLYSEL_KIRBY_ROTATION * x_mult)},
                                    &(Vec3){0, 1, 0});

    rd->is_hidden = 0;
}
void SelectPly_OnPlayerLeave(int ply)
{
    GOBJ *r = Ply_GetRiderGObj(ply);
    if (!r)
        return;

    RiderData *rd = r->userdata;

    rd->is_hidden = 1;
}
void SelectPly_CreateShuffle()
{
    void (*Effect_Init)() = (void *)0x80233908;
    void (*Gm_Init3DLite)() = (void *)0x8000b82c;
    void (*GmTitle_LoadAssets)() = (void *)0x801384f4;
    void (*GmTitle_CreateCObjAndLObj)() = (void *)0x80138580;
    void (*GmTitle_CreateCObj)() = (void *)0x8013a288;
    void (*GmTitle_CreateLObj)() = (void *)0x8013b2e4;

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

    // create lights
    bp();
    GOBJ *light_gobj = GOBJ_EZCreator(1, 1, 0, 
                                        0, 0, 
                                        HSD_OBJKIND_LOBJ, &g_rider_lobj_group_arr,
                                        0, 0, 
                                        LObj_GX, GAMEGX_LIGHT, 1);

    // float cam_width = PLYSEL_ORTHOCAM_WIDTH;
    // float cam_height = PLYSEL_ORTHOCAM_WIDTH;
    // CObj_SetOrtho(c, cam_width, -cam_width, -cam_height, cam_height);
    // CObj_SetEyePosition(c, &(Vec3){0, 2, 50});

    memset(stc_playerdata, 0, sizeof(PlayerData) * 5);

    Gm_Init3DLite();
    // Effect_Init();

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
            .is_load_demo_motion = 0,
        };

        // init position (Rider_InitWalk references this)
        Ply_SetPosition(ply, &rd_desc.pos);

        GOBJ *r = Rider_Create(&rd_desc);
        RiderData *rd = r->userdata;

        // store gobj pointer
        PlayerData *pd = &stc_playerdata[ply];
        pd->rider_gobj = r;

        Rider_StateChange(rd, 113, 488, 0, 0, 0.0f, 1.0f, 0.0f);
        rd->cb.anim = Rider_WaitAnimCustom;
        rd->cb.iasa = 0;
        rd->cb.phys = 0;
        rd->cb.coll = 0;
        rd->is_no_jostle = 1;

        SelectPly_OnPlayerLeave(ply);
    }

}

/////////////////////
// Game Code Hooks //
/////////////////////

void SelectPly_OnMinorLoadStart()
{
    SelectPly_CreateShuffle();
}
CODEPATCH_HOOKCREATE(0x8003b2d0, "", SelectPly_OnMinorLoadStart, "", 0)

void SelectPly_ShuffleInputCheck()
{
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
                GXColor rand_colors[KIRBYPART_NUM];
                for (int i = 0; i < KIRBYPART_NUM; i++)
                {
                    rand_colors[i].r = HSD_Randi(256);
                    rand_colors[i].g = HSD_Randi(256);
                    rand_colors[i].b = HSD_Randi(256);
                    rand_colors[i].a = 255;

                    static char *part_names[] = {
                        "body",
                        "face",
                        "shoes",
                    };

                    // OSReport("Generated %s color: (%d, %d, %d, %d)\n", part_names[i], rand_colors[i].r, rand_colors[i].g, rand_colors[i].b, rand_colors[i].a);
                }
            
                GOBJ *r = Ply_GetRiderGObj(ply);
                Colors_ApplyToModel(r->hsd_object, KIRBYMODEL_RDKIRBY, rand_colors);

                // play sound effect
                SFX_Play(FGMMENU_CS_KETTEI); 
            }
        }
    }
}
CODEPATCH_HOOKCREATE(0x80037aa4, "", SelectPly_ShuffleInputCheck, "", 0)

void SelectPly_UpdateModelColor(int ply, int color)
{
    GOBJ *r = Ply_GetRiderGObj(ply);

    if (!r)
        return;

    // apply color
    if (color < GetElementsIn(stc_kirby_colors))
        Colors_ApplyToModel(r->hsd_object, KIRBYMODEL_RDKIRBY, stc_kirby_colors[color]);
}

void SelectPly_OnPlayerUpdate(int ply, int p_kind, int color)
{
    if (p_kind == PKIND_NONE)
        SelectPly_OnPlayerLeave(ply);
    else if (p_kind == PKIND_HMN)
        SelectPly_OnPlayerJoin(ply);

    SelectPly_UpdateModelColor(ply, color);
}
CODEPATCH_HOOKCREATE(0x80159f94, "mr 3, 29\n\t" "mr 4, 30\n\t" "mr 5, 31\n\t", SelectPly_OnPlayerUpdate, "", 0)

void SelectPly_OnMinorExit()
{
    void (*Gm_Destroy3DLite)() = (void *)0x8000b884;
    Gm_Destroy3DLite();

    for (int i = 0; i < 4; i++)
    {
        GObj_Destroy(Ply_GetRiderGObj(i));
        stc_playerdata[i].rider_gobj = 0;
    }
    
}
CODEPATCH_HOOKCREATE(0x8003b4b8, "", SelectPly_OnMinorExit, "", 0)

//
// void SelectPly_OnBoard2Update(int ply, JOBJ *board_jobj)
// {
//     board_jobj->rot.Y += 0.01;
//     JObj_SetMtxDirtySub(board_jobj);
// }
// CODEPATCH_HOOKCREATE(0x8015a408, "mr 3, 29\n\t" "lwz 4, 0x10 (30)\n\t", SelectPly_OnBoard2Update, "", 0)


void Rider_ShuffleColor(GOBJ *r)
{
    RiderData *rd = r->userdata;
    if (rd->input.down & PAD_TRIGGER_Z)
    {
        // generate random colors for body, face, and shoes
        GXColor rand_colors[KIRBYPART_NUM];
        for (int i = 0; i < KIRBYPART_NUM; i++)
        {
            rand_colors[i].r = HSD_Randi(256);
            rand_colors[i].g = HSD_Randi(256);
            rand_colors[i].b = HSD_Randi(256);
            rand_colors[i].a = 255;

            static char *part_names[] = {
                "body",
                "face",
                "shoes",
            };

            OSReport("Generated %s color: (%d, %d, %d, %d)\n", part_names[i], rand_colors[i].r, rand_colors[i].g, rand_colors[i].b, rand_colors[i].a);
        }

        // apply the colors to the rider's kirby model
        Colors_ApplyToModel(r->hsd_object, KIRBYMODEL_RDKIRBY, rand_colors);

        // apply the colors to the plicons and plynums
        Game3dData *g3d = Gm_Get3dData();
        for (int i = 0; i < sizeof(g3d->plicon_gobj) / sizeof(g3d->plicon_gobj[0]); i++)
        {
            // if this is my HUD, i dont need to make any changes
            if (i == rd->ply)
                continue;

            // ensure my plicon exists
            GOBJ *plicon_gobj = g3d->plicon_gobj[i][rd->ply];
            if (plicon_gobj)
                Colors_ApplyToModel(plicon_gobj->hsd_object, KIRBYMODEL_PLICON, rand_colors);


            // ensure my plynum exists
            GOBJ *plynum_gobj = g3d->plynum_gobj[i][rd->ply];
            if (plynum_gobj)
            {
                JOBJ *j = plynum_gobj->hsd_object;
                Select_SetUIColor(j, 0, 0, rand_colors[KIRBYPART_BODY]);
            }

            // ensure my plynum2 exists
            GOBJ *plynm2_gobj = g3d->plynm2_gobj[rd->ply];
            if (plynm2_gobj)
            {
                JOBJ *j = plynm2_gobj->hsd_object;
                Select_SetUIColor(j, 1, 0, rand_colors[KIRBYPART_BODY]); // kirby face
                Select_SetUIColor(j, 2, 0, rand_colors[KIRBYPART_BODY]); // numbers
                Select_SetUIColor(j, 2, 1, rand_colors[KIRBYPART_BODY]); // numbers
            }
        }

        // play sound effect
        SFX_Play(FGMMENU_CS_KETTEI); 
    }
}
void Colors_CreateColorShuffler()
{
    // for each rider, add a gobj proc that will shuffle their colors when Z is pressed
    for (int i = 0; i < 4; i++)
    {
        GOBJ *ply_gobj = Ply_GetRiderGObj(i);
        if (!ply_gobj)
            continue;
        
        GObj_AddProc(ply_gobj, Rider_ShuffleColor, RDPRI_INPUT + 1);
    }
}

void Colors_InitColorShuffler()
{
    CODEPATCH_HOOKAPPLY(0x80037aa4);

    CODEPATCH_HOOKAPPLY(0x8003b2d0);
    
    // CODEPATCH_HOOKAPPLY(0x80032304);
    // CODEPATCH_HOOKAPPLY(0x80032f9c);
    
    // on player update
    CODEPATCH_HOOKAPPLY(0x80159f94);
    
    // on minor exit
    CODEPATCH_HOOKAPPLY(0x8003b4b8);
    
    // null stage has gravity of -1
    CODEPATCH_REPLACEINSTRUCTION(0x800cebf4, 0xc0028ee8);

    // CODEPATCH_HOOKAPPLY(0x8015a408);
}