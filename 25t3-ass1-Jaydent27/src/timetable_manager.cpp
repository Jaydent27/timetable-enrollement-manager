#include "../include/timetable_manager.hpp"
#include "../include/types.hpp"
#include <stdexcept>
#include <iostream>
#include <vector>
#include <set>
#include <string>
#include <utility>
#include <algorithm>
#include <map>
#include <tuple>


// Constructor initialising timetable manager with no classes
TimetableManager::TimetableManager() : mClasses {} {}

// Constructor initialising timetable manager with classes and their respective details
TimetableManager::TimetableManager(const std::vector<Class>& classes)  {

    std::set<std::string> uniqueID;
    for (const auto& elem : classes) {
        std::cout << "Checking ID: " << elem.id << "\n";
        auto ClassSuccess = uniqueID.insert(elem.id);
        if (!ClassSuccess.second) {
            throw std::invalid_argument("Error: Duplicate class IDs detected!");
        }
    }
    mClasses = classes;
}

// Destructor automatically destroying timetable manager classes, freeing up memory
TimetableManager::~TimetableManager() {}

// Function taking in a class object and adding it to the timetable manager
void TimetableManager::addClass(const Class& c) {

    for (const auto& currentClass : mClasses) {
        std::cout << c.id << std::endl;
        if (currentClass.id == c.id) {
            throw std::invalid_argument("Error: Class with this ID already exists!");
        }
    }

    mClasses.push_back(c);
}

// Function taking in specific details and adding a corresponding new class to the timetable manager
void TimetableManager::addClass(const std::string& id, int capacity,
                                const std::string& instructor, Time startTime,
                                Time endTime) {
    
    // Check if class with given id already exists in timetable manager and throw exception if true
    for (const auto& currentClass : mClasses) {
        if (currentClass.id == id) {
            throw std::invalid_argument("Error: Class with this ID already exists!");
        }
    }

    // Create new class with given details before pushing to timetable manager
    Class newClass;
    newClass.id = id;
    newClass.capacity = capacity;
    newClass.instructor = instructor;
    newClass.time.start = startTime;
    newClass.time.end = endTime;

    mClasses.push_back(newClass);

}

// Removes a class with a given id from the timetable manager
void TimetableManager::removeClass(const std::string& id) {
    
    // Throw exception if no class with id found after calling helper function
    auto classExists = findClassId(id);
    if (classExists == mClasses.end()) {
        throw std::invalid_argument("Error: No class with the given id found");
    }
    
    // Erase class with matching id
    mClasses.erase(classExists);

    // Remove any enrollments and waitlists associated with the class
    if (mEnrollments.count(id) > 0) {
        mEnrollments.erase(id);
    } 
    if (mWaitlists.count(id) > 0) {
        mWaitlists.erase(id);
    }
}

// Set capacity of class with a given id to the given capacity
void TimetableManager::setClassCapacity(const std::string& id, int capacity) {
    
    // Throw exception if no class with id found after calling helper function or capacity not positive
    auto classExists = findClassId(id);
    if (classExists == mClasses.end() || capacity <= 0) {
        throw std::invalid_argument("Error: No class with the given id found or capacity entered is not a positive number");
    }

    // Check if capacity is less than the number of students enrolled in the class and throw exception if true
    auto enrolledStudents = mEnrollments[id];
    if (capacity < enrolledStudents.size()) {
        throw std::logic_error("Error: New capacity is less than number of students already enrolled");
    }
    classExists->capacity = capacity;
}

// Set instructors of the class with the given id to the given instructor name
void TimetableManager::setClassInstructor(const std::string& id,
                                          const std::string& instructor) {

    // Throw exception if no class with id found after calling helper function
    auto classExists = findClassId(id);
    if (classExists == mClasses.end()) {
        throw std::invalid_argument("Error: No class with the given id found");
    }

    classExists->instructor = instructor;

    
}
// Return the number of classes in the timetable manager
int TimetableManager::getNumClasses() const {
    return static_cast<int>(mClasses.size());
}

// Returns the capacity of a class with a given id
int TimetableManager::getClassCapacity(const std::string& id) const {

    // Throw exception if no class with id found after calling helper function
    auto classExists = findClassId(id);
    if (classExists == mClasses.cend()) {
        throw std::invalid_argument("Error: No class with the given id found");
    }

    return classExists->capacity;
}

std::string TimetableManager::getClassInstructor(const std::string& id) const {

    // Throw exception if no class with id found after calling helper function
    auto classExists = findClassId(id);
    if (classExists == mClasses.cend()) {
        throw std::invalid_argument("Error: No class with the given id found");
    }
    
    return classExists->instructor;
}

