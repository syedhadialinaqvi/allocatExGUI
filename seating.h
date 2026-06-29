#pragma once
#include <string>
#include <vector>

#define MAX_ROOMS 20
#define MAX_CLASSES 30
#define MAX_STUDENTS_PER_CLASS 200
#define MAX_INVIGILATORS 20

struct Room {
    std::string roomNumber;
    int capacity;
    int available;
};

struct StudentClass {
    std::string className;
    std::string rollPrefix;
    int startRoll;
    int endRoll;
    int studentCount;
};

struct Invigilator {
    std::string name;
};

struct SeatEntry {
    int seatNo;
    std::string rollNumber;
    std::string className;  // NEW: track which class this student belongs to
};

struct SeatingRoom {
    std::string roomNumber;
    int capacity;
    int filled;
    std::string invigilator;
    std::vector<SeatEntry> seats;
};

enum class PlanMode {
    Normal,
    AntiCheat
};

struct AppData {
    std::vector<Room> rooms;
    std::vector<StudentClass> classes;
    std::vector<Invigilator> invigilators;
    std::vector<SeatingRoom> seatingPlan;
    bool planGenerated = false;
    PlanMode planMode = PlanMode::Normal;
};
