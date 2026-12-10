#ifndef MOD_H_WIDE
#define MOD_H_WIDE

#include "wide/wide.h"

typedef enum WideKind
{
    WIDEKIND_43,
    WIDEKIND_169,
    WIDEKIND_1610,
    WIDEKIND_219,
    WIDEKIND_329,
} WideKind;

typedef struct
{
    float top;
    float bot;
    float left;
    float right;
} CamBounds;

void Wide_Init();
float Wide_GetAspectMult();
float Wide_GetAspectMultLimited();
void Wide_OnOptionChange(int val);
void Wide_CreatePillarbox();
void CObj_AdjustWideOrtho(COBJ *c);
float Wide_GetInverseScale();
void COBJ_GetBounds(COBJ *cam, f32 depth, CamBounds *out);
void Wide_AdjustViewportKeepCentered(CamScissor *view_in, CamScissor *view_out);
#endif