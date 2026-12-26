#ifndef HITSOUND_H
#define HITSOUND_H

#include <stdarg.h>



typedef enum pamuso_hitsound : int {
    PAMUSO_HITSOUND_NORMAL = 1,
    PAMUSO_HITSOUND_WHISTLE = 2,
    PAMUSO_HITSOUND_FINISH = 4,
    PAMUSO_HITSOUND_CLAP = 8,
} pamuso_hitsound;

[[nodiscard("pamuso_hitsound_add: return value discarded, hitsounds are unchanged")]]
int pamuso_hitsound_add(int hitsounds, int hitsound_n, ...);

[[nodiscard("pamuso_hitsound_remove: return value discarded, hitsounds are unchanged")]]
int pamuso_hitsound_remove(int hitsounds, int hitsound_n, ...);

[[nodiscard("pamuso_hitsound_has: return value discarded")]]
bool pamuso_hitsound_has(int hitsounds, int hitsound_n, ...);



#endif
