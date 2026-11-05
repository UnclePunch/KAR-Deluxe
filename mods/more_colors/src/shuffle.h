#ifndef MORECOLORS_H_SHUFFLE
#define MORECOLORS_H_SHUFFLE

#include "datatypes.h"
#include "colors.h"

#define PLYSEL_ORTHOCAM_WIDTH 10.0f
#define PLYSEL_KIRBY_ROTATION (32.f * M_1DEGREE)

void Colors_InitColorShuffler();
void Colors_CreateColorShuffler();
void SelectPly_InitColorShuffler();
void SelectPly_CreateShuffleColor();

#endif