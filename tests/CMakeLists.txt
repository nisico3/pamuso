add_executable(hitsound_test hitsound_test.c)
target_link_libraries(hitsound_test PRIVATE pamuso)
add_test(NAME hitsound_test COMMAND $<TARGET_FILE:hitsound_test>)

add_executable(hitsample_test hitsample_test.c)
target_link_libraries(hitsample_test PRIVATE pamuso)
add_test(NAME hitsample_test COMMAND $<TARGET_FILE:hitsample_test>)

add_executable(hitobject_test hitobject_test.c)
target_link_libraries(hitobject_test PRIVATE pamuso)
add_test(NAME hitobject_test COMMAND $<TARGET_FILE:hitobject_test>)

add_executable(timingpoint_test timingpoint_test.c)
target_link_libraries(timingpoint_test PRIVATE pamuso)
add_test(NAME timingpoint_test COMMAND $<TARGET_FILE:timingpoint_test>)
