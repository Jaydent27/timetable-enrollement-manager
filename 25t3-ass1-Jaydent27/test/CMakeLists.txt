add_executable(TestSuite test_main.cpp timetable_manager_test.cpp)
target_link_libraries(TestSuite PRIVATE TimetableManager)

target_include_directories(TestSuite PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/catch2)
