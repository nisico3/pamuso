#include <stdio.h>
#include <stdlib.h>

#include <pamuso/timingpoint.h>

int main(void) {
    const int testEffects[4] = { 0, 1, 8, 9 };

    const bool expectedHasKiai[4] = { false, true, false, true };
    for (size_t i = 0; i < 4; i++) {
        bool result = pamuso_has_kiai(testEffects[i]);
        if (result != expectedHasKiai[i]) {
            printf("Test pamuso_has_kiai failed: expected %d, got %d\n", expectedHasKiai[i], result);
            return EXIT_FAILURE;
        }
    }

    const int expectedKiaiOn[4] = { 1, 1, 9, 9 };
    for (size_t i = 0; i < 4; i++) {
        int result = pamuso_set_kiai(testEffects[i], true);
        if (result != expectedKiaiOn[i]) {
            printf("Test pamuso_set_kiai true failed: expected %d, got %d\n", expectedKiaiOn[i], result);
            return EXIT_FAILURE;
        }
    }

    const int expectedKiaiOff[4] = { 0, 0, 8, 8 };
    for (size_t i = 0; i < 4; i++) {
        int result = pamuso_set_kiai(testEffects[i], false);
        if (result != expectedKiaiOff[i]) {
            printf("Test pamuso_set_kiai false failed: expected %d, got %d\n", expectedKiaiOff[i], result);
            return EXIT_FAILURE;
        }
    }

    const bool expectedHasOmitBarline[4] = { false, false, true, true };
    for (size_t i = 0; i < 4; i++) {
        bool result = pamuso_has_omit_barline(testEffects[i]);
        if (result != expectedHasOmitBarline[i]) {
            printf("Test pamuso_has_omit_barline failed: expected %d, got %d\n", expectedHasOmitBarline[i], result);
            return EXIT_FAILURE;
        }
    }

    const int expectedOmitBarlineOn[4] = { 8, 9, 8, 9 };
    for (size_t i = 0; i < 4; i++) {
        int result = pamuso_set_omit_barline(testEffects[i], true);
        if (result != expectedOmitBarlineOn[i]) {
            printf("Test pamuso_set_omit_barline true failed: expected %d, got %d\n", expectedOmitBarlineOn[i], result);
            return EXIT_FAILURE;
        }
    }

    const int expectedOmitBarlineOff[4] = { 0, 1, 0, 1 };
    for (size_t i = 0; i < 4; i++) {
        int result = pamuso_set_omit_barline(testEffects[i], false);
        if (result != expectedOmitBarlineOff[i]) {
            printf("Test pamuso_set_omit_barline false failed: expected %d, got %d\n", expectedOmitBarlineOff[i], result);
            return EXIT_FAILURE;
        }
    }

    const double beatLengths[4] = { 500, 400, 300, 250 };
    const int bpms[4] = { 120, 150, 200, 240 };
    for (size_t i = 0; i < 4; i++) {
        int result = (int)pamuso_convert_to_bpm(beatLengths[i]);
        if (result != bpms[i]) {
            printf("Test pamuso_convert_to_bpm failed: expected %f, got %f\n", bpms[i], result);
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
