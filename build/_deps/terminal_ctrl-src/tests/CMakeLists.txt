# Get all file using glob

file(GLOB_RECURSE TEST_SRC_FILES CONFIGURE_DEPENDS "src/*.cpp")

function(add_terminal_ctrl_binary TARGET_NAME)
    add_executable(${TARGET_NAME} ${ARGN})
    target_compile_features(${TARGET_NAME} PRIVATE cxx_std_17)
    if (MSVC)
        target_compile_options(${TARGET_NAME} PRIVATE /W3)
    else()
        target_compile_options(${TARGET_NAME} PRIVATE -Wall -Wextra -Wpedantic -pedantic-errors)
    endif()
    target_link_libraries(${TARGET_NAME} PRIVATE terminal_ctrl)
endfunction()

function(add_terminal_ctrl_test TEST_NAME TEST_SOURCE)
    add_terminal_ctrl_binary(${TEST_NAME} ${TEST_SOURCE})
    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
endfunction()

foreach(TEST_SRC_FILE ${TEST_SRC_FILES})
    get_filename_component(TEST_FILE_NAME ${TEST_SRC_FILE} NAME_WE)
    add_terminal_ctrl_test(${TEST_FILE_NAME} ${TEST_SRC_FILE})
endforeach()

if (NOT WIN32)
    add_terminal_ctrl_test(test_ansi_key_mapping posix/test_ansi_key_mapping.cpp)
endif()

option(TERMINAL_CTRL_BUILD_MANUAL_TESTS "Build interactive manual tests" OFF)

if (TERMINAL_CTRL_BUILD_MANUAL_TESTS)
    file(GLOB_RECURSE MANUAL_TEST_SRC_FILES CONFIGURE_DEPENDS "manual/*.cpp")
    foreach(MANUAL_TEST_SRC_FILE ${MANUAL_TEST_SRC_FILES})
        get_filename_component(MANUAL_TEST_FILE_NAME ${MANUAL_TEST_SRC_FILE} NAME_WE)
        add_terminal_ctrl_binary(${MANUAL_TEST_FILE_NAME}_manual ${MANUAL_TEST_SRC_FILE})
    endforeach()
endif()
