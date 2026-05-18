#include "timetable_manager.hpp"
#include "types.hpp"

// https://github.com/catchorg/Catch2/blob/v2.x/docs/assertions.md
#include <catch.hpp>
#include <iostream>
#include <sstream>

// helper functions for data types
static bool operator==(const Time& lhs, const Time& rhs) {
    return lhs.day == rhs.day && lhs.hour == rhs.hour &&
           lhs.minute == rhs.minute;
}

static bool operator==(const TimeSpan& lhs, const TimeSpan& rhs) {
    return lhs.start == rhs.start && lhs.end == rhs.end;
}

static bool operator==(const ClassSwap& lhs, const ClassSwap& rhs) {
    return lhs.studentId == rhs.studentId && lhs.oldClassId == rhs.oldClassId &&
           lhs.newClassId == rhs.newClassId;
}

static std::ostream& operator<<(std::ostream& os, const ClassSwap& cs) {
    os << "ClassSwap(studentId: " << cs.studentId
       << ", oldClassId: " << (cs.oldClassId ? *cs.oldClassId : "null")
       << ", newClassId: " << cs.newClassId << ")";
    return os;
}

// ==============================================================================
// ================================== Test data =================================
// ==============================================================================
const std::string CLASS_ID{"MTRN2500"};
const int CLASS_CAPACITY{100};
const std::string CLASS_INSTRUCTOR{"John Doe"};
const TimeSpan CLASS_TIME{{Day::Monday, 9, 0}, {Day::Monday, 10, 0}};

const Class CLASS_1{CLASS_ID, CLASS_CAPACITY, CLASS_INSTRUCTOR, CLASS_TIME};
const Class CLASS_2{"MTRN3500",
                    100,
                    "John Doe",
                    {Day::Monday, 10, 0, Day::Monday, 11, 0}};
const Class CLASS_3{"MTRN4500",
                    100,
                    "John Doe",
                    {Day::Monday, 11, 0, Day::Monday, 13, 0}};
const Class CLASS_4{"Early Class",
                    100,
                    "John Doe",
                    {Day::Wednesday, 8, 0, Day::Wednesday, 9, 0}};
const Class CLASS_5{"Late Class",
                    100,
                    "Jane Dong",
                    {Day::Wednesday, 18, 0, Day::Wednesday, 19, 30}};
const Class CLASS_6{"Midnight Class",
                    100,
                    "Leo Wu",
                    {Day::Friday, 23, 30, Day::Saturday, 0, 30}};
const Class CLASS_7{"Early Class 2",
                    100,
                    "John Doe",
                    {Day::Wednesday, 8, 0, Day::Wednesday, 10, 0}};
const Class CLASS_8{"Overlapping class",
                    20,
                    "John Doe",
                    {Day::Monday, 8, 0, Day::Monday, 10, 0}};
const Class FULL_CLASS{"Full Class",
                       1,  // only 1 student can enrol
                       "John Doe",
                       {Day::Monday, 9, 0, Day::Monday, 10, 0}};
const Class FULL_CLASS_2{"Full Class 2",
                         1,  // only 1 student can enrol
                         "John Doe",
                         {Day::Monday, 10, 0, Day::Monday, 11, 0}};
const Class CLASS_9{"MARK2052", 
                    100, 
                    "Cookie Dog", 
                    {Day::Monday, 8, 30, Day::Monday, 9, 30}};
const Class CLASS_10{"ENGG2400", 
                    100, 
                    "Jayden Tan", 
                    {Day::Sunday, 11, 30, Day::Monday, 2, 30}};
const Class CLASS_11{"WorkExperience", 
                    100, 
                    "Jayden Tan", 
                    {Day::Monday, 11, 30, Day::Monday, 11, 29}};  
const Class CLASS_12{"MMAN1130", 
                    1, 
                    "Jayden Tan", 
                    {Day::Monday, 9, 30, Day::Monday, 11, 30}};                  

const std::string STUDENT_1{"z1234567"};
const std::string STUDENT_2{"z7654321"};
const std::string STUDENT_3{"z5480273"};

// ==============================================================================
// ============================== Testing examples ==============================
// ==============================================================================
TEST_CASE("Example test", "[Stage0]") {
    REQUIRE(1 == 1);

    SECTION("Basic usage") {
        REQUIRE(1 == 1);
    }

    SECTION("Example 1") {
        REQUIRE_THROWS_AS(throw std::logic_error(""), std::logic_error);
    }
}

// =============================================================================
// ================================== STAGE 1 ==================================
// =============================================================================
TEST_CASE("Constructors", "[Stage1]") {
    SECTION("Default constructor") {
        TimetableManager timetableManager{};
        REQUIRE(timetableManager.getNumClasses() == 0);
    }

    SECTION("Constructor with classes") {
        TimetableManager timetableManager{
            std::vector<Class>{CLASS_1, CLASS_2, CLASS_3}};
        REQUIRE(timetableManager.getNumClasses() == 3);
    }

    SECTION("Constructor with duplicate class ids") {
        REQUIRE_THROWS_AS(
            TimetableManager(std::vector<Class>{CLASS_1, CLASS_1}),
            std::invalid_argument);
    }
}

TEST_CASE("addClass", "[Stage1]") {
    SECTION("Add a class") {
        TimetableManager timetableManager{};
        timetableManager.addClass(CLASS_ID, CLASS_CAPACITY, CLASS_INSTRUCTOR,
                                  CLASS_TIME.start, CLASS_TIME.end);
        REQUIRE(timetableManager.getClassIds() ==
                std::vector<std::string>{CLASS_ID});
        REQUIRE(timetableManager.getNumClasses() == 1);
    }

    SECTION("Add a class struct class") {
        TimetableManager timetableManager{};
        timetableManager.addClass(CLASS_1);
        REQUIRE(timetableManager.getClassIds() ==
                std::vector<std::string>{CLASS_1.id});
        REQUIRE(timetableManager.getNumClasses() == 1);
    }

    SECTION("Add duplicate class id throws invalid argument exception") {
        TimetableManager timetableManager{};
        timetableManager.addClass(CLASS_1);
        REQUIRE_THROWS_AS(timetableManager.addClass(CLASS_1),
                          std::invalid_argument);
    }
}

