#include <stdio.h>
#include <stdlib.h>

#include <pamuso/hitsound.h>

void printSuccess(const char* testName);

int main(void) {
    int hitsoundTestObject = PAMUSO_HITSOUND_NORMAL;



    #define EXPECTED_ADD 11
    hitsoundTestObject = pamuso_hitsound_add(hitsoundTestObject, 2, PAMUSO_HITSOUND_WHISTLE, PAMUSO_HITSOUND_CLAP);
    if (hitsoundTestObject != EXPECTED_ADD) {
        int incorrectBy = hitsoundTestObject - EXPECTED_ADD;
        printf("Test pamuso_hitsound_add failed: expected %d, got %d, off by %d\n", EXPECTED_ADD, hitsoundTestObject, incorrectBy);
        return EXIT_FAILURE;
    }
    printSuccess("pamuso_hitsound_add");



    #define EXPECTED_REMOVE 2
    hitsoundTestObject = pamuso_hitsound_remove(hitsoundTestObject, 2, PAMUSO_HITSOUND_NORMAL, PAMUSO_HITSOUND_CLAP);
    if (hitsoundTestObject != EXPECTED_REMOVE) {
        int incorrectBy = hitsoundTestObject - EXPECTED_REMOVE;
        printf("Test pamuso_hitsound_remove failed: expected %d, got %d, off by %d\n", EXPECTED_REMOVE, hitsoundTestObject, incorrectBy);
        return EXIT_FAILURE;
    }
    printSuccess("pamuso_hitsound_remove");



    #define EXPECTED_HAS_NORMAL_CLAP false
    bool hasNormalClap = pamuso_hitsound_has(hitsoundTestObject, 2, PAMUSO_HITSOUND_NORMAL, PAMUSO_HITSOUND_CLAP);
    if (hasNormalClap != EXPECTED_HAS_NORMAL_CLAP) {
        printf("Test pamuso_hitsound_has failed: expected %d, got false %d\n", EXPECTED_HAS_NORMAL_CLAP, hasNormalClap);
        return EXIT_FAILURE;
    }


    #define EXPECTED_HAS_WHISTLE true
    bool hasWhistle = pamuso_hitsound_has(hitsoundTestObject, 1, PAMUSO_HITSOUND_WHISTLE);
    if (hasWhistle != EXPECTED_HAS_WHISTLE) {
        printf("Test pamuso_hitsound_has failed: expected %d, got false %d\n", EXPECTED_HAS_WHISTLE, hasWhistle);
        return EXIT_FAILURE;
    }
    printSuccess("pamuso_hitsound_has");



    return EXIT_SUCCESS;
}

void printSuccess(const char* testName) {
    printf("Test %s: passed\n", testName);
}
