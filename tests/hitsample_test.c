#include <stdio.h>
#include <stdlib.h>

#include <pamuso/hitsample.h>

void printSuccess(const char* testName);

int main(void) {

    #define EXPECTED_VALID true
    const char* validFiles[5] = { "sample.mp3", "sample.ogg", "sample.wav", "sample.WAV", "my.sample.v2.ogg" };

    for (size_t i = 0; i < 5; i++) {
        bool result = pamuso_hitsample_file_is_valid(validFiles[i]);
        if (!result) {
            printf("Test pamuso_hitsample_file_is_valid failed: expected: %d but found: %d\n", EXPECTED_VALID, result);
            return EXIT_FAILURE;
        }
        printSuccess(validFiles[i]);
    }

    #define EXPECTED_INVALID false
    const char* invalidFiles[5] = { "sample", "sample.", "sample.wavv", "sample.flac", "sample.mp3.txt" };

    for (size_t i = 0; i < 5; i++) {
        bool result = pamuso_hitsample_file_is_valid(invalidFiles[i]);
        if (result) {
            printf("Test pamuso_hitsample_file_is_valid failed: expected: %d but found: %d\n", EXPECTED_INVALID, result);
            return EXIT_FAILURE;
        }
        printSuccess(invalidFiles[i]);
    }
    printSuccess("pamuso_hitsample_file_is_valid");



    return EXIT_SUCCESS;
}

void printSuccess(const char* testName) {
    printf("Test %s: passed\n", testName);
}
