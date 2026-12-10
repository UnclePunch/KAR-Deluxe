#ifndef MORECOLORS_H
#define MORECOLORS_H

#include "gx.h"

#define COLORDATA_FILENAME      "RdKirbyColors.dat"
#define COLORDATA_SYMBOLNAME    "rdKirbyColors"

#define COLORTEX_FILENAME      "RdKirbyMore"

#define DARK_THRESHOLD   0.2
#define BRIGHT_THRESHOLD 0.67
typedef enum TEVColorKind
{
    TEVCOLOR_NONE,
    TEVCOLOR_0,
    TEVCOLOR_KONST,
} TEVColorKind;

typedef enum KirbyPartKind
{
    KIRBYPART_BODY,
    KIRBYPART_BLUSH,
    KIRBYPART_SHOE,
    KIRBYPART_NUM,
} KirbyPartKind;

typedef enum KirbyModelKind
{
    KIRBYMODEL_RDKIRBY,
    KIRBYMODEL_PLICON,              // used in 3d scene to indicate player's positions who are outside of view
    KIRBYMODEL_DAMAGEP,             // shown in-game when kirby gets hit
    KIRBYMODEL_SELSTADIUMKICON,     //
    KIRBYMODEL_MNRESULTSKICON,      //
    KIRBYMODEL_NUM,
} KirbyModelKind;

typedef enum ColorBrightKind
{
    BRIGHTKIND_LIGHT,
    BRIGHTKIND_DARK,
} ColorBrightKind;

typedef struct UIColor
{
    GXColor main;
    GXColor dark;
    GXColor bright;
    GXColor hud;
} UIColor;

typedef struct KirbyColor
{
    char *name;
    ColorBrightKind bright_kind;
    GXColor model[KIRBYPART_NUM];
    GXColor contrast_a;
    GXColor contrast_b;
    GXColor select_ply;
    GXColor game_hud;
} KirbyColor;

typedef struct RdKirbyColors
{
    int num;
    UIColor *colors;
} RdKirbyColors;

typedef struct ElementColorDesc
{
    s16 joint_idx;
    s16 dobj_idx;
    GXColor *col;
} ElementColorDesc;

typedef struct BrightnessFactorDesc
{
    ColorBrightKind bright_kind;
    float brightness;
    float factor_a;
    float factor_b;
} BrightnessFactorDesc;

typedef struct KirbyMaterialPath
{
    u8 jobj_idx;
    u8 dobj_idx;
    u8 tobj_idx;
    TEVColorKind tev_kind : 8;
} KirbyMaterialPath;

typedef struct KirbyTextureDesc
{
    KirbyPartKind part_kind : 8;    // to know which color to use
    u8 mat_num;
    KirbyMaterialPath *mats;
} KirbyTextureDesc;

typedef struct KirbyMaterialLookup
{
    u8 num;
    KirbyTextureDesc *descs;
} KirbyMaterialLookup;

float RGB_GetBrightness(GXColor color);
GXColor RGB_Scale(GXColor color, float factor);
GXColor RGB_GetContrastColor(GXColor color);
ColorBrightKind RGB_GetContrastColors(GXColor in, GXColor *out_a, GXColor *out_b);

ColorBrightKind contrasting_colors(GXColor in, GXColor *out1, GXColor *out2);

void Select_SetUIColor(JOBJ *j, int joint_idx, int dobj_idx, GXColor color);
int Select_ColorToAnim(int color_idx);
void Select_UpdatePlyBoard(JOBJ *j, int p_kind, int anim_frame, ElementColorDesc *desc);

void Colors_ApplyToModel(JOBJ *j, KirbyModelKind model_kind, int color_idx);

void Colors_ApplyPatches();
void Colors_Init();
#endif