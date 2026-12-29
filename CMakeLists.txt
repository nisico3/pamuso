cmake_minimum_required(VERSION 3.31)
project(pamuso VERSION 1.0.1 LANGUAGES C)



add_subdirectory(src)



set(PAMUSO_BUILD_TESTING OFF CACHE BOOL "Enable build testing for pamuso.")

if(PROJECT_IS_TOP_LEVEL OR PAMUSO_BUILD_TESTING)
    include(CTest)
    set(PAMUSO_BUILD_TESTING ON)
endif()

if(BUILD_TESTING AND PAMUSO_BUILD_TESTING)
    add_subdirectory(tests)
endif()
