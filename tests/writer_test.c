#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <pamuso/reader.h>
#include <pamuso/writer.h>

#define ORIGINAL_FILE "resources folder/TOGENASHI TOGEARI - Fragile Violet (Danyuu) [Dark98's Expert].osu"
#define TEST_FILE "test.osu"

int main(void) {
    const pamuso_beatmap beatmap = pamuso_read_beatmap(ORIGINAL_FILE);
    if (!pamuso_write_beatmap(TEST_FILE, &beatmap)) {
        printf("Test pamuso_write_beatmap failed: could not write %s\n", TEST_FILE);
        return EXIT_FAILURE;
    }

    FILE* original = fopen(ORIGINAL_FILE, "r");
    FILE* test = fopen(TEST_FILE, "r");
    if (original == NULL || test == NULL) {
        printf("Test pamuso_write_beatmap failed: could not open the files\n");
        return EXIT_FAILURE;
    }

    char expected[4096];
    char result[4096];
    while (fgets(expected, sizeof(expected), original) != NULL) {
        expected[strcspn(expected, "\r\n")] = '\0';
        if (*expected == '\0' || strncmp(expected, "//", 2) == 0) continue;

            bool found = false;
        while (!found && fgets(result, sizeof(result), test) != NULL) {
            result[strcspn(result, "\r\n")] = '\0';
            found = strcmp(result, expected) == 0;
        }
        if (!found) {
            printf("Test pamuso_write_beatmap failed: line not found in %s: %s\n", TEST_FILE, expected);
            return EXIT_FAILURE;
        }
    }

    if (fgets(result, sizeof(result), test) != NULL) {
        printf("Test pamuso_write_beatmap failed: too many lines in %s: %s\n", TEST_FILE, result);
        return EXIT_FAILURE;
    }

    fclose(original);
    fclose(test);
    remove(TEST_FILE);
    printf("Test pamuso_write_beatmap: passed\n");

    return EXIT_SUCCESS;
}