TEST_CASE("removeClass", "[Stage1]") {
    SECTION("Remove a class") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getClassIds() ==
                std::vector<std::string>{CLASS_1.id});
        REQUIRE(timetableManager.getNumClasses() == 1);

        timetableManager.removeClass(CLASS_ID);
        REQUIRE(timetableManager.getClassIds() == std::vector<std::string>{});
        REQUIRE(timetableManager.getNumClasses() == 0);
    }

    SECTION("Remove a non-existent class throws invalid argument exception") {
        TimetableManager timetableManager{};

        REQUIRE_THROWS_AS(timetableManager.removeClass(CLASS_ID),
                          std::invalid_argument);
    }
}

TEST_CASE("getNumClasses", "[Stage1]") {
    SECTION("Empty timetable") {
        TimetableManager timetableManager{};
        REQUIRE(timetableManager.getNumClasses() == 0);
    }

    SECTION("One class") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getNumClasses() == 1);
    }

    SECTION("Many classes") {
        TimetableManager timetableManager{{
            CLASS_1,
            CLASS_2,
            CLASS_3,
        }};
        REQUIRE(timetableManager.getNumClasses() == 3);
    }
}

TEST_CASE("getClassCapacity && setClassCapacity", "[Stage1]") {
    SECTION("Get class capacity") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getClassCapacity(CLASS_ID) == CLASS_CAPACITY);
    }

    SECTION("Set class capacity") {
        TimetableManager timetableManager{{CLASS_1}};

        timetableManager.setClassCapacity(CLASS_ID, 200);
        REQUIRE(timetableManager.getClassCapacity(CLASS_ID) == 200);
    }

    SECTION(
        "Set class capacity of non-existent class throws invalid argument "
        "exception") {
        TimetableManager timetableManager{};

        REQUIRE_THROWS_AS(timetableManager.setClassCapacity(CLASS_ID, 200),
                          std::invalid_argument);
    }

    SECTION("Throw exception if new capacity less than enrolled students") {
        TimetableManager timetableManager{{CLASS_1}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_2);

        REQUIRE_THROWS_AS(timetableManager.setClassCapacity(CLASS_ID, 1),
                          std::logic_error);
    }
}

TEST_CASE("getClassInstructor && setClassInstructor", "[Stage1]") {
    SECTION("Get class instructor") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getClassInstructor(CLASS_ID) ==
                CLASS_INSTRUCTOR);
    }

    SECTION("Set class instructor") {
        TimetableManager timetableManager{{CLASS_1}};

        timetableManager.setClassInstructor(CLASS_ID, "Jane Doe");
        REQUIRE(timetableManager.getClassInstructor(CLASS_ID) == "Jane Doe");
    }

    SECTION(
        "Set class instructor of non-existent class throws invalid argument "
        "exception") {
        TimetableManager timetableManager{};

        REQUIRE_THROWS_AS(
            timetableManager.setClassInstructor(CLASS_ID, "Jane Doe"),
            std::invalid_argument);
    }
}

TEST_CASE("getClassIds", "[Stage1]") {
    SECTION("Empty timetable") {
        TimetableManager timetableManager{};
        REQUIRE(timetableManager.getClassIds() == std::vector<std::string>{});
    }

    SECTION("One class") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getClassIds() ==
                std::vector<std::string>{CLASS_1.id});
    }

    SECTION("Many classes") {
        TimetableManager timetableManager{{
            CLASS_1,
            CLASS_2,
            CLASS_3,
        }};
        REQUIRE(timetableManager.getClassIds() ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id, CLASS_3.id});
    }
}

TEST_CASE("getEarliestClass", "[Stage1]") {
    SECTION("Empty timetable") {
        TimetableManager timetableManager{};
        REQUIRE_THROWS_AS(timetableManager.getEarliestClass(),
                          std::logic_error);
    }

    SECTION("One class") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getEarliestClass() == CLASS_ID);
    }

    SECTION("Many classes") {
        TimetableManager timetableManager{{
            CLASS_1,
            CLASS_2,
            CLASS_3,
        }};
        REQUIRE(timetableManager.getEarliestClass() == CLASS_1.id);
    }

    SECTION("Many classes with different days") {
        TimetableManager timetableManager{{
            CLASS_1,
            CLASS_4,
            CLASS_5,
            CLASS_6,
        }};
        REQUIRE(timetableManager.getEarliestClass() == CLASS_4.id);
    }

    SECTION("Multiple classes same start time") {
        TimetableManager timetableManager{{
            CLASS_4,
            CLASS_7,
        }};
        REQUIRE(timetableManager.getEarliestClass() == CLASS_4.id);
    }

    SECTION("Two classes with same start hour but  different minutes") {
        TimetableManager timetableManager{{
            CLASS_8,
            CLASS_9,
        }};
        REQUIRE(timetableManager.getEarliestClass() == CLASS_8.id);
    }
}

TEST_CASE("getLatestClass", "[Stage1]") {
    SECTION("Empty timetable") {
        TimetableManager timetableManager{};
        REQUIRE_THROWS_AS(timetableManager.getLatestClass(), std::logic_error);
    }

    SECTION("One class") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getLatestClass() == CLASS_ID);
    }

    SECTION("Many classes") {
        TimetableManager timetableManager{{
            CLASS_1,
            CLASS_2,
            CLASS_3,
        }};
        REQUIRE(timetableManager.getLatestClass() == CLASS_3.id);
    }

    SECTION("Many classes with different days") {
        TimetableManager timetableManager{{
            CLASS_1,
            CLASS_4,
            CLASS_5,
            CLASS_6,
        }};
        REQUIRE(timetableManager.getLatestClass() == CLASS_6.id);
    }

    SECTION("Multiple classes same start time") {
        TimetableManager timetableManager{{
            CLASS_7,
            CLASS_8,
        }};
        REQUIRE(timetableManager.getLatestClass() == CLASS_7.id);
    }

    SECTION("Two classes with same start hour but  different minutes") {
        TimetableManager timetableManager{{
            CLASS_8,
            CLASS_9,
        }};
        REQUIRE(timetableManager.getLatestClass() == CLASS_9.id);
    }
}

