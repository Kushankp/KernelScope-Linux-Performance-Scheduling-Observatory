add_executable(kernelscope_unit_tests
  unit/AnalysisPipelineTest.cpp
  unit/MetricSnapshotTest.cpp
  unit/ProcessTableTest.cpp
  unit/ProcfsMetricsCollectorTest.cpp
  unit/ThreadPoolTest.cpp)

target_link_libraries(kernelscope_unit_tests
  PRIVATE
    kernelscope::core
    GTest::gtest_main)

kernelscope_set_project_warnings(kernelscope_unit_tests)

include(GoogleTest)
gtest_discover_tests(kernelscope_unit_tests)
