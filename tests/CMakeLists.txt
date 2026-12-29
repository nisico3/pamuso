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

add_executable(reader_test reader_test.c)
target_link_libraries(reader_test PRIVATE pamuso)
add_test(NAME reader_test COMMAND $<TARGET_FILE:reader_test> WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(writer_test writer_test.c)
target_link_libraries(writer_test PRIVATE pamuso)
add_test(NAME writer_test COMMAND $<TARGET_FILE:writer_test> WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
