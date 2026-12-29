#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <pamuso/reader.h>

#define TEST_FILE "resources folder/TOGENASHI TOGEARI - Fragile Violet (Danyuu) [Dark98's Expert].osu"

int main(void) {
    const int version = pamuso_read_format_version(TEST_FILE);
    if (version != 14) {
        printf("Test pamuso_read_format_version failed: expected 14, got %d\n", version);
        return EXIT_FAILURE;
    }

    const pamuso_beatmap beatmap = pamuso_read_beatmap(TEST_FILE);

    const size_t counts[5] = { beatmap.editor.bookmarks_count, beatmap.events.breaks_count,
        beatmap.timingpoints.count, beatmap.colors.combo_colours.count, beatmap.hitobjects.count };
        const size_t expectedCounts[5] = { 5, 1, 42, 3, 934 };
        for (size_t i = 0; i < 5; i++) {
            if (counts[i] != expectedCounts[i]) {
                printf("Test count %zu failed: expected %zu, got %zu\n", i, expectedCounts[i], counts[i]);
                return EXIT_FAILURE;
            }
        }

        const char* texts[12] = { beatmap.general.audio_filename, beatmap.general.sample_set, beatmap.general.overlay_position,
            beatmap.metadata.title, beatmap.metadata.title_unicode, beatmap.metadata.artist, beatmap.metadata.artist_unicode,
            beatmap.metadata.creator, beatmap.metadata.difficulty_name, beatmap.metadata.source, beatmap.metadata.tags,
            beatmap.events.background.filename };
            const char* expectedTexts[12] = { "audio.mp3", "Soft", "NoChange", "Fragile Violet", "薄采ディスプレイ", "TOGENASHI TOGEARI",
                "TOGENASHI TOGEARI", "Danyuu", "Dark98's Expert", "Girls Band Cry", "", "background.jpg" };
                for (size_t i = 0; i < 12; i++) {
                    if (texts[i] == NULL || strcmp(texts[i], expectedTexts[i]) != 0) {
                        printf("Test text %zu failed: expected %s, got %s\n", i, expectedTexts[i], texts[i] == NULL ? "NULL" : texts[i]);
                        return EXIT_FAILURE;
                    }
                }

                const double numbers[20] = { beatmap.general.preview_time, beatmap.general.countdown, beatmap.general.stack_leniency,
                    beatmap.general.widescreen_storyboard, beatmap.editor.bookmarks[0], beatmap.editor.bookmarks[4],
                    beatmap.editor.distance_spacing, beatmap.editor.beat_divisor, beatmap.editor.grid_size,
                    beatmap.editor.timeline_zoom, beatmap.metadata.beatmap_id, beatmap.metadata.beatmap_set_id,
                    beatmap.difficulty.hp_drain_rate, beatmap.difficulty.circle_size, beatmap.difficulty.overall_difficulty,
                    beatmap.difficulty.approach_rate, beatmap.difficulty.slider_multiplier, beatmap.difficulty.slider_tick_rate,
                    beatmap.events.breaks[0].start_time, beatmap.events.breaks[0].end_time };
                    const double expectedNumbers[20] = { 46945, 0, 0.3f, 1, 79252, 126725, 0.8, 4, 32, 2.300005, 5239133, 2412427,
                        5.4f, 4, 9, 9.3f, 1.4, 1, 171760, 176281 };
                        for (size_t i = 0; i < 20; i++) {
                            if (numbers[i] != expectedNumbers[i]) {
                                printf("Test number %zu failed: expected %f, got %f\n", i, expectedNumbers[i], numbers[i]);
                                return EXIT_FAILURE;
                            }
                        }
                        const size_t pointIndexes[4] = { 0, 3, 11, 41 };
                        const double expectedPoints[4][9] = { { 132, 329.67032967033, 4, 2, 1, 60, 1, 0, 0 },
                        { 19912, -133.333333333333, 4, 2, 1, 60, 0, 0, 0 }, { 47604, -76.9230769230769, 4, 2, 1, 100, 0, 1, 0 },
                        { 182110, -100, 4, 2, 0, 5, 0, 0, 0 } };
                        for (size_t i = 0; i < 4; i++) {
                            const pamuso_timingpoint point = beatmap.timingpoints.timingpoints[pointIndexes[i]];
                            const double result[9] = { point.time, point.beat_length, point.meter, point.sample_set, point.sample_index,
                                point.volume, point.uninherited, point.effects.kiai, point.effects.omit_barline };
                                for (size_t j = 0; j < 9; j++) {
                                    if (result[j] != expectedPoints[i][j]) {
                                        printf("Test timingpoint %zu failed: expected %f, got %f\n", pointIndexes[i], expectedPoints[i][j], result[j]);
                                        return EXIT_FAILURE;
                                    }
                                }
                        }

                        const pamuso_colour expectedColours[3] = { { 155, 247, 251 }, { 99, 247, 49 }, { 241, 203, 254 } };
                        for (size_t i = 0; i < 3; i++) {
                            const pamuso_colour colour = beatmap.colors.combo_colours.colours[i];
                            if (colour.red != expectedColours[i].red || colour.green != expectedColours[i].green
                                || colour.blue != expectedColours[i].blue) {
                                printf("Test colour %zu failed: got %d,%d,%d\n", i, colour.red, colour.green, colour.blue);
                            return EXIT_FAILURE;
                                }
                        }
                        size_t types[4] = {};
                        for (size_t i = 0; i < beatmap.hitobjects.count; i++) {
                            const int type = beatmap.hitobjects.hitobjects[i].type;
                            if (pamuso_is_circle(type)) types[0]++;
                            if (pamuso_is_slider(type)) types[1]++;
                            if (pamuso_is_spinner(type)) types[2]++;
                            if (pamuso_is_hold(type)) types[3]++;
                        }
                        const size_t expectedTypes[4] = { 785, 148, 1, 0 };
                        for (size_t i = 0; i < 4; i++) {
                            if (types[i] != expectedTypes[i]) {
                                printf("Test type %zu failed: expected %zu, got %zu\n", i, expectedTypes[i], types[i]);
                                return EXIT_FAILURE;
                            }
                        }

                        const size_t objectIndexes[4] = { 0, 52, 598, 933 };
                        const int expectedObjects[4][8] = { { 118, 0, 132, 0, 5, 6, 0, 3 }, { 147, 384, 12659, 0, 2, 0, 0, 0 },
                        { 256, 192, 114857, 116011, 12, 0, 0, 0 }, { 429, 237, 181945, 0, 1, 8, 3, 2 } };
                        for (size_t i = 0; i < 4; i++) {
                            const pamuso_hitobject object = beatmap.hitobjects.hitobjects[objectIndexes[i]];
                            const int result[8] = { object.position.x, object.position.y, object.hit_time, object.end_time, object.type,
                                object.hitsounds, object.hitsample.hitset.normal_set, object.hitsample.hitset.addition_set };
                                for (size_t j = 0; j < 8; j++) {
                                    if (result[j] != expectedObjects[i][j]) {
                                        printf("Test hitobject %zu failed: expected %d, got %d\n", objectIndexes[i], expectedObjects[i][j], result[j]);
                                        return EXIT_FAILURE;
                                    }
                                }
                        }
                        const pamuso_slider slider = beatmap.hitobjects.hitobjects[52].slider;
                        if (slider.curve_points_count != 2 || slider.edge_sounds_count != 2 || slider.edge_sets_count != 2) {
                            printf("Test slider counts failed: got %zu, %zu, %zu\n", slider.curve_points_count,
                                   slider.edge_sounds_count, slider.edge_sets_count);
                            return EXIT_FAILURE;
                        }

                        const double sliderNumbers[13] = { slider.curve_type, slider.slides, slider.visual_length,
                            slider.curve_points[0].x, slider.curve_points[0].y, slider.curve_points[1].x, slider.curve_points[1].y,
                            slider.edge_sounds[0], slider.edge_sounds[1], slider.edge_sets[0].normal_set, slider.edge_sets[0].addition_set,
                            slider.edge_sets[1].normal_set, slider.edge_sets[1].addition_set };
                            const double expectedSlider[13] = { PAMUSO_CURVE_PERFECT_CIRCLE, 1, 70, 181, 367, 212, 333, 10, 2, 0, 0, 3, 0 };
                            for (size_t i = 0; i < 13; i++) {
                                if (sliderNumbers[i] != expectedSlider[i]) {
                                    printf("Test slider number %zu failed: expected %f, got %f\n", i, expectedSlider[i], sliderNumbers[i]);
                                    return EXIT_FAILURE;
                                }
                            }

                            printf("Test pamuso_read_beatmap: passed\n");

                            return EXIT_SUCCESS;
}
