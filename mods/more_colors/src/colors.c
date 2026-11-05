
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

#include "colors.h"
#include "airride.h"
#include "city.h"
#include "menus.h"
#include "ingame.h"
#include "code_patch/code_patch.h"

UIColor *stc_ui_colors = 0;
int stc_ui_colors_num = -1;

KirbyMaterialLookup kirby_model_mat_lookups[] = {
    // RdKirby
    {
        .num = 4,
        .descs = (KirbyTextureDesc[]) {
            // body
            {
                .part_kind = KIRBYPART_BODY,
                .mat_num = 6,
                .mats = (KirbyMaterialPath[]){
                    {.jobj_idx = 0, .dobj_idx = 0, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 2, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 4, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 15, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 17, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 19, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                },
            },
            // face
            {
                .part_kind = KIRBYPART_BODY,
                .mat_num = 9,
                .mats = (KirbyMaterialPath[]){
                    {.jobj_idx = 0, .dobj_idx = 1, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 3, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 5, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 6, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 9, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 11, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 16, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 18, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 20, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                },
            },
            // blush
            {
                .part_kind = KIRBYPART_BLUSH,
                .mat_num = 9,
                .mats = (KirbyMaterialPath[]){
                    {.jobj_idx = 0, .dobj_idx = 1, .tobj_idx = 0, .tev_kind = TEVCOLOR_0},
                    {.jobj_idx = 0, .dobj_idx = 3, .tobj_idx = 0, .tev_kind = TEVCOLOR_0},
                    {.jobj_idx = 0, .dobj_idx = 5, .tobj_idx = 0, .tev_kind = TEVCOLOR_0},
                    {.jobj_idx = 0, .dobj_idx = 6, .tobj_idx = 0, .tev_kind = TEVCOLOR_0},
                    {.jobj_idx = 0, .dobj_idx = 9, .tobj_idx = 0, .tev_kind = TEVCOLOR_0},
                    {.jobj_idx = 0, .dobj_idx = 11, .tobj_idx = 0, .tev_kind = TEVCOLOR_0},
                    {.jobj_idx = 0, .dobj_idx = 16, .tobj_idx = 0, .tev_kind = TEVCOLOR_0},
                    {.jobj_idx = 0, .dobj_idx = 18, .tobj_idx = 0, .tev_kind = TEVCOLOR_0},
                    {.jobj_idx = 0, .dobj_idx = 20, .tobj_idx = 0, .tev_kind = TEVCOLOR_0},
                },
            },
            // shoes
            {
                .part_kind = KIRBYPART_SHOE,
                .mat_num = 3,
                .mats = (KirbyMaterialPath[]){
                    {.jobj_idx = 0, .dobj_idx = 12, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 13, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                    {.jobj_idx = 0, .dobj_idx = 14, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                },
            },
        },
    },
    // Plicon
    {
        .num = 2,
        .descs = (KirbyTextureDesc[]) {
            // body
            {
                .part_kind = KIRBYPART_BODY,
                .mat_num = 1,
                .mats = (KirbyMaterialPath[]){
                    {.jobj_idx = 1, .dobj_idx = 0, .tobj_idx = 1, .tev_kind = TEVCOLOR_KONST},
                },
            },
            // blush
            {
                .part_kind = KIRBYPART_BLUSH,
                .mat_num = 1,
                .mats = (KirbyMaterialPath[]){
                    {.jobj_idx = 1, .dobj_idx = 0, .tobj_idx = 2, .tev_kind = TEVCOLOR_KONST},
                },
            },
        },
    },
};

void JOBJ_SetTevColor(JOBJ *j, int joint_idx, int dobj_idx, int tobj_idx, TEVColorKind tev_kind, GXColor color)
{
    // // osreport args
    // OSReport("JOBJ_SetTevColor: j=%p, joint_idx=%d, dobj_idx=%d, tobj_idx=%d, tev_kind=%d, color=%p\n", j, joint_idx, dobj_idx, tobj_idx, tev_kind, color);

    // get the dobj
    DOBJ *d = JObj_GetDObjIndex(j, joint_idx, dobj_idx);
    if (!d || !d->mobj)
        return;

    // if tev_kind is none, set the color to the material 
    if (tev_kind == TEVCOLOR_NONE)
    {
        d->mobj->mat->diffuse = color;
        return;
    }

    // get the desired tobj
    int this_tobj_idx = 0;
    TOBJ *t = d->mobj->tobj;
    while (this_tobj_idx < tobj_idx && t)
    {
        t = t->next;
        this_tobj_idx++;
    }

    if (!t)
        return;

    // now edit the color
    if (tev_kind == TEVCOLOR_0)
        t->tev->tev0 = color;
    else if (tev_kind == TEVCOLOR_KONST)
        t->tev->constant = color;
}

void Colors_ApplyToModel(JOBJ *jobj, KirbyModelKind model_kind, GXColor *colors)
{
    if (model_kind >= KIRBYMODEL_NUM)
        return;

    // get the material lookup
    KirbyMaterialLookup *lookup = &kirby_model_mat_lookups[model_kind];

    // apply the colors to the model
    for (int i = 0; i < lookup->num; i++)
    {
        KirbyTextureDesc *desc = &lookup->descs[i];
        for (int j = 0; j < desc->mat_num; j++)
        {
            JOBJ_SetTevColor(jobj, desc->mats[j].jobj_idx, desc->mats[j].dobj_idx, desc->mats[j].tobj_idx, desc->mats[j].tev_kind, colors[desc->part_kind]);
        }
    }
}

// Shared Select Functions
void Select_SetUIColor(JOBJ *j, int joint_idx, int dobj_idx, GXColor color) // function to manually set the color of a UI element
{
    DOBJ *d = JObj_GetDObjIndex(j, joint_idx, dobj_idx);
    d->mobj->mat->diffuse = color;

    AOBJ *a = d->mobj->aobj;
    if (a)
        a->flags |= AOBJ_NO_ANIM;
}
int Select_ColorToAnim(int color_idx)
{
    int *dol_color_indices = (int *)0x804af51c;

    if (color_idx <= 7) // for vanilla colors, use the lookup table in the dol
        return dol_color_indices[color_idx];
    else
        return color_idx;
}
void Select_UpdatePlyBoard(JOBJ *j, int p_kind, int anim_frame, ElementColorDesc *desc)
{
    // set correct ply anim frame
    JObj_SetFrameAndRate(j, anim_frame, 0);

    // check to override with CPU colors
    if (p_kind == 1) // when adjusting a CPU, always use grey for some elements
    {
        static GXColor cpu_col_fill = {178, 178, 178, 255};
        static GXColor cpu_col_border = {168, 168, 168, 255};
        static GXColor cpu_col_under = {188, 188, 188, 255};
        static GXColor cpu_col_top = {188, 188, 188, 255};
        static GXColor cpu_col_bot = {178, 178, 178, 255};

        desc[0].col = &cpu_col_fill;
        desc[1].col = &cpu_col_border;
        desc[2].col = &cpu_col_under;
        desc[3].col = &cpu_col_top;
        desc[4].col = &cpu_col_bot;
    }

    // apply all colors
    while (desc->joint_idx != -1)
    {
        Select_SetUIColor(j, desc->joint_idx, desc->dobj_idx, *desc->col);
        desc++;
    }
}

void Colors_Init()
{
    HSD_Archive *archive = Archive_LoadFile(COLORDATA_FILENAME);
    if (!archive)
    {
        OSReport("MoreColors: %s not found on disc, aborting.\n", COLORDATA_FILENAME);
        return;
    }
    
    RdKirbyColors *kirby_colors = (RdKirbyColors *)Archive_GetPublicAddress(archive, COLORDATA_SYMBOLNAME);
    if (!kirby_colors)
    {
        OSReport("MoreColors: %s does not contain symbol %s, aborting.\n", COLORDATA_FILENAME, COLORDATA_SYMBOLNAME);
        return;
    }

    stc_ui_colors = kirby_colors->colors;
    stc_ui_colors_num = kirby_colors->num;

    Colors_ApplyPatches();
}

// Apply Patches
void Colors_ApplyPatches()
{
    // Generic Select Function
    CODEPATCH_REPLACEFUNC(0x80009630, Select_ColorToAnim); // color index to anim frame

    AirRideSelect_Init();
    CitySelect_Init();
    Game_Init();
    Menus_Init();
}