// Returns a lexicographically ordered vector of all classes based on id
std::vector<std::string> TimetableManager::getClassIds() const {
    
    // Creates a copy of the class IDs in an std::vector<std::string>
    std::vector<std::string> orderedClass;
    for (const auto& currentClass : mClasses) {
        orderedClass.push_back(currentClass.id);
    }

    // Sort newly copied class IDs in lexicographical order
    std::sort(orderedClass.begin(), orderedClass.end());
    return orderedClass;
}

// Returns the id of the class with earliest start time in the timetable manager regardless of day of the week
std::string TimetableManager::getEarliestClass() const {

    // Throw exception for empty timetable manager
    if (mClasses.empty()) {
        throw std::logic_error("Error: No classes in timetable manager");
    }
    
    // Find the class with the earliest start time and return an iterator to that class 
    auto earliestClass = std::min_element(
        mClasses.cbegin(), mClasses.cend(), 
        [](const auto& classA, const auto& classB) {
            // Compare the hour first and return the class with the earliest hour
            if (classA.time.start.hour != classB.time.start.hour) 
                return classA.time.start.hour < classB.time.start.hour;

            // Compare minutes if hours match and return the class with the earliest minute 
            if (classA.time.start.minute != classB.time.start.minute)
               return classA.time.start.minute < classB.time.start.minute;
            
            // Returns the class with the lexicographically first id when multiple classes have the same start time
            return classA.id < classB.id;
        }
    );

    return earliestClass->id;
}

// Returns the id of the class with latest start time in the timetable manager regardless of day of the week
std::string TimetableManager::getLatestClass() const {

    // Throw exception for empty timetable manager 
    if (mClasses.empty()) {
        throw std::logic_error("Error: No classes in timetable manager");
    }

    // Find the class with the latest start time and return an iterator to that class 
    auto latestClass = std::max_element(
        mClasses.cbegin(), mClasses.cend(), 
        [](const auto& classA, const auto& classB) {
            // Compare the hour first, and order classes from earliest to latest
            if (classA.time.start.hour != classB.time.start.hour) 
                return classA.time.start.hour < classB.time.start.hour;

            // Compare minutes if hours match, ordering the matching hour classes from earliest to latest 
            if (classA.time.start.minute != classB.time.start.minute)
               return classA.time.start.minute < classB.time.start.minute;
            
            // Returns the class with the lexicographically first id when multiple classes have the same start time
            return classA.id > classB.id;
        }
    );

    return latestClass->id;
}

// Returns the id of the class with the longest duration in the timetable manager 
std::string TimetableManager::getLongestClass() const {

    // Throw exception for empty timetable manager 
    if (mClasses.empty()) {
        throw std::logic_error("Error: No classes in timetable manager");
    }

    // Find the class with the longest duration and return an iterator to that class
    auto longestClass = std::max_element(
        mClasses.cbegin(), mClasses.cend(),
        [this](const auto& classA, const auto& classB) {
            // Calculate each class duration in minutes
            int durA = weeklyDurationInMins(classA.time);
            int durB = weeklyDurationInMins(classB.time);
            
            // Order durations from shortest to greatest
            // Classes with identical durations ordered in lexographical order based on ids
            if (durA != durB) 
                return durA < durB;

            return classA.id > classB.id;
        }
    );

    return longestClass->id;
}

// Returns a vector of ids of classes running at a given time
std::vector<std::string> TimetableManager::getClassesAtTime(Time time) const {
    
    // Copy ids of classes running at given time into a vector of strings 
    std::vector<std::string> runningClassIds;
    for (const auto& currentClass : mClasses) {
        
        // Call helper function to identify each class in timetable manager that runs at the given time
        if (isClassRunning(currentClass, time)) {
            runningClassIds.push_back(currentClass.id);
        }
    }

    return runningClassIds;
}

// Prints information of each class in the timetable manager to the given output stream
void TimetableManager::printClasses(std::ostream& os) const {
    
    // Make copy of classes in another vector of classes
    std::vector<Class> orderedClasses;
    for (const auto& currentClass : mClasses) {
        orderedClasses.push_back(currentClass);
    }
    
    // sort the copied ids lexicographically by id
    std::sort(orderedClasses.begin(), orderedClasses.end(), 
        [](const Class& classA, const Class& classB) {
            return classA.id < classB.id;
        });
    
    // Print info for each class to output stream
    for (const auto& currentClass : orderedClasses) {
        os << "Class " << currentClass.id << " has capacity " << currentClass.capacity <<
        " and is taught by " << currentClass.instructor << '\n';
    }  
}

