// !!! DO NOT MODIFY THIS FILE !!! //

#pragma once

#include <optional>
#include <string>

enum class Day {
    Monday,
    Tuesday,
    Wednesday,
    Thursday,
    Friday,
    Saturday,
    Sunday
};

struct Time {
    Day day;
    int hour;    // 0 to 23
    int minute;  // 0 to 59
};

// represents a time span across [start, end)
struct TimeSpan {
    Time start;
    Time end;
};

struct Class {
    std::string id;          // unique id
    int capacity;            // max number of students that can enrol
    std::string instructor;  // name of the instructor
    TimeSpan time;           // timespan of the class
};

// STAGE 4
struct ClassSwap {
    std::string studentId;

    // the class the student swapped from (or std::nullopt if the student is
    // enrolling in a new class)
    std::optional<std::string> oldClassId;

    // the class the student is now enrolled in
    std::string newClassId;
};
