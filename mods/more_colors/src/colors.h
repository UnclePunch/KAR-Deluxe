#ifndef MORECOLORS_H
#define MORECOLORS_H

#include "gx.h"

#define COLORDATA_FILENAME      "RdKirbyColors.dat"
#define COLORDATA_SYMBOLNAME    "rdKirbyColors"

#define COLORTEX_FILENAME      "RdKirbyMore"

typedef struct UIColor
{
    GXColor main;
    GXColor dark;
    GXColor bright;
    GXColor hud;
} UIColor;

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
    KIRBYMODEL_PLICON,
    KIRBYMODEL_NUM,
} KirbyModelKind;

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

void Select_SetUIColor(JOBJ *j, int joint_idx, int dobj_idx, GXColor color);
int Select_ColorToAnim(int color_idx);
void Select_UpdatePlyBoard(JOBJ *j, int p_kind, int anim_frame, ElementColorDesc *desc);

void Colors_ApplyToModel(JOBJ *j, KirbyModelKind model_kind, GXColor *colors);

void Colors_ApplyPatches();
void Colors_Init();
#endif