// Enrolls student with a given id into a class with given id
void TimetableManager::enrolStudent(const std::string& classId,
                                    const std::string& studentId) {
    
    // Call helper function to check if class with given id exists
    auto classToEnroll = findClassId(classId);
    if (classToEnroll == mClasses.end()) {
        throw std::invalid_argument("Error: No class with the given id found");
    }
    
    // Create key with classid 
    auto& classStudentIds = mEnrollments[classId];

    // Check if number of student ids in the class has reached capacity 
    if (classToEnroll->capacity == classStudentIds.size()) {
        throw::std::logic_error("Cannot enroll: Class already full");
    }
    
    // Insert student id into the set belonging to the class
    classStudentIds.insert(studentId);
    
}

// Unenrolls a student with given id from a class with given id
void TimetableManager::unenrolStudent(const std::string& classId,
                                      const std::string& studentId) {
    
    // Check if class with given id exists 
    const auto classExists = findClassId(classId);
    if (classExists == mClasses.cend()) {
        throw std::invalid_argument("Error: Class with provided id does not exist");
    }
    
    // Access class set with enrollments in map - creates key with class id if the class is not already present in the map
    auto& particularClass = mEnrollments[classId];

    // Check if student is not enrolled in class with given id
    if (particularClass.count(studentId) == 0) {
        throw std::invalid_argument("Error: Student not enrolled in the class with id provided");
    }
    
    // Remove the student's id from the set belonging to the class
    particularClass.erase(studentId);

    // Deal with waitlist if present
    auto& classWaitlist = mWaitlists[classId];
    if (!classWaitlist.empty()) {
        // Get the next student from the waitlist and enroll them into the class
        auto& nextWaiting = classWaitlist.front();

        // Check if the next student in the waitlist is transferring from a previous class
        if (nextWaiting.oldClassId.has_value()) {

            // Remove student from old class enrollment set and new class waitlist
            auto& oldClassStudents = mEnrollments[*nextWaiting.oldClassId];
            oldClassStudents.erase(nextWaiting.studentId);
            classWaitlist.pop();
            particularClass.insert(nextWaiting.studentId);
            
            // Call class swap handler and pass in the class swap details if handler is set
            if (mClassSwapHandler) {
            ClassSwap swapStudent{nextWaiting.studentId, *nextWaiting.oldClassId, classId};
            mClassSwapHandler({swapStudent});
            }
        } else {
            // Enroll a new student enrolling in a class for the first time and remove them from the waitlist
            classWaitlist.pop();
            particularClass.insert(nextWaiting.studentId);
            
            // Call class swap handler and pass in the class swap details if handler is set
            if (mClassSwapHandler) {
            ClassSwap swapStudent{nextWaiting.studentId, nextWaiting.oldClassId, classId};
            mClassSwapHandler({swapStudent});
            }
        }
    }
}

// Returns the total number of students enrolled across all classes
int TimetableManager::getNumStudents() const {

    // Make a copy of unique student ids in each class to a new set
    std::set<std::string> uniqueStudents;
    for (const auto& currentClass : mEnrollments) {
        uniqueStudents.insert(currentClass.second.begin(), currentClass.second.end());
    }
    
    // Count and return the number of student ids in set 
    return static_cast<int>(uniqueStudents.size());
}

// Returns number of students enrolled in class with a given id
int TimetableManager::getNumEnrollments(const std::string& classId) const {

    // Check if a class with the given id exists
    const auto classExists = findClassId(classId);
    if (classExists == mClasses.cend()) {
        throw std::invalid_argument("Error: Class with provided id does not exist");
    }
    
    // Locate class element set with enrollments in map and returns an enrollment size of 0 if the class if not present in the map
    const auto& targetClass = mEnrollments.find(classId);
    if (targetClass == mEnrollments.cend()) {
        return 0;
    }
    
    // Count and return number of students enrolled in the set of a class
    return static_cast<int>(targetClass->second.size());
}

// Returns a lexicographically ordered vector of ids of students enrolled in the class with the given id
std::vector<std::string> TimetableManager::getEnrolledStudents(
    const std::string& classId) const {
    
    // Check if a class with the given id exists
    const auto classExists = findClassId(classId);
    if (classExists == mClasses.cend()) {
        throw std::invalid_argument("Error: Class with provided id does not exist");
    }
    
    // Locate class element set with enrollments in map and returns an empty vector if the class if not present in the map
    const auto& targetClass = mEnrollments.find(classId);
    if (targetClass == mEnrollments.cend()) {
        return {};
    }
    
    // Copy student ids in set corresponding to particular class and return the vector of ids
    std::vector<std::string> classStudentIds(targetClass->second.begin(), targetClass->second.end());
    return classStudentIds;
}

