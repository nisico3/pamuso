#include <stdio.h>
#include <stdlib.h>

#include <pamuso/hitsound.h>

void printSucces(const char* testName);

int main(void) {
    int hitsoundTestObject = PAMUSO_HITSOUND_NORMAL;



    #define EXPECTED_ADD 11
    hitsoundTestObject = pamuso_hitsound_add(hitsoundTestObject, 2, PAMUSO_HITSOUND_WHISTLE, PAMUSO_HITSOUND_CLAP);
    if (hitsoundTestObject != 11) {
        int incorrectBy = hitsoundTestObject - 11;
        printf("pamuso_hitsound_add test failed: expected %d, got %d, off by %d\n", EXPECTED_ADD, hitsoundTestObject, incorrectBy);
        return EXIT_FAILURE;
    }
    printSucces("pamuso_hitsound_add");



    #define EXPECTED_REMOVE 2
    hitsoundTestObject = pamuso_hitsound_remove(hitsoundTestObject, 2, PAMUSO_HITSOUND_NORMAL, PAMUSO_HITSOUND_CLAP);
    if (hitsoundTestObject != 2) {
        int incorrectBy = hitsoundTestObject - 11;
        printf("pamuso_hitsound_remove test failed: expected %d, got %d, off by %d\n", EXPECTED_REMOVE, hitsoundTestObject, incorrectBy);
        return EXIT_FAILURE;
    }
    printSucces("pamuso_hitsound_remove");



    #define EXPECTED_HAS_NORMAL_CLAP false
    bool hasNormalClap = pamuso_hitsound_has(hitsoundTestObject, 2, PAMUSO_HITSOUND_NORMAL, PAMUSO_HITSOUND_CLAP);
    if (hasNormalClap) {
        printf("pamuso_hitsound_has test failed: expected %s, got false %s\n", EXPECTED_HAS_NORMAL_CLAP, hasNormalClap);
        return EXIT_FAILURE;
    }


    #define EXPECTED_HAS_WHISTLE true
    bool hasWhistle = pamuso_hitsound_has(hitsoundTestObject, 1, PAMUSO_HITSOUND_WHISTLE);
    if (!hasWhistle) {
        printf("pamuso_hitsound_has test failed: expected %s, got false %s\n", EXPECTED_HAS_WHISTLE, hasWhistle);
        return EXIT_FAILURE;
    }
    printSucces("pamuso_hitsound_has");



    return EXIT_SUCCESS;
}

void printSucces(const char* testName) {
    printf("%s test: passed\n", testName);
}
