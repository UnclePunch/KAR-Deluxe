#ifndef MORECOLORS_H_SELECTPLY
#define MORECOLORS_H_SELECTPLY

#include "datatypes.h"
#include "colors.h"

#define PLYSEL_MENU_COBJPRI  (4)
#define PLYSEL_VIEW_COBJPRI  (6)
#define PLYSEL_WINDOW_COBJPRI (7)
    #define PLYSEL_WINDOW_GXLINK (18)
#define PLYSEL_TEXT_COBJPRI  (8)

#define PLYVIEW_USECUSTOMANIM (1)

#define PLYVIEW_ORTHOCAM_WIDTH (640.f / 64.0f)
#define PLYVIEW_ORTHOCAM_HEIGHT (480.f / 64.0f)
#define PLYVIEW_KIRBY_ROTATION (32.f * M_1DEGREE)

#define PLYVIEW_DISPLAYCOLORNAME (0)

#define PLYVIEW_ENABLE (1)
#define PLYVIEW_ASYNCLOAD (1)                        // enter the player select and wait for the necessary files asyncronously  
#define PLYVIEW_ASYNCLOAD_KIRBYJOINWAITSTATE (0)     // kirby will enter wait state if p_kind is active when the async load finishes
#define PLYVIEW_ASYNCLOAD_WAITALL (0)                // wait on all preloaded files or just the ones we need


/*

menu cobj renders gxlinks at pri 4
    0, 1, 2,   4

text cobj renders gxlinks at pri 5
             3

3d cobj renders gxlinks at pri 6
    0,             6, 12, 13

--------------------------------------------------

menu cobj renders gxlinks at pri 4
    0, 1, 2,   4

3d cobj renders gxlinks at pri 5
    0,             6, 12, 13

NEW menu cobj renders gxlinks at pri 6
                 18

CHANGED text cobj renders gxlinks at pri 7
             3

*/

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