// Returns a vector of ids of each class that a particular student with a given id is enrolled in
std::vector<std::string> TimetableManager::getEnrolledClasses(
    const std::string& studentId) const {

    // Determine if the given student id is present in each class; insert the class id into the vector string if true  
    std::vector<std::string> enrolledClasses;
    for (const auto& currentClass : mEnrollments) {
        const auto& student = currentClass.second.find(studentId);
        if (student != currentClass.second.cend()) {
            enrolledClasses.push_back(currentClass.first);
        }
    }
    
    // Return the vector of ids after sorting in lexicographical order 
    std::sort(enrolledClasses.begin(), enrolledClasses.end());
    return enrolledClasses;
}

// Returns a vector of lexicographically ordered ids of students enrolled across all classes
std::vector<std::string> TimetableManager::getAllStudents() const {

    // Copy each student id in each class into a set of strings, to lexicographically arrange the ids and ensure unique ids
    std::set<std::string> orderedStudents;
    for (const auto& currentClass : mEnrollments) {
        orderedStudents.insert(currentClass.second.cbegin(), currentClass.second.cend());
    }

    // Return the vector of ids after sorting in lexicographical order
    std::vector<std::string> enrolledStudents(orderedStudents.begin(), orderedStudents.end());
    return enrolledStudents;
}

// Returns a vector of lexicographically ordered ids of students enrolled in any class taught by a particular instructor
std::vector<std::string> TimetableManager::getAllStudents(
    const std::string& instructor) const {
    
    // Loop through all classes to copy the ids of each class taught by the instructor of the given name  
    std::vector<std::string> classesTaught;
    for (const auto& currentClass : mClasses) {
        if (currentClass.instructor == instructor) {
            classesTaught.push_back(currentClass.id);
        }
    }
    
    // Locate the id each class taught by the instructor and copy the ids of each enrolled student in the class
    std::set<std::string> taughtOrderedStudents;
    for (const auto& classId : classesTaught) {
        auto matchClass = mEnrollments.find(classId);
        if (matchClass != mEnrollments.cend()) {
            taughtOrderedStudents.insert(matchClass->second.cbegin(), matchClass->second.cend());
        }
    }

    // Return the vector of ids after sorting in lexicographical order
    std::vector<std::string> studentsTaught(taughtOrderedStudents.begin(), taughtOrderedStudents.end());
    return studentsTaught;
}

// Adds a class with the associated details into the timetable manager 
TimetableManager& TimetableManager::operator+=(const Class& c) {

    // Check if class with given id already exists in timetable manager
    if (findClassId(c.id) != mClasses.end()) {
        throw std::invalid_argument("Error: Class with this ID already exists!");
    }
    
    // Push new class to manager if class does not already exist
    mClasses.push_back(c);
    return *this;
}

// Removes a class with a given id from the timetable manager 
TimetableManager& TimetableManager::operator-=(const std::string& id) {
    
    // Check if class with given id already exists in timetable manager
    auto classExists = findClassId(id);
    if (classExists == mClasses.end()) {
        throw std::invalid_argument("Error: No class with the given id found");
    }
    
    // Remove class from timetable manager
    mClasses.erase(classExists);
    return *this;
}

// Adds all classes and enrollments from timetable manager 'other' to the current timetable manager
TimetableManager& TimetableManager::operator+=(const TimetableManager& other) {
    
    // Loop through classes in other 
    for (const auto& currentClass : other.mClasses) {
        // Check if class in other already exists in the current timetable manager; if not, copy the class
        if (findClassId(currentClass.id) != this->mClasses.end()) continue; 
        
        this->mClasses.push_back(currentClass);
            
        // Locate enrollments of specific class in other and copy the student ids into the current timetable manager
        const auto targetClass = other.mEnrollments.find(currentClass.id);
        if (targetClass != other.mEnrollments.cend()) {
            this->mEnrollments[currentClass.id].insert(
            targetClass->second.cbegin(),
            targetClass->second.cend()); 
        }
        
    }

    return *this;
}

