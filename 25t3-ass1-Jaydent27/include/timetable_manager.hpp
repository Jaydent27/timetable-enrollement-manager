#pragma once

// TODO: add any additional includes you need
#include <functional>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>
#include <map>
#include <queue>

#include "types.hpp"

class TimetableManager {
   public:
    // STAGE 1
    TimetableManager();
    TimetableManager(const std::vector<Class>& classes);

    ~TimetableManager();

    void addClass(const Class& c);
    void addClass(const std::string& id, int capacity,
                  const std::string& instructor, Time startTime, Time endTime);
    void removeClass(const std::string& id);

    void setClassCapacity(const std::string& id, int capacity);
    void setClassInstructor(const std::string& id,
                            const std::string& instructor);

    int getNumClasses() const;
    int getClassCapacity(const std::string& id) const;
    std::string getClassInstructor(const std::string& id) const;
    std::vector<std::string> getClassIds() const;
    std::string getEarliestClass() const;
    std::string getLatestClass() const;
    std::string getLongestClass() const;
    std::vector<std::string> getClassesAtTime(Time time) const;
    void printClasses(std::ostream& os) const;

    // STAGE 2
    void enrolStudent(const std::string& classId, const std::string& studentId);
    void unenrolStudent(const std::string& classId,
                        const std::string& studentId);

    int getNumStudents() const;
    int getNumEnrollments(const std::string& classId) const;
    std::vector<std::string> getEnrolledStudents(
        const std::string& classId) const;
    std::vector<std::string> getEnrolledClasses(
        const std::string& studentId) const;
    std::vector<std::string> getAllStudents() const;
    std::vector<std::string> getAllStudents(
        const std::string& instructor) const;

    TimetableManager& operator+=(const Class& c);
    TimetableManager& operator-=(const std::string& id);

    TimetableManager& operator+=(const TimetableManager& other);
    TimetableManager operator+(const TimetableManager& other);

    TimetableManager(const TimetableManager& other);
    TimetableManager(TimetableManager&& other);

    TimetableManager& operator=(const TimetableManager& other);
    TimetableManager& operator=(TimetableManager&& other);

    // STAGE 3
    bool operator==(const TimetableManager& other) const;
    bool operator!=(const TimetableManager& other) const;

    bool operator<(const TimetableManager& other) const;
    bool operator>(const TimetableManager& other) const;

    std::vector<std::pair<std::string, std::string>> getScheduleConflicts(
        const std::string& studentId) const;
    std::vector<std::string> getAvailableClasses(
        const std::string& studentId) const;
    std::vector<TimeSpan> getFreeTimes(const std::set<std::string>& studentIds,
                                       Time start, Time end) const;

    // STAGE 4
    void setClassSwapHandler(
        std::function<void(const std::vector<ClassSwap>&)> handler);
    void enrolOrWaitlistStudent(const std::string& classId,
                                const std::string& studentId);
    void transferOrWaitlistStudent(const std::string& studentId,
                                   const std::string& oldClassId,
                                   const std::string& newClassId);
                                   

   private:
    // Member Variables
    std::vector<Class> mClasses;
    std::map<std::string, std::set<std::string>> mEnrollments;
    struct WaitlistStudent {
        std::string studentId;
        std::optional<std::string> oldClassId;
    };
    std::map<std::string, std::queue<WaitlistStudent>> mWaitlists;

    // Handler for class swaps
    std::function<void(const std::vector<ClassSwap>&)> mClassSwapHandler;

    // Helper function Prototypes
    std::vector<Class>::iterator findClassId(const std::string& givenID);
    std::vector<Class>::const_iterator findClassId(const std::string& givenID) const;
    int weeklyTimeInMins(const Time& time) const;
    bool spanAcrossWeek(int start, int end) const;
    int weeklyDurationInMins(const TimeSpan& duration) const;
    bool isClassRunning(const Class& currentClass, const Time& statedTime) const;
    int getTotalDurationInMins(const TimetableManager& timeManager) const;
    bool classTimesOverlap(const Class& classA, const Class& classB) const;
    std::vector<Class> findEnrolledClasses(const std::vector<std::string>& classIds) const;
    std::vector<TimeSpan> minsToDateTime(const std::vector<std::pair<int, int>>& freeTimeIntervals) const;
};
