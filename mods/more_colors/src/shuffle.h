#ifndef MORECOLORS_H_SHUFFLE
#define MORECOLORS_H_SHUFFLE

#include "datatypes.h"
#include "colors.h"

#define PLYSEL_ORTHOCAM_WIDTH (640.f / 50.0f)
#define PLYSEL_ORTHOCAM_HEIGHT (480.f / 50.0f)
#define PLYSEL_KIRBY_ROTATION (32.f * M_1DEGREE)

void Colors_InitColorShuffler();
void Colors_CreateColorShuffler();
void SelectPly_InitColorShuffler();
void SelectPly_CreateShuffleColor();

#endif