// Returns a new timetable manager combining classes and enrollments from the current and other timetable managers
TimetableManager TimetableManager::operator+(const TimetableManager& other) {
    // Copy classes, enrollments and other associated objects from the current timetable manager into a new manager newManager
    TimetableManager newTimetableManager;
    newTimetableManager.mClasses = this->mClasses;
    newTimetableManager.mEnrollments = this->mEnrollments;
    
    // Loop through classes in other
    for (const auto& currentClass : other.mClasses) {
          // Check if class in other already exists in the new timetable manager; if not, copy the class to newTimetableManager
        if (newTimetableManager.findClassId(currentClass.id) != newTimetableManager.mClasses.end()) continue;
        newTimetableManager.mClasses.push_back(currentClass);
            
        // Locate enrollments of specific class in other and copy the student ids into the newTimetableManager
        const auto targetClass = other.mEnrollments.find(currentClass.id);
        if (targetClass != other.mEnrollments.cend()) {
            newTimetableManager.mEnrollments[currentClass.id].insert(
                targetClass->second.cbegin(),
                targetClass->second.cend());
        }
    }

    return newTimetableManager;
}

// Copy constructor for TimetableManager class, copying from other except enrollments
TimetableManager::TimetableManager(const TimetableManager& other) : mClasses{other.mClasses}, mEnrollments{} {}

// Move constructor for TimetableManager class, moving all contents from other to a new timetable manager
TimetableManager::TimetableManager(TimetableManager&& other)
// Clear and invalidate the resources from other
 : mClasses{std::exchange(other.mClasses, {})},
   mEnrollments{std::exchange(other.mEnrollments, {})} {}


// Copy assignment operator creating new timetable manager that is a copy of other but with no enrollments
TimetableManager& TimetableManager::operator=(const TimetableManager& other) {
    // Prevent self assignment of other 
    if (this == &other) {
        return *this;
    }
    
    // Clear existing classes and enrollments before assignment
    mClasses.clear();
    mEnrollments.clear();
    
    // Assign classes from other, but leave enrollments empty
    mClasses = other.mClasses;    
    return *this;
}

// Move assignment operator moving contents of timetable manager other into the current timetable manager
TimetableManager& TimetableManager::operator=(TimetableManager&& other) {
    // Prevent self assignment of other 
    if (this == &other) {
        return *this;
    }
    
    // Assign classes and enrollments from other, then clear and invalidate resources in other
    mClasses = std::exchange(other.mClasses, {});
    mEnrollments = std::exchange(other.mEnrollments, {});
    return *this;
}

// Returns true if the current timetable manager has the same classes and enrollments to timetable manager other
bool TimetableManager::operator==(const TimetableManager& other) const {

    // Copy classes into a map, with each class id as key and capacity, instructor and time in minutes, in a tuple in a set
    std::map<std::string, std::set<std::tuple<int, std::string, std::pair<int, int>>>> sortedClasses;
    for (const auto& currentClass : this->mClasses) {
        // Class start and end times are converted into durations in minutes
        auto& specificClass = sortedClasses[currentClass.id];
        specificClass.insert(std::make_tuple(currentClass.capacity, currentClass.instructor, std::make_pair(weeklyTimeInMins(currentClass.time.start), weeklyTimeInMins(currentClass.time.end))));
    }
    
    // Copy other classes into a map, with each class id as key and capacity, instructor and time in minutes, in a tuple in a set
    std::map<std::string, std::set<std::tuple<int, std::string, std::pair<int, int>>>> otherSortedClasses;
    for (const auto& currentClass : other.mClasses) {
        // Class start and end times are converted into durations in minutes
        auto& otherClass = otherSortedClasses[currentClass.id];
        otherClass.insert(std::make_tuple(currentClass.capacity, currentClass.instructor, std::make_pair(weeklyTimeInMins(currentClass.time.start), weeklyTimeInMins(currentClass.time.end))));
    }

    return (sortedClasses == otherSortedClasses) && (this->mEnrollments == other.mEnrollments);
}

// Returns true if the current timetable manager does not equal timetable manager other
bool TimetableManager::operator!=(const TimetableManager& other) const {
    return !(*this == other);
}

// Returns true if total duration of classes in current timetable manager is strictly less than that of other
bool TimetableManager::operator<(const TimetableManager& other) const {
    return getTotalDurationInMins(*this) < getTotalDurationInMins(other);
}

// Returns true if total duration of classes in current timetable manager is strictly greater than that of other
bool TimetableManager::operator>(const TimetableManager& other) const {
    return getTotalDurationInMins(*this) > getTotalDurationInMins(other);
}

