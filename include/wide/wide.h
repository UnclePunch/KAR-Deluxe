#ifndef MOD_H_WIDEEXPORT
#define MOD_H_WIDEEXPORT

#include "datatypes.h"
#include "obj.h"

#define WIDE_VERSION_MAJOR 2
#define WIDE_VERSION_MINOR 0

// this is the width of the original perspective screen camera
#define ORIG_WIDTH (60.68)
#define ORIG_HEIGHT (48.36)
#define ORIG_ASPECT (1.255375)

typedef enum WideAlign
{
    WIDEALIGN_LEFT,
    WIDEALIGN_RIGHT,
    WIDEALIGN_CENTER,
} WideAlign;

typedef enum HeightAlign
{
    HEIGHTALIGN_BOTTOM,
    HEIGHTALIGN_TOP,
    HEIGHTALIGN_CENTER,
} HeightAlign;

typedef enum SplitscreenKind
{
    SPLITKIND_NONE,
    SPLITKIND_GAME,
    SPLITKIND_MNRADAR,
} SplitscreenKind;

typedef struct WideExport
{
    void (*HUDAdjust_Element)(GOBJ *g, int joint_index, int is_offset, SplitscreenKind split_kind, WideAlign x_align, HeightAlign y_align);
    void (*HUDAdjust_Camera)(COBJ *c);
    float (*Wide_GetAspectMult)();
    void (*CObj_AdjustWideOrtho)(COBJ *c);
} WideExport;

#endif