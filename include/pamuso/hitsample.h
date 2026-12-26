#ifndef HITSAMPLE_H
#define HITSAMPLE_H

#include <stddef.h>



typedef enum pamuso_sampleset : int {
    PAMUSO_SAMPLESET_NONE = 0x0,
    PAMUSO_SAMPLESET_NORMAL = 0x1,
    PAMUSO_SAMPLESET_SOFT = 0x2,
    PAMUSO_SAMPLESET_DRUM = 0x4,
} pamuso_sampleset;

typedef struct pamuso_hitsample {
    int normal_set;
    int addition_set;
    int index;
    int volume;
    const char* filename;
} pamuso_hitsample;

// Valid sample extension according to https://osu.ppy.sh/wiki/en/Guides/Compressing_files#audio
// .ogg .wav .mp3
// NOTE: I expect ppl using just .ogg and .wav for samples.
// NOTE: You should never use mp3 for samples, but it check for it in case someone really needs mp3.
// NOTE: see "pamuso/src/hitsample.c" for more details.

[[nodiscard("pamuso_hitsample_default: return value discarded")]]
bool pamuso_hitsample_file_is_valid(const char* file_extension);



#endif