// Returns a vector of pairs of class ids for the classes a particular student is enrolled in, with overlapping schedules 
std::vector<std::pair<std::string, std::string>>
TimetableManager::getScheduleConflicts(const std::string& studentId) const {
    
    // Find the ids then class objects in that correspond to the enrolled class ids;
    const auto enrolledClassIds = getEnrolledClasses(studentId);
    std::vector<Class> enrolledClasses = findEnrolledClasses(enrolledClassIds);

    // Initialise vector to store pairs of overlapping class ids
    std::vector<std::pair<std::string, std::string>> clashingClasses;

    // Loop through each class and check if current class schedule overlaps with that of any other class
    for (size_t i{0}; i < enrolledClasses.size(); i++) {
        for (size_t j{i + 1}; j < enrolledClasses.size(); j++) {
            // If overlap detected, copy the pair of overlapping class schedule ids to the vector
            if (classTimesOverlap(enrolledClasses[i], enrolledClasses[j])) {
                clashingClasses.push_back(std::make_pair(enrolledClasses[i].id, enrolledClasses[j].id));
            }
        }
    }

    return clashingClasses;
}

// Returns a vector of pairs of ids of classes a student is not enrolled in, that have no overlapping schedules
std::vector<std::string> TimetableManager::getAvailableClasses(
    const std::string& studentId) const {
    
    // Find the ids then class objects that correspond to the enrolled class ids;
    const auto enrolledClassIds = getEnrolledClasses(studentId);
    std::vector<Class> enrolledClasses = findEnrolledClasses(enrolledClassIds);

    // Initialise vector to store pairs of non-overlapping class ids
    std::vector<std::string> availableClasses;

    // Loop through classes student is not enrolled in and check if any class schedule overlaps with that of any enrolled class
    for (const auto& currentClass : mClasses) {
        // If student not enrolled in any classes, copy all class ids to available classes
        if (enrolledClasses.empty()) {
            availableClasses.push_back(currentClass.id);
            continue;
        }
        for (const auto& enrolledClass : enrolledClasses) {
            // Check if the current class is one that the student is already enrolled in
            if (currentClass.id == enrolledClass.id) continue; 

            // // If no overlap detected, copy the non-overlapping class id which the student is not enrolled in
            if (!classTimesOverlap(currentClass, enrolledClass)) {
                availableClasses.push_back(currentClass.id);
            }
        }
    }
    return availableClasses;
}

// Return a vector of time spans representing free times for a given set of students
std::vector<TimeSpan> TimetableManager::getFreeTimes(
    const std::set<std::string>& studentIds, Time start, Time end) const {
    
    // Loop through each student id to find and copy their enrolled classes
    std::vector<Class> enrolledClasses;
    for (const auto& studentId : studentIds) {
        const auto enrolledClassIds = getEnrolledClasses(studentId);
        auto foundClass = findEnrolledClasses(enrolledClassIds);
        enrolledClasses.insert(enrolledClasses.end(), foundClass.begin(), foundClass.end());
    }
    
    // Push each time interval into a vector of TimeSpan objects
    std::vector<std::pair<int, int>> busyTimes;
    for (const auto& currentClass : enrolledClasses) {
        // Convert each class start and end times to cumulative minutes in particular week
        int startTime = weeklyTimeInMins(currentClass.time.start);
        int endTime = weeklyTimeInMins(currentClass.time.end);
        busyTimes.push_back(std::make_pair(startTime, endTime));
    }
    
    // Sort the busy time intervals in ascending order based on start time
    std::sort(busyTimes.begin(), busyTimes.end(),
        [](const std::pair<int, int>& spanA, const std::pair<int, int>& spanB) {
            return spanA.first < spanB.first;
        });
    
    // Group overlapping busy time intervals together with non overlapping busy time intervals
    std::vector<std::pair<int, int>> combinedBusyTimes;
    for (const auto& classInterval : busyTimes) {
        if (combinedBusyTimes.empty() || classInterval.first > combinedBusyTimes.back().second) {
            combinedBusyTimes.push_back(classInterval);
        } else {
            combinedBusyTimes.back().second = std::max(combinedBusyTimes.back().second, classInterval.second);
        }
    }

    // Convert the stated start and end times to cumulative minutes in particular week and account for a potential weekly overlap
    int statedStart = weeklyTimeInMins(start);
    int statedEnd = weeklyTimeInMins(end);
    if (statedStart > statedEnd) {
        statedEnd += 7 * 24 * 60;
    }

    // Edit combined time intervals to only include those a range between the start and end times
    std::vector<std::pair<int, int>> relevantBusyTimes;
    for (auto& classInterval : combinedBusyTimes) {
        // Skip class intervals that fall completely outside the stated time range 
        if (classInterval.second <= statedStart || classInterval.first >= statedEnd) {
            continue;
        }
        // Adjust class intervals that partially fall outside of the stated time range
        relevantBusyTimes.push_back(std::make_pair(
            std::max(classInterval.first, statedStart),
            std::min(classInterval.second, statedEnd)
        ));
    }

    // Loop through the relevant busy time intervals to find free time intervals between them
    std::vector<std::pair<int, int>> freeTimes;
    int previousEnd = statedStart;
    for (const auto& classInterval : relevantBusyTimes) {
        if (classInterval.first > previousEnd) {
            freeTimes.push_back(std::make_pair(previousEnd, classInterval.first));
        }
        previousEnd = classInterval.second;
    }

    // Check for potential free time after last busy time interval before the stated end time
    if (previousEnd < statedEnd) {
        freeTimes.push_back(std::make_pair(previousEnd, statedEnd));
    }

    // Convert time intervals in minutes to TimeSpan objects before returning
    return minsToDateTime(freeTimes);
}

