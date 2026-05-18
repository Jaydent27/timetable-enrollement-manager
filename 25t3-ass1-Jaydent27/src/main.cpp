#include <iostream>

#include "../include/timetable_manager.hpp"
#include "../include/types.hpp"

int main() {
    std::cout << "Hello, World!\n";

const std::string CLASS_ID{"MTRN2500"};
const int CLASS_CAPACITY{100};
const std::string CLASS_INSTRUCTOR{"John Doe"};
const TimeSpan CLASS_TIME{{Day::Monday, 9, 0}, {Day::Monday, 10, 0}};

const Class CLASS_1{CLASS_ID, CLASS_CAPACITY, CLASS_INSTRUCTOR, CLASS_TIME};

    TimetableManager timetableManager{};
    timetableManager.addClass("MTRN2300", 100, "John Doe", {Day::Monday, 10, 0}, {});
    timetableManager.addClass("MTRN2400", 100, "John Doe", {Day::Monday, 10, 0},
                              {Day::Monday, 11, 0});
     // Get class IDs sorted lexicographically
    std::vector<std::string> classIds = timetableManager.getClassIds();

    // Print the sorted class IDs
    std::cout << "Class IDs in lexicographical order:\n";
    for (const auto& id : classIds) {
        std::cout << id << "\n";
    }

    try {
        std::string earliestClassId = timetableManager.getEarliestClass();
        std::cout << "Earliest class: " << earliestClassId << std::endl;
    } catch (const std::logic_error& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    //timetableManager.printClasses(std::cout);

    TimetableManager tm1{};
    TimetableManager tm2{};

    tm1.addClass("MTRN2300", 100, "John Doe", {Day::Monday, 10, 0}, {});
    tm2.addClass("MTRN2400", 100, "John Doe", {Day::Monday, 10, 0}, {Day::Monday, 11, 0});
    if (tm1 != tm2) {
        std::cout << "Timetable managers are not equal." << std::endl;
    } else {
        std::cout << "Timetable managers are equal." << std::endl;
    }

    return 0;
}