TEST_CASE("getLongestClass", "[Stage1]") {
    SECTION("Empty timetable") {
        TimetableManager timetableManager{};
        REQUIRE_THROWS_AS(timetableManager.getLongestClass(), std::logic_error);
    }

    SECTION("One class") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getLongestClass() == CLASS_ID);
    }

    SECTION("Many classes") {
        TimetableManager timetableManager{{
            CLASS_1,
            CLASS_2,
            CLASS_3,
        }};
        REQUIRE(timetableManager.getLongestClass() == CLASS_3.id);
    }

    SECTION("Overlapping classes (week and day)") {
        TimetableManager timetableManager {{
            CLASS_6,
            CLASS_11,
            CLASS_1,
            CLASS_4,
        }};
        REQUIRE(timetableManager.getLongestClass() == CLASS_11.id);
    }

    SECTION("Multiple classes same duration") {
        TimetableManager timetableManager{{
            CLASS_7,
            CLASS_4,
        }};
        REQUIRE(timetableManager.getLongestClass() == CLASS_7.id);
    }
}

TEST_CASE("getClassesAtTime", "[Stage1]") {
    SECTION("Empty timetable") {
        TimetableManager timetableManager{};
        REQUIRE(timetableManager.getClassesAtTime({Day::Monday, 9, 0}) ==
                std::vector<std::string>{});
    }

    SECTION("One class") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getClassesAtTime(CLASS_TIME.start) ==
                std::vector<std::string>{CLASS_ID});
    }

    SECTION("Many classes") {
        TimetableManager timetableManager{{
            CLASS_1,
            CLASS_2,
            CLASS_3,
            CLASS_8,
        }};
        REQUIRE(timetableManager.getClassesAtTime(CLASS_1.time.start) ==
                std::vector<std::string>{CLASS_1.id, CLASS_8.id});
    }

    SECTION("Overlapping classes (week and day)") {
        TimetableManager timetableManager{{
            CLASS_1,
            CLASS_6,
            CLASS_11,
        }};
        REQUIRE(timetableManager.getClassesAtTime(CLASS_6.time.start) ==
                std::vector<std::string>{CLASS_6.id, CLASS_11.id});
    }
}

TEST_CASE("printClasses", "[Stage1]") {
    SECTION("Empty timetable") {
        TimetableManager timetableManager{};
        std::ostringstream oss;
        timetableManager.printClasses(oss);
        REQUIRE(oss.str() == "");
    }

    SECTION("One class") {
        TimetableManager timetableManager{{CLASS_1}};
        std::ostringstream oss;
        timetableManager.printClasses(oss);
        REQUIRE(oss.str() ==
                "Class MTRN2500 has capacity 100 and is taught by John Doe\n");
    }

    SECTION("Multiple classes") {
        TimetableManager timetableManager{{
            CLASS_1,
            CLASS_2,
            CLASS_3,
        }};
        std::ostringstream oss;
        timetableManager.printClasses(oss);
        REQUIRE(oss.str() ==
                "Class MTRN2500 has capacity 100 and is taught by John Doe\n"
                "Class MTRN3500 has capacity 100 and is taught by John Doe\n"
                "Class MTRN4500 has capacity 100 and is taught by John Doe\n");
    }
}

// =============================================================================
// ================================== STAGE 2 ==================================
// =============================================================================
TEST_CASE("enrolStudent", "[Stage2]") {
    SECTION("Enrol student in class") {
        TimetableManager timetableManager{{CLASS_1}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        REQUIRE(timetableManager.getEnrolledStudents(CLASS_ID) ==
                std::vector<std::string>{STUDENT_1});
    }

    SECTION("Enrol student in multiple class") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};

        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_2.id, STUDENT_1);

        REQUIRE(timetableManager.getEnrolledStudents(CLASS_1.id) ==
                std::vector<std::string>{STUDENT_1});
        REQUIRE(timetableManager.getEnrolledStudents(CLASS_2.id) ==
                std::vector<std::string>{STUDENT_1});
        REQUIRE(timetableManager.getAllStudents() ==
                std::vector<std::string>{STUDENT_1});
    }

    SECTION("Enrol student in invalid class") {
        TimetableManager timetableManager{};
        REQUIRE_THROWS_AS(timetableManager.enrolStudent(CLASS_ID, STUDENT_1),
                          std::invalid_argument);
    }

    SECTION("Class already reached capacity") {
        TimetableManager timetableManager{{CLASS_12}};
        timetableManager.enrolStudent(CLASS_12.id, STUDENT_1);
        REQUIRE_THROWS_AS(timetableManager.enrolStudent(CLASS_12.id, STUDENT_2), 
                          std::logic_error);
    }
}

TEST_CASE("unenrolStudent", "[Stage2]") {
    SECTION("Enrol and unenrol student from class") {
        TimetableManager timetableManager{{CLASS_1}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        REQUIRE(timetableManager.getEnrolledStudents(CLASS_1.id) ==
                std::vector<std::string>{STUDENT_1});

        timetableManager.unenrolStudent(CLASS_1.id, STUDENT_1);
        REQUIRE(timetableManager.getEnrolledStudents(CLASS_1.id) ==
                std::vector<std::string>{});
    }

    SECTION("Unenrol student from invalid class") {
        TimetableManager timetableManager{};
        REQUIRE_THROWS_AS(timetableManager.unenrolStudent(CLASS_ID, STUDENT_1),
                          std::invalid_argument);
    }

    SECTION("Unenrol student that is not enrolled in the class") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};

        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);

        REQUIRE_THROWS_AS(
            timetableManager.unenrolStudent(CLASS_2.id, STUDENT_1),
            std::invalid_argument);
    }
}

TEST_CASE("getNumStudents", "[Stage2]") {
    SECTION("No students enrolled") {
        TimetableManager timetableManager{};
        REQUIRE(timetableManager.getNumStudents() == 0);
    }

    SECTION("One student enrolled in one class") {
        TimetableManager timetableManager{{CLASS_1}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        REQUIRE(timetableManager.getNumStudents() == 1);
    }

    SECTION("One student enrolled in multiple classes") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_2.id, STUDENT_1);
        REQUIRE(timetableManager.getNumStudents() == 1);
    }

    SECTION("Multiple students enrolled in multiple classes") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_2.id, STUDENT_2);
        timetableManager.enrolStudent(CLASS_2.id, STUDENT_3);
        REQUIRE(timetableManager.getNumStudents() == 3);
    }
}

