#ifndef MORECOLORS_H_SELECTPLY
#define MORECOLORS_H_SELECTPLY

#include "datatypes.h"
#include "colors.h"

#define PLYSEL_USECUSTOMANIM (1)

#define PLYSEL_ORTHOCAM_WIDTH (640.f / 64.0f)
#define PLYSEL_ORTHOCAM_HEIGHT (480.f / 64.0f)
#define PLYSEL_KIRBY_ROTATION (32.f * M_1DEGREE)

#define PLYSEL_DISPLAYCOLORNAME (0)

#define PLYSEL_ENABLE (1)
#define PLYSEL_ASYNCLOAD (1)                        // enter the player select and wait for the necessary files asyncronously  
#define PLYSEL_ASYNCLOAD_KIRBYJOINWAITSTATE (0)     // kirby will enter wait state if p_kind is active when the async load finishes
#define PLYSEL_ASYNCLOAD_WAITALL (0)                // wait on all preloaded files or just the ones we need

typedef enum SelectPlyMotionKind
{
    SELPLYMOTIONKIND_WAIT,
    SELPLYMOTIONKIND_SELECTENTRYR,
    SELPLYMOTIONKIND_SELECTENTRYL,
} SelectPlyMotionKind;

typedef struct SelectPlyTextData
{
    int ply;
    Text *t;
} SelectPlyTextData;

void SelectPly_InitModelView();
void SelectPly_CreateModelView();
void SelectPly_CreateShuffleColor();
void SelectPly_UpdatePlyModel(int ply, int prev_p_kind, int p_kind, int color);
void SelectPly_RiderCreateThink(GOBJ *g);
void SelectPly_RiderCreateAll();

void Rider_CustomWaitEnter(RiderData *rd);
void Rider_SelectWaitEnter(RiderData *rd);
void Rider_SelectEntryEnter(RiderData *rd);
#endif