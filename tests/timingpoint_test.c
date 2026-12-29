#include <stdio.h>
#include <stdlib.h>

#include <pamuso/timingpoint.h>

int main(void) {
    const double beatLengths[4] = { 500, 400, 300, 250 };
    const int bpms[4] = { 120, 150, 200, 240 };
    for (size_t i = 0; i < 4; i++) {
        int result = (int)pamuso_convert_to_bpm(beatLengths[i]);
        if (result != bpms[i]) {
            printf("Test pamuso_convert_to_bpm failed: expected %d, got %d\n", bpms[i], result);
            return EXIT_FAILURE;
        }
    }

    for (size_t i = 0; i < 4; i++) {
        double result = pamuso_convert_to_beat_length((double)bpms[i]);
        if (result != beatLengths[i]) {
            printf("Test pamuso_convert_to_beat_length failed: expected %f, got %f\n", beatLengths[i], result);
            return EXIT_FAILURE;
        }
    }

    const double inheritedBeatLengths[4] = { -200, -100, -50, -25 };
    const double sliderVelocities[4] = { 0.5, 1, 2, 4 };
    for (size_t i = 0; i < 4; i++) {
        double result = pamuso_convert_to_slider_velocity(inheritedBeatLengths[i]);
        if (result != sliderVelocities[i]) {
            printf("Test pamuso_convert_to_slider_velocity failed: expected %f, got %f\n", sliderVelocities[i], result);
            return EXIT_FAILURE;
        }
    }

    for (size_t i = 0; i < 4; i++) {
        double result = pamuso_convert_to_inherited_beat_length(sliderVelocities[i]);
        if (result != inheritedBeatLengths[i]) {
            printf("Test pamuso_convert_to_inherited_beat_length failed: expected %f, got %f\n", inheritedBeatLengths[i], result);
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}
