cmake_minimum_required(VERSION 3.16)

# disable googlemock
option(BUILD_GMOCK "Builds the googlemock subproject" OFF)

set(PROJECT_NAME stack_queue_sort)
project(${PROJECT_NAME} CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
    # единая библиотека времени выполнения для проекта и googletest
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
endif()

include(CTest)
enable_testing()  # defines BUILD_TESTING

# Заголовочная библиотека: Stack.h, Queue.h, TwoStackSort.h
add_library(${PROJECT_NAME} INTERFACE)
target_include_directories(${PROJECT_NAME} INTERFACE "${PROJECT_SOURCE_DIR}/include")

# Тесты
if(BUILD_TESTING)
    # googletest, version 1.18.0: берём локальную копию, а если её нет - скачиваем
    set(MP2_GTEST_DIR "${PROJECT_SOURCE_DIR}/gtest/googletest-1.18.0")
    if(EXISTS "${MP2_GTEST_DIR}/CMakeLists.txt")
        add_subdirectory("${MP2_GTEST_DIR}")
    else()
        message(STATUS "googletest not found in ${MP2_GTEST_DIR}, downloading v1.18.0")
        if(POLICY CMP0135)
            cmake_policy(SET CMP0135 NEW)
        endif()
        include(FetchContent)
        FetchContent_Declare(googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.tar.gz)
        FetchContent_MakeAvailable(googletest)
    endif()

    set(MP2_TESTS "test_${PROJECT_NAME}")

    add_executable(${MP2_TESTS} test/Test.cpp)

    # gtest_main содержит готовую функцию main для запуска тестов
    target_link_libraries(${MP2_TESTS} PRIVATE ${PROJECT_NAME} gtest_main)

    include(GoogleTest)
    gtest_discover_tests(${MP2_TESTS})
endif()


# REPORT
message( STATUS "")
message( STATUS "General configuration for ${PROJECT_NAME}")
message( STATUS "======================================")
message( STATUS "")
message( STATUS "   Configuration: ${CMAKE_BUILD_TYPE}")
message( STATUS "")
