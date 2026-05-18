add_library(TimetableManager STATIC timetable_manager.cpp)

add_executable(PrimaryMain main.cpp)
target_link_libraries(PrimaryMain PRIVATE TimetableManager)
