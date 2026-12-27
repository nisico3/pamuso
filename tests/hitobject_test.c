#include <stdio.h>
#include <stdlib.h>

#include <pamuso/hitobject.h>

int main(void) {
    const int hitobjectTestType = 118;
    const int validTypes[6] = { 21, 38, 124, 1, 2, 128 };

    #define EXPECTED_CIRCLE false
    bool isCircle = pamuso_is_circle(hitobjectTestType);
    if (isCircle != EXPECTED_CIRCLE) {
        printf("Test pamuso_is_circle failed: expected: %d but found: %d\n", EXPECTED_CIRCLE, isCircle);
        return EXIT_FAILURE;
    }

    #define EXPECTED_SLIDER true
    bool isSlider = pamuso_is_slider(hitobjectTestType);
    if (isSlider != EXPECTED_SLIDER) {
        printf("Test pamuso_is_slider failed: expected: %d but found: %d\n", EXPECTED_SLIDER, isSlider);
        return EXIT_FAILURE;
    }

    #define EXPECTED_SPINNER false
    bool isSpinner = pamuso_is_spinner(hitobjectTestType);
    if (isSpinner != EXPECTED_SPINNER) {
        printf("Test pamuso_is_spinner failed: expected: %d but found: %d\n", EXPECTED_SPINNER, isSpinner);
        return EXIT_FAILURE;
    }

    #define EXPECTED_HOLD false
    bool isHold = pamuso_is_hold(hitobjectTestType);
    if (isHold != EXPECTED_HOLD) {
        printf("Test pamuso_is_hold failed: expected: %d but found: %d\n", EXPECTED_HOLD, isHold);
        return EXIT_FAILURE;
    }

    #define EXPECTED_NEW_COMBO true
    bool hasNewCombo = pamuso_has_new_combo(hitobjectTestType);
    if (hasNewCombo != EXPECTED_NEW_COMBO) {
        printf("Test pamuso_has_new_combo failed: expected: %d but found: %d\n", EXPECTED_NEW_COMBO, hasNewCombo);
        return EXIT_FAILURE;
    }

    const int expectedGetValid[6] = { 16, 32, 112, 0, 0, 0 };
    for (size_t i = 0; i < 6; i++) {
        int result = pamuso_get_combo_skip(validTypes[i]);
        if (result != expectedGetValid[i]) {
            int offBy = result - expectedGetValid[i];
            printf("Test pamuso_get_combo_skip failed: expected %d, got %d, off by %d\n", expectedGetValid[i], result, offBy);
            return EXIT_FAILURE;
        }
    }

    const int expectedNormalizedValid[6] = { 1, 2, 7, 0, 0, 0 };
    for (size_t i = 0; i < 6; i++) {
        int result = pamuso_normalized_combo_skip(expectedGetValid[i]);
        if (result != expectedNormalizedValid[i]) {
            int offBy = result - expectedNormalizedValid[i];
            printf("Test pamuso_normalized_combo_skip failed: expected %d, got %d, off by %d\n", expectedNormalizedValid[i], result, offBy);
            return EXIT_FAILURE;
        }
    }

    for (size_t i = 0; i < 6; i++) {
        int result = pamuso_convert_to_combo_skip(expectedNormalizedValid[i]);
        if (result != expectedGetValid[i]) {
            int offBy = result - expectedGetValid[i];
            printf("Test pamuso_convert_to_combo_skip failed: expected %d, got %d, off by %d\n", expectedGetValid[i], result, offBy);
            return EXIT_FAILURE;
        }
    }

    const int expectedSetValid[6] = { 117, 118, 124, 113, 114, 240 };
    for (size_t i = 0; i < 6; i++) {
        int result = pamuso_set_combo_skip(validTypes[i], hitobjectTestType);
        if (result != expectedSetValid[i]) {
            int offBy = result - expectedSetValid[i];
            printf("Test pamuso_set_combo_skip failed: expected %d, got %d, off by %d\n", expectedSetValid[i], result, offBy);
            return EXIT_FAILURE;
        }
    }

    #define EXPECTED_ERASE_INVALID 0
    for (size_t i = 0; i < 6; i++) {
        int result = pamuso_erase_combo_skip(validTypes[i]);
        int result_skip = pamuso_normalized_combo_skip(pamuso_get_combo_skip(result));
        if (result_skip != EXPECTED_ERASE_INVALID || result == EXPECTED_ERASE_INVALID) {
            int offBy = result - EXPECTED_ERASE_INVALID;
            printf("Test pamuso_erase_combo_skip failed: expected %d, got %d, off by %d\n", EXPECTED_ERASE_INVALID, result, offBy);
            return EXIT_FAILURE;
        }
    }

    const int expectedAddValid[6] = { 37, 54, 12, 17, 18, 144 };
    for (size_t i = 0; i < 6; i++) {
        int result = pamuso_add_combo_skip(validTypes[i], 1);
        if (result != expectedAddValid[i]) {
            int offBy = result - expectedAddValid[i];
            printf("Test pamuso_add_combo_skip failed: expected %d, got %d, off by %d\n", expectedAddValid[i], result, offBy);
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}
