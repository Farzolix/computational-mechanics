cmake_minimum_required(VERSION 3.20)

project(computational_mechanics LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# SOFA
find_path(SOFA_INCLUDE_DIR
    NAMES sofa.h
    HINTS "$ENV{HOME}/include"
    REQUIRED
)

# Eigen
find_package(Eigen3 REQUIRED NO_MODULE)

find_library(SOFA_LIBRARY
    NAMES sofa_c
    HINTS "$ENV{HOME}/lib"
    REQUIRED
)

add_library(SOFA::SOFA STATIC IMPORTED)

set_target_properties(SOFA::SOFA PROPERTIES
    IMPORTED_LOCATION "${SOFA_LIBRARY}"
    INTERFACE_INCLUDE_DIRECTORIES "${SOFA_INCLUDE_DIR}"
)

# Computational mechanics library
add_library(computational_mechanics STATIC
    src/time/Time.cpp
    src/time/scaleToString.cpp

    src/time/conversions/taiToTt.cpp
    src/time/conversions/ttToTai.cpp

    src/time/conversions/taiToUtc.cpp
    src/time/conversions/utcToTai.cpp

    src/time/conversions/ttToTcg.cpp
    src/time/conversions/tcgToTt.cpp

    src/time/conversions/tdbToTcb.cpp
    src/time/conversions/tcbToTdb.cpp

    src/time/conversions/utcToUt1.cpp
    src/time/conversions/ut1ToUtc.cpp

    src/time/conversions/ttToTdb.cpp
    src/time/conversions/tdbToTt.cpp

    src/time/taiMinusUtc.cpp
    src/time/eop/EopProvider.cpp

    src/coordinates/Transformation.cpp

    src/coordinates/gcrsToItrs.cpp
    src/coordinates/itrsToGcrs.cpp

    src/coordinates/geodeticToItrs.cpp
    src/coordinates/itrsToGeodetic.cpp

    src/gravity/CentralGravity.cpp

    src/gravity/J2Gravity.cpp
)

target_include_directories(computational_mechanics
    PUBLIC include
)

target_link_libraries(computational_mechanics
    PUBLIC Eigen3::Eigen
    PRIVATE SOFA::SOFA
)

target_compile_options(computational_mechanics
    PRIVATE -Wall -Wextra -Wpedantic
)

# Tests
enable_testing()

add_executable(time_tests
    tests/time/TimeTests.cpp
)

target_link_libraries(time_tests
    PRIVATE computational_mechanics SOFA::SOFA
)

add_test(NAME TimeTests COMMAND time_tests)

add_executable(time_conversion_tests
    tests/time/TimeConversionTests.cpp
)

target_link_libraries(time_conversion_tests
    PRIVATE computational_mechanics SOFA::SOFA
)

add_test(
    NAME TimeConversionTests
    COMMAND time_conversion_tests
)
add_executable(time_converter_tests
    tests/time/TimeConverterTests.cpp
)

target_link_libraries(time_converter_tests
    PRIVATE computational_mechanics
)

add_test(
    NAME TimeConverterTests
    COMMAND time_converter_tests
)

add_executable(eop_tests
    tests/time/EopTests.cpp
)

target_link_libraries(eop_tests
    PRIVATE computational_mechanics
)

add_test(
    NAME EopTests
    COMMAND eop_tests
)

set_tests_properties(EopTests PROPERTIES
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)

add_executable(transformation_tests
    tests/coordinates/TransformationTests.cpp
)

target_link_libraries(transformation_tests
    PRIVATE computational_mechanics
)

add_test(
    NAME TransformationTests
    COMMAND transformation_tests
)

add_executable(coordinate_conversion_tests
    tests/coordinates/CoordinateConversionTests.cpp
)

target_link_libraries(coordinate_conversion_tests
    PRIVATE computational_mechanics SOFA::SOFA
)

add_test(
    NAME CoordinateConversionTests
    COMMAND coordinate_conversion_tests
)

set_tests_properties(CoordinateConversionTests PROPERTIES
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)

add_executable(geodetic_tests
    tests/coordinates/GeodeticTests.cpp
)

target_link_libraries(geodetic_tests
    PRIVATE computational_mechanics
)

add_test(
    NAME GeodeticTests
    COMMAND geodetic_tests
)

add_executable(gravity_tests
    tests/gravity/GravityTests.cpp
)

target_link_libraries(gravity_tests
    PRIVATE computational_mechanics
)

add_test(
    NAME GravityTests
    COMMAND gravity_tests
)