// Sets a class swap handler function to be called whenever a student moves from waitlist to enrolment
void TimetableManager::setClassSwapHandler(
    std::function<void(const std::vector<ClassSwap>&)> handler) {
    mClassSwapHandler = handler;
}

// Enrolls a student into a class if capacity not yet reached, otherwise adds them to the waitlist
void TimetableManager::enrolOrWaitlistStudent(const std::string& classId,
                                              const std::string& studentId) {
    // Throw exception if no class with id found after calling helper function
    auto classExists = findClassId(classId);
    if (classExists == mClasses.end()) {
        throw std::invalid_argument("Error: No class with the given id found");
    }

    // Get list of enrolled students for the class in the set
    auto& enrolledStudents = mEnrollments[classId];
    
    // Check class capacity and enroll the student if capacity not yet reached
    if (enrolledStudents.size() < classExists->capacity) {
        enrolledStudents.insert(studentId);
    } else {
        // Add student to waitlist if class capacity already reached
        mWaitlists[classId].push({studentId, std::nullopt});
    }
}

// Transfers a student from one class to another or adds them to the waitlist if the new class is full
void TimetableManager::transferOrWaitlistStudent(
    const std::string& studentId, const std::string& oldClassId,
    const std::string& newClassId) {
    // Check if new class with given id exists and throw exception if not
    const auto& newClassExists = findClassId(newClassId);
    if (newClassExists == mClasses.end()) {
        throw std::invalid_argument("Error: No class with the given id found");
    }
    
    // Check if old class with given id exists throw exception if not
    const auto& oldClassExists = findClassId(oldClassId);
    if (oldClassExists == mClasses.end()) {
        throw std::invalid_argument("Error: No class with the given id found");
    }

    // Get list of enrolled students for the new class in the set
    auto& newClassStudents = mEnrollments[newClassId];
    // Check class capacity and transfer the student if capacity not yet reached
    if (newClassStudents.size() < newClassExists->capacity) {

        // Remove student from old class then enroll them into the new class
        auto& oldClassStudents = mEnrollments[oldClassId];
        oldClassStudents.erase(studentId);
        newClassStudents.insert(studentId);
    } else {
        // Add student to waitlist if class capacity already reached
        mWaitlists[newClassId].push({studentId, oldClassExists->id});
    }
}



/* Helper Functions */

// Returns iterator to class with matching ID in timetable manager
std::vector<Class>::iterator TimetableManager::findClassId(const std::string& givenID) {

    // return iterator to element after the last if no matching class id found 
    for (auto it = mClasses.begin(); it != mClasses.end(); ++it) {
        if (it->id == givenID) {
            return it;
        }
    }

    return mClasses.end();
}

// Returns const iterator to class with matching ID in timetable manager
std::vector<Class>::const_iterator TimetableManager::findClassId(const std::string& givenID) const {

    // return iterator to element after the last if no matching class id found 
    for (auto it = mClasses.cbegin(); it != mClasses.cend(); ++it) {
        if (it->id == givenID) {
            return it;
        }
    }
    return mClasses.cend();
}

// Converts a given day and time in hours and minutes in a particular week, to a cumulative value in minutes
int TimetableManager::weeklyTimeInMins(const Time& time) const {
    return static_cast<int>(time.day) * 24 * 60 + time.hour * 60 + time.minute;
}

// Returns true if a class duration spans between one week to the next
bool TimetableManager::spanAcrossWeek(int start, int end) const {
    return start > end;
}


// Calculates the duration of class in minutes, accounting overlaps between days and weeks
int TimetableManager::weeklyDurationInMins(const TimeSpan& duration) const {
    
    // Get start and end times in cumulative minutes in a particular week
    int start = weeklyTimeInMins(duration.start);
    int end = weeklyTimeInMins(duration.end);
    
    // Duration time wraps around between overlapping weeks, otherwise returns the difference between end and start time
    if (spanAcrossWeek(start, end)) {
        return (7*24*60 - start) + end;
    }

    return end - start;
}

