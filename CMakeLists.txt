cmake_minimum_required(VERSION 3.20)
project(AirDefenseSim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

# nlohmann/json ships an old CMake file. CMake 4 refuses very old minimum versions
# unless we allow them, so this line lets it configure.
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
FetchContent_Declare(
  json
  URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(json)

# Simulation core: compiled code with no graphics
add_library(sim_core src/Threat.cpp)
target_include_directories(sim_core PUBLIC include)
target_link_libraries(sim_core PUBLIC nlohmann_json::nlohmann_json)

# The program
add_executable(sim src/main.cpp)
target_link_libraries(sim PRIVATE sim_core)

# Accuracy study: flies the same shot at several dt and prints a table
add_executable(accuracy_study tools/accuracy_study.cpp)
target_link_libraries(accuracy_study PRIVATE sim_core)

# Tests
enable_testing()
add_executable(unit_tests tests/test_vec3.cpp tests/test_threat.cpp tests/test_config.cpp)
target_link_libraries(unit_tests PRIVATE sim_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(unit_tests)