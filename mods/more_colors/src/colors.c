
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

KirbyColor g_ply_kirby_colors[4];

KirbyColor g_kirby_colors_cpu = {
    .model[KIRBYPART_BODY] = (GXColor){197, 197, 197},
    .model[KIRBYPART_BLUSH] = (GXColor){123, 123, 123},
    .model[KIRBYPART_SHOE] = (GXColor){0, 0, 0},
};
KirbyColor g_kirby_colors_default[] = {
    // pink
    {
        .name = "Pink",
        .bright_kind = BRIGHTKIND_LIGHT,
        .model = 
        {
            {255, 170, 189, 255},   // body
            {249, 121, 175, 255},   // cheek
            {251, 30, 0, 255},      // shoes
        },
        .contrast_a = {191, 62, 126, 255},
        .contrast_b = {255, 190, 230, 255},
        .select_ply = {255, 82, 168, 255},
        .game_hud = {255, 170, 202, 255},
    },
    // yellow
    {
        .name = "Yellow",
        .bright_kind = BRIGHTKIND_LIGHT,
        .model = 
        {
            {255, 235, 82, 255},    // body
            {255, 159, 82, 255},    // cheek
            {255, 152, 5, 255},     // shoes
        },
        .contrast_a = {191, 152, 38, 255},
        .contrast_b = {255, 241, 228, 255},
        .select_ply = {255, 203, 50, 255},
        .game_hud = {255, 239, 73, 255},
    },
    // blue
    {
        .name = "Blue",
        .bright_kind = BRIGHTKIND_LIGHT,
        .model = 
        {
            {90, 201, 255, 255},    // body
            {74, 121, 255, 255},    // cheek
            {5, 91, 255, 255},      // shoes
        },
        .contrast_a = {76, 76, 181, 255},
        .contrast_b = {221, 230, 239, 255},
        .select_ply = {101, 101, 242, 255},
        .game_hud = {77, 198, 247, 255},
    },
    // green
    {
        .name = "Green",
        .bright_kind = BRIGHTKIND_LIGHT,
        .model = 
        {
            {169, 249, 127, 255},   // body
            {31, 174, 23, 255},     // cheek
            {0, 182, 36, 255},      // shoes
        },
        .contrast_a = {0, 148, 0, 255},
        .contrast_b = {226, 237, 221, 255},
        .select_ply = {0, 198, 0, 255},
        .game_hud = {158, 235, 105, 255},
    },
    // white
    {
        .name = "White",
        .bright_kind = BRIGHTKIND_LIGHT,
        .model = 
        {
            {255, 255, 255, 255},   // body
            {247, 208, 206, 255},   // cheek
            {84, 86, 84, 255},      // shoes
        },
        .contrast_a = {191, 191, 191, 255},
        .contrast_b = {203, 203, 203, 255},
        .select_ply = {255, 255, 255, 255},
        .game_hud = {235, 235, 235, 255},
    },
    // purple
    {
        .name = "Purple",
        .bright_kind = BRIGHTKIND_LIGHT,
        .model = 
        {
            {226, 95, 255, 255},    // body
            {198, 40, 206, 255},    // cheek
            {115, 0, 145, 255},     // shoes
        },
        .contrast_a = {133, 57, 152, 255},
        .contrast_b = {244, 243, 255, 255},
        .select_ply = {178, 76, 203, 255},
        .game_hud = {235, 109, 255, 255},
    },
    // brown
    {
        .name = "Brown",
        .bright_kind = BRIGHTKIND_LIGHT,
        .model = 
        {
            {93, 60, 35, 255},      // body
            {129, 79, 38, 255},     // cheek
            {162, 110, 66, 255},    // shoes
        },
        .contrast_a = {117, 73, 39, 255},
        .contrast_b = {255, 243, 240, 255},
        .select_ply = {157, 97, 53, 255},
        .game_hud = {150, 97, 77, 255},
    },
    // red
    {
        .name = "Red",
        .bright_kind = BRIGHTKIND_LIGHT,
        .model = 
        {
            {255, 42, 53, 255},     // body
            {186, 6, 10, 255},      // cheek
            {103, 6, 0, 255},       // shoes
        },
        .contrast_a = {162, 47, 47, 255},
        .contrast_b = {255, 228, 228, 255},
        .select_ply = {216, 63, 63, 255},
        .game_hud = {255, 93, 101, 255},
    },
    // carbon
    {
        .name = "Carbon",
        .model = 
        {
            {112, 112, 112, 255},     // body
            {240, 150, 14, 255},      // cheek
            {248, 143, 6, 255},       // shoes
        },
    },
    // amazing green
    {
        .name = "KatAM Green",
        .model = 
        {
            {120, 248, 40, 255},     // body
            {210, 120, 2, 255},      // cheek
            {214, 107, 0, 255},       // shoes
        },
    },
    // snow 
    {
        .name = "Snow",
        .model = 
        {
            {248, 248, 248, 255},     // body
            {248, 113, 70, 255},      // cheek
            {243, 67, 20, 255},       // shoes
        },
    },
    // ocean 
    {
        .name = "Ocean",
        .model = 
        {
            {152, 248, 224, 255},     // body
            {25, 184, 224, 255},      // cheek
            {8, 176, 224, 255},       // shoes
        },
    },
    // sapphire 
    {
        .name = "Sapphire",
        .model = 
        {
            {120, 152, 232, 255},     // body
            {89, 36, 195, 255},      // cheek
            {80, 0, 184, 255},       // shoes
        },
    },
    // grape 
    {
        .name = "Grape",
        .model = 
        {
            {181, 154, 255, 255},     // body
            {181, 70, 139, 255},      // cheek
            {171, 55, 125, 255},       // shoes
        },
    },
    // emerald 
    {
        .name = "Emerald",
        .model = 
        {
            {115, 251, 189, 255},     // body
            {245, 168, 83, 255},      // cheek
            {248, 200, 16, 255},       // shoes
        },
    },
    // amazing orange 
    {
        .name = "KatAM Orange",
        .model = 
        {
            {248, 176, 24, 255},     // body
            {248, 88, 8, 255},      // cheek
            {241, 69, 0, 255},       // shoes
        },
    },
    // chocolate
    {
        .name = "Chocolate",
        .model = 
        {
            {178, 116, 91, 255},     // body
            {117, 76, 65, 255},      // cheek
            {106, 82, 77, 255},       // shoes
        },
    },
    // cherry
    {
        .name = "Cherry",
        .model = 
        {
            {248, 144, 216, 255},     // body
            {50, 158, 103, 255},      // cheek
            {40, 139, 83, 255},       // shoes
        },
    },
    // chalk
    {
        .name = "Chalk",
        .model = 
        {
            {216, 216, 216, 255},     // body
            {126, 126, 126, 255},      // cheek
            {120, 120, 120, 255},       // shoes
        },
    },
    // shadow
    {
        .name = "Shadow",
        .model = 
        {
            {128, 128, 144, 255},     // body
            {68, 68, 91, 255},      // cheek
            {56, 56, 76, 255},       // shoes
        },
    },
    // ivory
    {
        .name = "Ivory",
        .model = 
        {
            {248, 232, 184, 255},     // body
            {201, 115, 28, 255},      // cheek
            {200, 112, 24, 255},       // shoes
        },
    },
    // citrus
    {
        .name = "Citrus",
        .model = 
        {
            {248, 248, 80, 255},     // body
            {127, 233, 20, 255},      // cheek
            {120, 232, 16, 255},       // shoes
        },
    },
    // amazing white
    {
        .name = "KatAM White",
        .model = 
        {
            {248, 248, 248, 255},     // body
            {235, 235, 235, 255},      // cheek
            {232, 232, 232, 255},       // shoes
        },
    },
    // amazing lavender
    {
        .name = "KatAM Lavender",
        .model = 
        {
            {216, 168, 248, 255},     // body
            {163, 115, 218, 255},      // cheek
            {160, 112, 216, 255},       // shoes
        },
    },
    // dee brown
    {
        .name = "Dee Brown",
        .model = 
        {
            {239, 124, 27, 255},        // body
            {255, 191, 64, 255},        // cheek
            {248, 182, 44, 255},        // shoes
        },
    },
    // meta navy
    {
        .name = "Meta Navy",
        .model = 
        {
            {71, 76, 130, 255},        // body
            {231, 113, 181, 255},        // cheek
            {141, 87, 188, 255},        // shoes
        },
    },
    // mint chocolate
    {
        .name = "Mint Chocolate",
        .model = 
        {
            {95, 225, 178, 255},        // body
            {152, 114, 82, 255},        // cheek
            {127, 93, 77, 255},        // shoes
        },
    },
    // rick cream
    {
        .name = "Rick Cream",
        .model = 
        {
            {232, 219, 206, 255},        // body
            {255, 200, 86, 255},        // cheek
            {247, 122, 182, 255},        // shoes
        },
    },
    // kine aqua
    {
        .name = "Kine Aqua",
        .model = 
        {
            {88, 202, 255, 255},        // body
            {255, 213, 79, 255},        // cheek
            {255, 218, 71, 255},        // shoes
        },
    },
    // coo purple
    {
        .name = "Coo Purple",
        .model = 
        {
            {187, 132, 255, 255},        // body
            {255, 255, 255, 255},        // cheek
            {253, 201, 61, 255},        // shoes
        },
    },
    // kawasaki sunset
    {
        .name = "Kawasaki Sunset",
        .model = 
        {
            {224, 135, 72, 255},        // body
            {224, 135, 72, 255},        // cheek
            {213, 74, 115, 255},        // shoes
        },
    },
    // marx lilac
    {
        .name = "Marx Lilac",
        .model = 
        {
            {238, 204, 255, 255},        // body
            {243, 131, 213, 255},        // cheek
            {124, 83, 71, 255},        // shoes
        },
    },
    // chuchu rosy
    {
        .name = "Chuchu Rosy",
        .model = 
        {
            {255, 116, 187, 255},        // body
            {255, 67, 94, 255},        // cheek
            {85, 214, 255, 255},        // shoes
        },
    },
    // pumpkin
    {
        .name = "Pumpkin",
        .model = 
        {
            {255, 112, 58, 255},        // body
            {206, 84, 51, 255},        // cheek
            {97, 148, 87, 255},        // shoes
        },
    },
    // zan lightning
    {
        .name = "Zan Lightning",
        .model = 
        {
            {255, 226, 109, 255},        // body
            {255, 170, 67, 255},        // cheek
            {149, 86, 164, 255},        // shoes
        },
    },
};
int g_kirby_colors_default_num = GetElementsIn(g_kirby_colors_default);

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
    // Plicon - used in 3d scene to indicate player's positions who are outside of view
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
    // DamageP 
    {
        .num = 3,
        .descs = (KirbyTextureDesc[]) {
            // background
            {
                .part_kind = KIRBYPART_BODY,
                .mat_num = 1,
                .mats = (KirbyMaterialPath[]){
                    {.jobj_idx = 2, .dobj_idx = 0, .tobj_idx = 0, .tev_kind = TEVCOLOR_KONST},
                },
            },
            // body
            {
                .part_kind = KIRBYPART_BODY,
                .mat_num = 1,
                .mats = (KirbyMaterialPath[]){
                    {.jobj_idx = 2, .dobj_idx = 0, .tobj_idx = 1, .tev_kind = TEVCOLOR_KONST},
                },
            },
            // blush
            {
                .part_kind = KIRBYPART_BLUSH,
                .mat_num = 1,
                .mats = (KirbyMaterialPath[]){
                    {.jobj_idx = 2, .dobj_idx = 0, .tobj_idx = 2, .tev_kind = TEVCOLOR_KONST},
                },
            },
        },
    },
    // Kicon - stadium select
    {
        .num = 2,
        .descs = (KirbyTextureDesc[]) {
            // body
            {
                .part_kind = KIRBYPART_BODY,
                .mat_num = 1,
                .mats = (KirbyMaterialPath[]){
                    {.jobj_idx = 0, .dobj_idx = 0, .tobj_idx = 1, .tev_kind = TEVCOLOR_KONST},
                },
            },
            // blush
            {
                .part_kind = KIRBYPART_BLUSH,
                .mat_num = 1,
                .mats = (KirbyMaterialPath[]){
                    {.jobj_idx = 0, .dobj_idx = 0, .tobj_idx = 2, .tev_kind = TEVCOLOR_KONST},
                },
            },
        },
    },
    // Kicon - results screens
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