TEST_CASE("getNumEnrollments", "[Stage2]") {
    SECTION("No enrollments") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getNumEnrollments(CLASS_1.id) == 0);
    }

    SECTION("One enrollment") {
        TimetableManager timetableManager{{CLASS_1}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        REQUIRE(timetableManager.getNumEnrollments(CLASS_1.id) == 1);
    }

    SECTION("Multiple enrollments in same class") {
        TimetableManager timetableManager{{CLASS_1}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_2);
        REQUIRE(timetableManager.getNumEnrollments(CLASS_1.id) == 2);
    }

    SECTION("No enrollments in non-existent class") {
        TimetableManager timetableManager{};
        REQUIRE_THROWS_AS(timetableManager.getNumEnrollments(CLASS_1.id),
                          std::invalid_argument);
    }
}

TEST_CASE("getEnrolledStudents", "[Stage2]") {
    SECTION("No students enrolled") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getEnrolledStudents(CLASS_1.id) ==
                std::vector<std::string>{});
    }

    SECTION("One student enrolled") {
        TimetableManager timetableManager{{CLASS_1}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        REQUIRE(timetableManager.getEnrolledStudents(CLASS_1.id) ==
                std::vector<std::string>{STUDENT_1});
    }

    SECTION("Multiple students enrolled") {
        TimetableManager timetableManager{{CLASS_1}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_2);
        REQUIRE(timetableManager.getEnrolledStudents(CLASS_1.id) ==
                std::vector<std::string>{STUDENT_1, STUDENT_2});
    }

    SECTION("Get enrolled students from non-existent class") {
        TimetableManager timetableManager{};
        REQUIRE_THROWS_AS(timetableManager.getEnrolledStudents(CLASS_ID),
                          std::invalid_argument);
    }
}

TEST_CASE("getEnrolledClasses", "[Stage2]") {
    SECTION("No classes enrolled") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getEnrolledClasses(STUDENT_1) ==
                std::vector<std::string>{});
    }

    SECTION("One class enrolled") {
        TimetableManager timetableManager{{CLASS_1}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        REQUIRE(timetableManager.getEnrolledClasses(STUDENT_1) ==
                std::vector<std::string>{CLASS_1.id});
    }

    SECTION("Multiple classes enrolled") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_2.id, STUDENT_1);
        REQUIRE(timetableManager.getEnrolledClasses(STUDENT_1) ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id});
    }

    SECTION("Get enrolled classes for non-enrolled student") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getEnrolledClasses(STUDENT_2) ==
                std::vector<std::string>{});
    }
}

TEST_CASE("getAllStudents", "[Stage2]") {
    SECTION("No students enrolled") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getAllStudents() ==
                std::vector<std::string>{});
    }

    SECTION("No classes exist") {
        TimetableManager timetableManager{{}};
        REQUIRE(timetableManager.getAllStudents() ==
                std::vector<std::string>{});
    }

    SECTION("One student enrolled") {
        TimetableManager timetableManager{{CLASS_1}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        REQUIRE(timetableManager.getAllStudents() ==
                std::vector<std::string>{STUDENT_1});
    }

    SECTION("Multiple students enrolled") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_2.id, STUDENT_2);
        REQUIRE(timetableManager.getAllStudents() ==
                std::vector<std::string>{STUDENT_1, STUDENT_2});
    }

    SECTION("Same students enrolled in different classes") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_2.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_2);
        timetableManager.enrolStudent(CLASS_2.id, STUDENT_2);
        REQUIRE(timetableManager.getAllStudents() ==
                std::vector<std::string>{STUDENT_1, STUDENT_2});
    }




}

TEST_CASE("getAllStudents with instructor filter", "[Stage2]") {
    SECTION("No classes exist") {
        TimetableManager timetableManager{{}};
        REQUIRE(timetableManager.getAllStudents(CLASS_INSTRUCTOR) ==
                std::vector<std::string>{});
    }
    
    SECTION("No students enrolled") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getAllStudents(CLASS_INSTRUCTOR) ==
                std::vector<std::string>{});
    }

    SECTION("One student enrolled in instructor's class") {
        TimetableManager timetableManager{{CLASS_1}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        REQUIRE(timetableManager.getAllStudents(CLASS_INSTRUCTOR) ==
                std::vector<std::string>{STUDENT_1});
    }

    SECTION("Multiple students enrolled in instructor's classes") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_2.id, STUDENT_2);
        REQUIRE(timetableManager.getAllStudents(CLASS_INSTRUCTOR) ==
                std::vector<std::string>{STUDENT_1, STUDENT_2});
    }

    SECTION("Students enrolled in classes of different instructors") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_2.id, STUDENT_2);
        REQUIRE(timetableManager.getAllStudents("Other Instructor") ==
                std::vector<std::string>{});
    }

    SECTION("Some students enrolled in classes of the same instructor") {
        TimetableManager timetableManager{{CLASS_5, CLASS_6}};
        timetableManager.enrolStudent(CLASS_5.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_6.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_5.id, STUDENT_2);
        timetableManager.enrolStudent(CLASS_5.id, STUDENT_3);
        REQUIRE(timetableManager.getAllStudents(CLASS_5.instructor) ==
                std::vector<std::string>{STUDENT_1, STUDENT_3, STUDENT_2});
    }
}

TEST_CASE("operator+= for TimetableManager", "[Stage2]") {
    SECTION("Add class using operator+=") {
        TimetableManager timetableManager{};
        timetableManager += CLASS_1;
        REQUIRE(timetableManager.getNumClasses() == 1);
        REQUIRE(timetableManager.getClassIds() ==
                std::vector<std::string>{CLASS_1.id});
    }

    SECTION("Add multiple classes using operator+=") {
        TimetableManager timetableManager{};
        timetableManager += CLASS_1;
        timetableManager += CLASS_2;
        REQUIRE(timetableManager.getNumClasses() == 2);
        REQUIRE(timetableManager.getClassIds() ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id});
    }

    SECTION("Add duplicate class using operator+=") {
        TimetableManager timetableManager{};
        timetableManager += CLASS_1;
        REQUIRE_THROWS_AS(timetableManager += CLASS_1, std::invalid_argument);
    }
}