// Boolean checks if a particular class in the timetable manager is running at a given time
bool TimetableManager::isClassRunning(const Class& currentClass, const Time& statedTime) const {
    
    // Convert given time and class start/end times to cumulative minutes in the given week
    int givenTime = weeklyTimeInMins(statedTime);
    int classStartTime = weeklyTimeInMins(currentClass.time.start);
    int classEndTime = weeklyTimeInMins(currentClass.time.end);
    
    // Call helper function to check if particular class duration overlaps between weeks
    if (spanAcrossWeek(classStartTime, classEndTime)) {

        // if overlap present, given time must be identical to or later than the class start time in the first week
        // or less than the class end time in the second week
        return givenTime >= classStartTime || givenTime < classEndTime;
        
    } else {

        // if no week overlap, given time must be between the class start and end time 
        return givenTime >= classStartTime && givenTime < classEndTime; 
    }
}

// Sums the total duration of classes in a timetable manager in minutes
int TimetableManager::getTotalDurationInMins(const TimetableManager& timeManager) const {
    // Loop through each class in the timetable manager and sum its duration
    int totalDuration{};
    for (const auto& currentClass : timeManager.mClasses) {
        totalDuration += weeklyDurationInMins(currentClass.time);
    }

    return totalDuration;
}

// Boolean returning true if two class times overlap in the timetable manager
bool TimetableManager::classTimesOverlap(const Class& classA, const Class& classB) const {
    // Convert class start and end times to cumulative minutes in a particular week  
    int startA = weeklyTimeInMins(classA.time.start);
    int endA = weeklyTimeInMins(classA.time.end);
    int startB = weeklyTimeInMins(classB.time.start);
    int endB = weeklyTimeInMins(classB.time.end);
    
    // Check if both classes span between weeks and account for the end times overlapping into the next week
    if (startA > endA && startB > endB) {
        endA += 7 * 24 * 60;
        endB += 7 * 24 * 60;
    }
    // Check if only classA spans between weeks and account for the end time overlapping into the next week
    else if (startA > endA) {
        endA += 7 * 24 * 60;
        startB += 7 * 24 * 60;
        endB += 7 * 24 * 60;
    }
    // Check if only classB spans between weeks and account for the end time overlapping into the next week
    else if (startB > endB) {
        endB += 7 * 24 * 60;
        startA += 7 * 24 * 60;
        endA += 7 * 24 * 60;
    }

    // Check if class times overlap, where times ranges are inclusive of start time and exclusive of end time
    return (startA < endB) && (startB < endA);
}

// Returns a vector of Class objects that a student with a given id is enrolled in
std::vector<Class> TimetableManager::findEnrolledClasses(const std::vector<std::string>& classIds) const {
    // Loop through all classes in the timetable manager
    std::vector<Class> enrolledClasses;
    for (const auto& currentClass : mClasses) {
        // Check if the current class id matches the id one the student is enrolled in
        const auto foundClass = std::find(classIds.cbegin(), classIds.cend(), currentClass.id);
        if (foundClass != classIds.cend()) {
            enrolledClasses.push_back(currentClass);
        }
    }

    return enrolledClasses;
}

// Convert cumulative time in minutes in a vector time spans, back to a Time object 
std::vector<TimeSpan> TimetableManager::minsToDateTime(const std::vector<std::pair<int, int>>& minsTimeIntervals) const {
    // Define a vector of TimeSpan objects and the TimeSpan object for the converted intervals
    std::vector<TimeSpan> timeSpans;
    TimeSpan intervalSpan;  
    for (const auto& interval : minsTimeIntervals) {
        TimeSpan intervalSpan;
        // Convert start time in minutes back to Time object
        int startMins = interval.first % (7 * 24 * 60);
        intervalSpan.start.day = static_cast<Day>(startMins / (24 * 60));
        intervalSpan.start.hour = (startMins % (24 * 60)) / 60;
        intervalSpan.start.minute = startMins % 60;

        // Convert end time in minutes back to Time object
        int endMins = interval.second % (7 * 24 * 60);
        intervalSpan.end.day = static_cast<Day>(endMins / (24 * 60));
        intervalSpan.end.hour = (endMins % (24 * 60)) / 60;
        intervalSpan.end.minute = endMins % 60;
            
        // Push converted interval span to vector of TimeSpan objects
        timeSpans.push_back(intervalSpan);
    }

    return timeSpans;
}