// https://stackoverflow.com/questions/596216/formula-to-determine-perceived-brightness-of-rgb-color
float RBG_GetLuma(GXColor c) 
{
    return (0.2126 * c.r + 0.7152 * c.g + 0.0722 * c.b) / 255.0; 
}
u8 RGB_Blend(u8 from, u8 to, float t) 
{
    return (u8)(from + (to - from) * t + 0.5);
}
GXColor RGB_Lighten(GXColor c, float t) 
{
    return (GXColor){RGB_Blend(c.r, 255, t), RGB_Blend(c.g, 255, t), RGB_Blend(c.b, 255, t)};
}
GXColor RGB_Darken(GXColor c, float t) 
{
    return (GXColor){RGB_Blend(c.r, 0, t), RGB_Blend(c.g, 0, t), RGB_Blend(c.b, 0, t)};
}
ColorBrightKind RGB_GetContrastColors(GXColor in, GXColor *out_a, GXColor *out_b)
{
    float y = RBG_GetLuma(in);
    OSReport("luma for color (%d %d %d) is %.2f\n", in.r, in.g, in.b, y);

    if (y < DARK_THRESHOLD)
    { 
        *out_a = RGB_Lighten(in, 0.3); // 0.8
        *out_b = RGB_Lighten(in, 0.2);  // 0.45
        return BRIGHTKIND_DARK;
    } 
    else if (y > BRIGHT_THRESHOLD)
    {
        *out_a = RGB_Darken(in, 0.3);  // 0.8
        *out_b = RGB_Darken(in, 0.2);   // 0.45
        return BRIGHTKIND_LIGHT;
    } 
    else 
    {
        *out_a = RGB_Darken(in, 0.40);  // 0.6
        *out_b = RGB_Lighten(in, 0.2);  // 0.6
        return BRIGHTKIND_LIGHT;
    }
}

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