TEST_CASE("operator-= for TimetableManager", "[Stage2]") {
    SECTION("Remove class using operator-=") {
        TimetableManager timetableManager{{CLASS_1}};
        REQUIRE(timetableManager.getNumClasses() == 1);
        REQUIRE(timetableManager.getClassIds() ==
                std::vector<std::string>{CLASS_1.id});

        timetableManager -= CLASS_ID;
        REQUIRE(timetableManager.getNumClasses() == 0);
        REQUIRE(timetableManager.getClassIds() == std::vector<std::string>{});
    }

    SECTION("Remove non-existent class using operator-=") {
        TimetableManager timetableManager{};
        REQUIRE_THROWS_AS(timetableManager -= CLASS_ID, std::invalid_argument);
    }
}

TEST_CASE("operator+= for TimetableManager with another TimetableManager",
          "[Stage2]") {
    SECTION("Add classes from another TimetableManager") {
        TimetableManager timetableManager1{{CLASS_1, CLASS_2}};
        TimetableManager timetableManager2{{CLASS_3}};

        timetableManager1 += timetableManager2;

        REQUIRE(timetableManager1.getNumClasses() == 3);
        REQUIRE(timetableManager1.getClassIds() ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id, CLASS_3.id});
        REQUIRE(timetableManager1.getNumEnrollments(CLASS_1.id) == 0);
        REQUIRE(timetableManager1.getNumEnrollments(CLASS_2.id) == 0);
        REQUIRE(timetableManager1.getNumEnrollments(CLASS_3.id) == 0);
    }

    SECTION("Add classes with duplicate ids from another TimetableManager") {
        TimetableManager timetableManager1{{CLASS_1}};
        TimetableManager timetableManager2{{CLASS_1}};

        timetableManager1 += timetableManager2;
        REQUIRE(timetableManager1.getNumClasses() == 1);
        REQUIRE(timetableManager1.getClassIds() ==
                std::vector<std::string>{CLASS_1.id});
        REQUIRE(timetableManager1.getNumEnrollments(CLASS_1.id) == 0);
    }

    SECTION("Add classes and enrollments from another TimetableManager, but not enrollments from duplicate class") {
        TimetableManager timetableManager1{{CLASS_1, CLASS_2}};
        TimetableManager timetableManager2{{CLASS_2, CLASS_3}};
        timetableManager2.enrolStudent(CLASS_2.id, STUDENT_2);
        timetableManager2.enrolStudent(CLASS_3.id, STUDENT_1);

        timetableManager1 += timetableManager2;

        REQUIRE(timetableManager1.getNumClasses() == 3);
        REQUIRE(timetableManager1.getClassIds() ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id, CLASS_3.id});
        REQUIRE(timetableManager1.getNumEnrollments(CLASS_2.id) == 0);
    }
}

TEST_CASE("operator+ for TimetableManager", "[Stage2]") {
    SECTION("Combine two TimetableManagers") {
        TimetableManager timetableManager1{{CLASS_1, CLASS_2}};
        TimetableManager timetableManager2{{CLASS_3}};

        TimetableManager combined = timetableManager1 + timetableManager2;

        REQUIRE(combined.getNumClasses() == 3);
        REQUIRE(combined.getClassIds() ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id, CLASS_3.id});
        REQUIRE(combined.getNumEnrollments(CLASS_1.id) == 0);
        REQUIRE(combined.getNumEnrollments(CLASS_2.id) == 0);
        REQUIRE(combined.getNumEnrollments(CLASS_3.id) == 0);
    }

    SECTION("Combine with duplicate class ids") {
        TimetableManager timetableManager1{{CLASS_1}};
        TimetableManager timetableManager2{{CLASS_1}};

        TimetableManager combined = timetableManager1 + timetableManager2;
        REQUIRE(combined.getNumClasses() == 1);
        REQUIRE(combined.getClassIds() == std::vector<std::string>{CLASS_1.id});
        REQUIRE(combined.getNumEnrollments(CLASS_1.id) == 0);
    }

    SECTION("Combine classes and enrollments from another TimetableManager") {
        TimetableManager timetableManager1{{CLASS_1, CLASS_2}};
        TimetableManager timetableManager2{{CLASS_2, CLASS_3}};
        timetableManager2.enrolStudent(CLASS_2.id, STUDENT_2);
        timetableManager2.enrolStudent(CLASS_3.id, STUDENT_1);

        TimetableManager combined = timetableManager1 + timetableManager2;

        REQUIRE(combined.getNumClasses() == 3);
        REQUIRE(combined.getClassIds() ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id, CLASS_3.id});
        REQUIRE(combined.getNumEnrollments(CLASS_1.id) == 0);
        REQUIRE(combined.getNumEnrollments(CLASS_2.id) == 0);
        REQUIRE(combined.getNumEnrollments(CLASS_3.id) == 1);
    }
}

TEST_CASE("Copy constructor for TimetableManager", "[Stage2]") {
    SECTION("Copy a TimetableManager") {
        TimetableManager original{{CLASS_1, CLASS_2}};
        TimetableManager copy(original);

        REQUIRE(copy.getNumClasses() == 2);
        REQUIRE(copy.getClassIds() ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id});
    }

    SECTION("Copy with duplicate class ids") {
        TimetableManager original{{CLASS_1}};
        TimetableManager copy(original);
        REQUIRE(copy.getNumClasses() == 1);
        REQUIRE(copy.getClassIds() == std::vector<std::string>{CLASS_1.id});
    }

    SECTION("Copy a TimetableManager without copying its enrollments") {
        TimetableManager original{{CLASS_1}};
        original.enrolStudent(CLASS_1.id, STUDENT_3);
        original.enrolStudent(CLASS_1.id, STUDENT_2);
        TimetableManager copy(original);

        REQUIRE(copy.getNumClasses() == 1);
        REQUIRE(copy.getClassIds() == std::vector<std::string>{CLASS_1.id});
        REQUIRE(copy.getNumEnrollments(CLASS_1.id) == 0);
        REQUIRE(copy.getNumStudents() == 0);
    }
}

