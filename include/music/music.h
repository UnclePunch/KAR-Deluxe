#ifndef MOD_H_MUSICEXPORT
#define MOD_H_MUSICEXPORT

#include "datatypes.h"
#include "obj.h"

#define MUSIC_VERSION_MAJOR 2
#define MUSIC_VERSION_MINOR 0

typedef struct MusicExport
{
    int (*SongData_PlayRandomSong)(int volume);
    int (*SongData_PlayRandomStageSong)();
} MusicExport;

#endif