void Colors_ApplyToModel(JOBJ *jobj, KirbyModelKind model_kind, int color_idx)
{
    if (model_kind >= KIRBYMODEL_NUM)
        return;

    KirbyColor *color;
    
    if (color_idx == -1)
        color = &g_kirby_colors_cpu;
    else
        color = &g_kirby_colors_default[color_idx];

    // get the material lookup
    KirbyMaterialLookup *lookup = &kirby_model_mat_lookups[model_kind];

    // apply the colors to the model
    for (int i = 0; i < lookup->num; i++)
    {
        KirbyTextureDesc *desc = &lookup->descs[i];
        for (int j = 0; j < desc->mat_num; j++)
        {
            JOBJ_SetTevColor(jobj, desc->mats[j].jobj_idx, desc->mats[j].dobj_idx, desc->mats[j].tobj_idx, desc->mats[j].tev_kind, color->model[desc->part_kind]);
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
    Colors_ApplyPatches();
}

// Apply Patches
void Colors_ApplyPatches()
{
    // Generic Select Function
    CODEPATCH_REPLACEFUNC(0x80009630, Select_ColorToAnim); // color index to anim frame

    // init custom colors
    for (int i = 8; i < g_kirby_colors_default_num; i++)
    {
        KirbyColor *colors = &g_kirby_colors_default[i];

        // generate contrasting colors of the main body
        colors->bright_kind = RGB_GetContrastColors(colors->model[KIRBYPART_BODY], 
                                                    &colors->contrast_a, 
                                                    &colors->contrast_b);

        colors->game_hud = colors->model[KIRBYPART_BODY];
        colors->select_ply = colors->model[KIRBYPART_BODY];
    }

    AirRideSelect_Init();
    CitySelect_Init();
    Game_Init();
    Menus_Init();
}