TEST_CASE("Move constructor for TimetableManager", "[Stage2]") {
    SECTION("Move a TimetableManager") {
        TimetableManager original{{CLASS_1, CLASS_2}};
        original.enrolStudent(CLASS_1.id, STUDENT_3);
        original.enrolStudent(CLASS_1.id, STUDENT_2);
        TimetableManager moved(std::move(original));

        REQUIRE(moved.getNumClasses() == 2);
        REQUIRE(moved.getClassIds() ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id});
        REQUIRE(moved.getNumEnrollments(CLASS_1.id) == 2);
        REQUIRE(original.getNumClasses() == 0);  // Original should be empty
        REQUIRE(original.getNumStudents() == 0); // Original should be empty
    }

    SECTION("Move with duplicate class ids") {
        TimetableManager original{{CLASS_1}};
        TimetableManager moved(std::move(original));

        REQUIRE(moved.getNumClasses() == 1);
        REQUIRE(moved.getClassIds() == std::vector<std::string>{CLASS_1.id});
        REQUIRE(original.getNumClasses() == 0);  // Original should be empty
    }
}

TEST_CASE("Copy assignment operator for TimetableManager", "[Stage2]") {
    SECTION("Assign one TimetableManager to another") {
        TimetableManager original{{CLASS_1, CLASS_2}};
        original.enrolStudent(CLASS_1.id, STUDENT_3);
        original.enrolStudent(CLASS_2.id, STUDENT_2);
        TimetableManager assigned;
        assigned = original;

        REQUIRE(assigned.getNumClasses() == 2);
        REQUIRE(assigned.getClassIds() ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id});
        REQUIRE(assigned.getNumEnrollments(CLASS_1.id) == 0);
        REQUIRE(assigned.getNumEnrollments(CLASS_2.id) == 0);
        REQUIRE(assigned.getNumStudents() == 0);
    }

    SECTION("Assign with duplicate class ids") {
        TimetableManager original{{CLASS_1}};
        original.enrolStudent(CLASS_1.id, STUDENT_3);
        TimetableManager assigned;
        assigned = original;

        REQUIRE(assigned.getNumClasses() == 1);
        REQUIRE(assigned.getClassIds() == std::vector<std::string>{CLASS_1.id});
        REQUIRE(assigned.getNumEnrollments(CLASS_1.id) == 0);
        REQUIRE(assigned.getNumStudents() == 0);
    }

    SECTION("Assignment after clearing existing classes") {
        TimetableManager original{{CLASS_1, CLASS_2}};
        original.enrolStudent(CLASS_1.id, STUDENT_3);
        original.enrolStudent(CLASS_2.id, STUDENT_2);
        TimetableManager assigned{{CLASS_3}};
        assigned.enrolStudent(CLASS_3.id, STUDENT_1);
        assigned = original;

        REQUIRE(assigned.getNumClasses() == 2);
        REQUIRE(assigned.getClassIds() ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id});
        REQUIRE(assigned.getNumEnrollments(CLASS_1.id) == 0);
        REQUIRE(assigned.getNumEnrollments(CLASS_2.id) == 0);
        REQUIRE(assigned.getNumStudents() == 0);
    }
}

TEST_CASE("Move assignment operator for TimetableManager", "[Stage2]") {
    SECTION("Move assign one TimetableManager to another") {
        TimetableManager original{{CLASS_1, CLASS_2}};
        TimetableManager assigned;
        assigned = std::move(original);

        REQUIRE(assigned.getNumClasses() == 2);
        REQUIRE(assigned.getClassIds() ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id});
        REQUIRE(original.getNumClasses() == 0);  // Original should be empty
    }

    SECTION("Move assign with duplicate class ids") {
        TimetableManager original{{CLASS_1}};
        TimetableManager assigned;
        assigned = std::move(original);

        REQUIRE(assigned.getNumClasses() == 1);
        REQUIRE(assigned.getClassIds() == std::vector<std::string>{CLASS_1.id});
        REQUIRE(original.getNumClasses() == 0);  // Original should be empty
    }

    SECTION("Move Assign after clearing existing classes") {
        TimetableManager original{{CLASS_1, CLASS_2}};
        original.enrolStudent(CLASS_1.id, STUDENT_3);
        original.enrolStudent(CLASS_2.id, STUDENT_2);
        TimetableManager assigned{{CLASS_3}};
        assigned.enrolStudent(CLASS_3.id, STUDENT_1);
        assigned = std::move(original);

        REQUIRE(assigned.getNumClasses() == 2);
        REQUIRE(assigned.getClassIds() ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id});
        REQUIRE(assigned.getNumEnrollments(CLASS_1.id) == 1);
        REQUIRE(assigned.getNumEnrollments(CLASS_2.id) == 1);
        REQUIRE(assigned.getNumStudents() == 2);
        REQUIRE(original.getNumClasses() == 0);  // Original should be empty
        REQUIRE(original.getNumStudents() == 0); // Original should have no enrollments
    }
}

// =============================================================================
// ================================== STAGE 3 ==================================
// =============================================================================
TEST_CASE("Equality operators for TimetableManager", "[Stage3]") {
    SECTION("Equal TimetableManagers") {
        TimetableManager tm1{{CLASS_1, CLASS_2}};
        TimetableManager tm2{{CLASS_1, CLASS_2}};
        REQUIRE(tm1 == tm2);
    }

    SECTION("Different TimetableManagers") {
        TimetableManager tm1{{CLASS_1}};
        TimetableManager tm2{{CLASS_2}};
        REQUIRE(tm1 != tm2);
    }

    SECTION("Same classes but different order") {
        TimetableManager tm1{{CLASS_1, CLASS_2}};
        TimetableManager tm2{{CLASS_2, CLASS_1}};
        REQUIRE(tm1 == tm2);
    }

    SECTION("Same classes, same enrollments") {
        TimetableManager tm1{{CLASS_1, CLASS_2}};
        TimetableManager tm2{{CLASS_2, CLASS_1}};
        tm1.enrolStudent(CLASS_1.id, STUDENT_1);
        tm2.enrolStudent(CLASS_1.id, STUDENT_1);
        tm1.enrolStudent(CLASS_2.id, STUDENT_2);
        tm2.enrolStudent(CLASS_2.id, STUDENT_2);
        REQUIRE(tm1 == tm2);
    }
    
    SECTION("Same classes but different enrollments") {
        TimetableManager tm1{{CLASS_1, CLASS_2}};
        tm1.enrolStudent(CLASS_1.id, STUDENT_1);
        TimetableManager tm2{{CLASS_2, CLASS_1}};
        tm2.enrolStudent(CLASS_2.id, STUDENT_2);
        REQUIRE(tm1 != tm2);
    }
}

