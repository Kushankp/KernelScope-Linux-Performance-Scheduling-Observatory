cmake_minimum_required(VERSION 3.24)

project(
  KernelScope
  VERSION 0.1.0
  DESCRIPTION "Linux Performance and Scheduling Observatory"
  LANGUAGES CXX)

option(KERNELSCOPE_BUILD_TESTS "Build KernelScope tests" ON)
option(KERNELSCOPE_ENABLE_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
include(cmake/CompilerWarnings.cmake)

FetchContent_Declare(
  spdlog
  GIT_REPOSITORY https://github.com/gabime/spdlog.git
  GIT_TAG v1.14.1)

FetchContent_Declare(
  CLI11
  GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
  GIT_TAG v2.4.2)

FetchContent_MakeAvailable(spdlog CLI11)

add_library(kernelscope_core
  src/alerts/AlertEngine.cpp
  src/analysis/SystemAnalyzer.cpp
  src/benchmark/BenchmarkRunner.cpp
  src/collector/ProcfsMetricsCollector.cpp
  src/core/MetricSnapshot.cpp
  src/plugin/PluginRegistry.cpp
  src/process/ProcessTable.cpp
  src/profiling/Profiler.cpp
  src/regression/RegressionDetector.cpp
  src/report/ReportWriter.cpp
  src/scheduler/SchedulerAnalyzer.cpp
  src/timeline/InMemoryTimeline.cpp
  src/utils/Clock.cpp
  src/utils/Logger.cpp
  src/utils/ThreadPool.cpp)

add_library(kernelscope::core ALIAS kernelscope_core)

target_include_directories(kernelscope_core
  PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)

target_link_libraries(kernelscope_core PUBLIC spdlog::spdlog)
target_compile_features(kernelscope_core PUBLIC cxx_std_20)
kernelscope_set_project_warnings(kernelscope_core)

add_executable(kernelscope src/cli/main.cpp)
target_link_libraries(kernelscope PRIVATE kernelscope::core CLI11::CLI11)
kernelscope_set_project_warnings(kernelscope)

install(TARGETS kernelscope kernelscope_core)
install(DIRECTORY include/ DESTINATION include)

if(KERNELSCOPE_BUILD_TESTS)
  enable_testing()
  FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0)
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)
  add_subdirectory(tests)
endif()