TEST_CASE("Comparison operators for TimetableManager", "[Stage3]") {
    SECTION("Less than operator") {
        TimetableManager tm1{{CLASS_1}};
        TimetableManager tm2{{CLASS_1, CLASS_2}};
        REQUIRE(tm1 < tm2);
    }

    SECTION("Greater than operator") {
        TimetableManager tm1{{CLASS_1, CLASS_2}};
        TimetableManager tm2{{CLASS_1}};
        REQUIRE(tm1 > tm2);
    }

    SECTION("Equal comparison with same number of classes") {
        TimetableManager tm1{{CLASS_1, CLASS_2}};
        TimetableManager tm2{{CLASS_1, CLASS_2}};
        REQUIRE_FALSE(tm1 < tm2);
        REQUIRE_FALSE(tm1 > tm2);
    }
}

TEST_CASE("getScheduleConflicts", "[Stage3]") {
    SECTION("No conflicts for student with no enrollments") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};
        REQUIRE(timetableManager.getScheduleConflicts(STUDENT_1) ==
                std::vector<std::pair<std::string, std::string>>{});
    }

    SECTION("No conflicts for student with non-overlapping classes") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_2.id, STUDENT_1);
        REQUIRE(timetableManager.getScheduleConflicts(STUDENT_1) ==
                std::vector<std::pair<std::string, std::string>>{});
    }

    SECTION("Conflicts for student with overlapping classes") {
        TimetableManager timetableManager{{CLASS_1, CLASS_8}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_8.id, STUDENT_1);
        REQUIRE(timetableManager.getScheduleConflicts(STUDENT_1) ==
                std::vector<std::pair<std::string, std::string>>{
                    {CLASS_1.id, CLASS_8.id}});
    }
}

TEST_CASE("getAvailableClasses", "[Stage3]") {
    SECTION("No available classes for student with no enrollments") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};
        REQUIRE(timetableManager.getAvailableClasses(STUDENT_1) ==
                std::vector<std::string>{CLASS_1.id, CLASS_2.id});
    }

    SECTION("Available classes for student with non-overlapping classes") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        REQUIRE(timetableManager.getAvailableClasses(STUDENT_1) ==
                std::vector<std::string>{CLASS_2.id});
    }

    SECTION("No available classes for student with overlapping classes") {
        TimetableManager timetableManager{{CLASS_1, CLASS_8}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_8.id, STUDENT_1);
        REQUIRE(timetableManager.getAvailableClasses(STUDENT_1) ==
                std::vector<std::string>{});
    }
}

TEST_CASE("getFreeTimes", "[Stage3]") {
    SECTION("No free times for student with no enrollments") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};
        REQUIRE(timetableManager.getFreeTimes({STUDENT_1}, CLASS_1.time.start,
                                              CLASS_1.time.end) ==
                std::vector<TimeSpan>{{CLASS_1.time.start, CLASS_1.time.end}});
    }

    SECTION("Free times for student with single enrollment") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        REQUIRE(timetableManager.getFreeTimes({STUDENT_1}, CLASS_1.time.start,
                                              CLASS_2.time.end) ==
                std::vector<TimeSpan>{{CLASS_1.time.end, CLASS_2.time.end}});
    }

    SECTION("Multiple free times for student with multiple enrollments") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2, CLASS_3}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_3.id, STUDENT_1);
        REQUIRE(
            timetableManager.getFreeTimes({STUDENT_1}, {Day::Monday, 0, 0},
                                          {Day::Monday, 23, 59}) ==
            std::vector<TimeSpan>{{{Day::Monday, 0, 0}, CLASS_1.time.start},
                                  {CLASS_1.time.end, CLASS_3.time.start},
                                  {CLASS_3.time.end, {Day::Monday, 23, 59}}});
    }

    SECTION(
        "Multiple free times for multiple students with multiple enrollments") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2, CLASS_3}};
        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_3.id, STUDENT_1);
        timetableManager.enrolStudent(CLASS_3.id, STUDENT_2);
        REQUIRE(
            timetableManager.getFreeTimes({STUDENT_1}, {Day::Monday, 0, 0},
                                          {Day::Monday, 23, 59}) ==
            std::vector<TimeSpan>{{{Day::Monday, 0, 0}, CLASS_1.time.start},
                                  {CLASS_1.time.end, CLASS_3.time.start},
                                  {CLASS_3.time.end, {Day::Monday, 23, 59}}});
    }
}

TEST_CASE("enrolOrWaitlistStudent", "[Stage4]") {
    SECTION("Enrol student in class with available capacity") {
        TimetableManager timetableManager{{CLASS_1}};
        timetableManager.enrolOrWaitlistStudent(CLASS_1.id, STUDENT_1);
        REQUIRE(timetableManager.getEnrolledStudents(CLASS_1.id) ==
                std::vector<std::string>{STUDENT_1});
    }

    SECTION("Waitlist student when class is full") {
        TimetableManager timetableManager{{FULL_CLASS}};

        // enrol a student
        timetableManager.enrolStudent(FULL_CLASS.id, STUDENT_1);

        // try to enrol a second student, they become watilisted
        timetableManager.enrolOrWaitlistStudent(FULL_CLASS.id, STUDENT_2);
        REQUIRE(timetableManager.getEnrolledStudents(FULL_CLASS.id) ==
                std::vector<std::string>{STUDENT_1});

        // unenrol the first student, second student should be moved off the waitlist
        timetableManager.unenrolStudent(FULL_CLASS.id, STUDENT_1);
        REQUIRE(timetableManager.getEnrolledStudents(FULL_CLASS.id) ==
                std::vector<std::string>{STUDENT_2});
    }

    SECTION("Waitlist student for non-existent class throws exception") {
        TimetableManager timetableManager{};
        REQUIRE_THROWS_AS(
            timetableManager.enrolOrWaitlistStudent(CLASS_ID, STUDENT_1),
            std::invalid_argument);
    }
}

TEST_CASE("transferOrWaitlistStudent", "[Stage4]") {
    SECTION("Transfer student to class with available capacity") {
        TimetableManager timetableManager{{CLASS_1, CLASS_2}};

        timetableManager.enrolStudent(CLASS_1.id, STUDENT_1);

        timetableManager.transferOrWaitlistStudent(STUDENT_1, CLASS_1.id,
                                                   CLASS_2.id);

        REQUIRE(timetableManager.getEnrolledStudents(CLASS_1.id) ==
                std::vector<std::string>{});
        REQUIRE(timetableManager.getEnrolledStudents(CLASS_2.id) ==
                std::vector<std::string>{STUDENT_1});
    }

    SECTION("Waitlist student when transferring to full class") {
        TimetableManager timetableManager{{FULL_CLASS, FULL_CLASS_2}};

        REQUIRE(timetableManager.getClassIds() ==
                std::vector<std::string>{FULL_CLASS.id, FULL_CLASS_2.id});

        // enrol students
        timetableManager.enrolOrWaitlistStudent(FULL_CLASS.id, STUDENT_1);
        timetableManager.enrolOrWaitlistStudent(FULL_CLASS_2.id, STUDENT_2);

        // try to transfer a second student from FULL_CLASS_2 to FULL_CLASS
        // -- they get waitlisted
        timetableManager.transferOrWaitlistStudent(STUDENT_2, FULL_CLASS_2.id,
                                                   FULL_CLASS.id);
        REQUIRE(timetableManager.getEnrolledStudents(FULL_CLASS.id) ==
                std::vector<std::string>{STUDENT_1});

        // unenrol the first student, second student should be moved off the waitlist
        timetableManager.unenrolStudent(FULL_CLASS.id, STUDENT_1);
        REQUIRE(timetableManager.getEnrolledStudents(FULL_CLASS.id) ==
                std::vector<std::string>{STUDENT_2});
    }
}

TEST_CASE("setClassSwapHandler", "[Stage4]") {
    SECTION("Class swap handler called when student goes off the waitlist") {
        std::vector<ClassSwap> allSwaps{};
        TimetableManager timetableManager{{FULL_CLASS}};

        // Set a swap handler that will add swaps to the allSwaps vector
        timetableManager.setClassSwapHandler(
            [&](const std::vector<ClassSwap>& swaps) {
                allSwaps.insert(allSwaps.end(), swaps.begin(), swaps.end());
            });

        // enrol/waitlist student in class - student 1 is enrolled, student 2 is waitlisted
        timetableManager.enrolOrWaitlistStudent(FULL_CLASS.id, STUDENT_1);
        timetableManager.enrolOrWaitlistStudent(FULL_CLASS.id, STUDENT_2);

        // student 1 drops the class -- the swap handler should be called, adding the swap to allSwaps
        timetableManager.unenrolStudent(FULL_CLASS.id, STUDENT_1);
        REQUIRE(allSwaps == std::vector<ClassSwap>{
                                {STUDENT_2, std::nullopt, FULL_CLASS.id}});
        // student 2 should be moved off the waitlist and be enrolled
        REQUIRE(timetableManager.getEnrolledStudents(FULL_CLASS.id) ==
                std::vector<std::string>{STUDENT_2});
    }

    SECTION("Class swap handler called when student moves classes") {
        std::vector<ClassSwap> allSwaps{};
        TimetableManager timetableManager{{FULL_CLASS, FULL_CLASS_2}};

        // Set a swap handler that will add swaps to the allSwaps vector
        timetableManager.setClassSwapHandler(
            [&](const std::vector<ClassSwap>& swaps) {
                allSwaps.insert(allSwaps.end(), swaps.begin(), swaps.end());
            });

        // enrol students in classes
        timetableManager.enrolOrWaitlistStudent(FULL_CLASS.id, STUDENT_1);
        timetableManager.enrolOrWaitlistStudent(FULL_CLASS_2.id, STUDENT_2);

        // student 2 tries to transfer from FULL_CLASS_2 to FULL_CLASS
        timetableManager.transferOrWaitlistStudent(STUDENT_2, FULL_CLASS_2.id,
                                                   FULL_CLASS.id);

        // student 1 drops the class -- the swap handler should be called, adding the swap to allSwaps
        timetableManager.unenrolStudent(FULL_CLASS.id, STUDENT_1);
        REQUIRE(timetableManager.getNumEnrollments(FULL_CLASS.id) == 1);
        REQUIRE(timetableManager.getNumEnrollments(FULL_CLASS_2.id) == 0);
        REQUIRE(allSwaps == std::vector<ClassSwap>{
                                {STUDENT_2, FULL_CLASS_2.id, FULL_CLASS.id}});
        // student 2 should be moved off the waitlist and be enrolled
        REQUIRE(timetableManager.getEnrolledStudents(FULL_CLASS.id) ==
                std::vector<std::string>{STUDENT_2});
    }
}

TEST_CASE("resolveWaitlistCycles", "[UltraAdvanced]") {
    SECTION("Students waitlist for each others' classes") {
        TimetableManager timetableManager{{FULL_CLASS, FULL_CLASS_2}};

        // enrol students in classes
        timetableManager.enrolOrWaitlistStudent(FULL_CLASS.id, STUDENT_1);
        timetableManager.enrolOrWaitlistStudent(FULL_CLASS_2.id, STUDENT_2);
        // student 1 tries to transfer from FULL_CLASS to FULL_CLASS_2
        timetableManager.transferOrWaitlistStudent(STUDENT_1, FULL_CLASS.id,
                                                   FULL_CLASS_2.id);
        // student 2 tries to transfer from FULL_CLASS_2 to FULL_CLASS
        timetableManager.transferOrWaitlistStudent(STUDENT_2, FULL_CLASS_2.id,
                                                   FULL_CLASS.id);
        // the timetable manager should resolve the waitlist cycle automatically upon the second transferOrWaitlistStudent call

        REQUIRE(timetableManager.getEnrolledStudents(FULL_CLASS.id) ==
                std::vector<std::string>{STUDENT_2});
        REQUIRE(timetableManager.getEnrolledStudents(FULL_CLASS_2.id) ==
                std::vector<std::string>{STUDENT_1});
    }
}
