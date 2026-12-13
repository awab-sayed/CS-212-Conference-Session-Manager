#ifndef SESSION_H
#define SESSION_H

#include <iostream>
#include <string>

using namespace std;


string formatHour(int h) {
    if (h == 12) return "12:00 PM";
    if (h > 12 && h < 24) {
        int pm = h - 12;
        return (pm < 10 ? "0" : "") + to_string(pm) + ":00 PM";
    }
    if (h == 24 || h == 0) return "12:00 AM";
    return (h < 10 ? "0" : "") + to_string(h) + ":00 AM";
}


string formatTimeSlot(int startH, int endH) {
    return formatHour(startH) + " - " + formatHour(endH);
}


int normalizeHour(int h) {
    if (h >= 1 && h <= 8) {
        return h + 12;
    }
    return h;
}

struct Session {
    int sessionID;
    string title;
    string speaker;
    string timeSlot;
    int startHour;
    int endHour;
    int maxSeats;
    int enrolledCount;
    bool isCompleted;

    Session() {
        sessionID = 0;
        title = "";
        speaker = "";
        timeSlot = "";
        startHour = 10;
        endHour = 12;
        maxSeats = 0;
        enrolledCount = 0;
        isCompleted = false;
    }

    Session(int id, string t, string sp, int startH, int endH, int maxS) {
        sessionID = id;
        title = t;
        speaker = sp;
        startHour = startH;
        endHour = endH;
        timeSlot = formatTimeSlot(startH, endH);
        maxSeats = maxS;
        enrolledCount = 0;
        isCompleted = false;
    }

    void printInfo() {
        cout << "Session ID   : " << sessionID << "\n";
        cout << "Title        : " << title << "\n";
        cout << "Speaker      : " << speaker << "\n";
        cout << "Time Slot    : " << timeSlot << "\n";
        cout << "Seats        : " << enrolledCount << " / " << maxSeats << "\n";
        cout << "Status       : " << (isCompleted ? "Completed" : "Active") << "\n";
        cout << "----------------------------------------\n";
    }
        bool hasAvailableSeats() {
        return enrolledCount < maxSeats;
    }
};

struct Attendee {
    int id;
    string name;
    int requestedSessionID;
    string requestedSessionTitle;
    string requestedSessionSpeaker;
    int startHour;
    int endHour;
    bool isBooked;
    bool hasEntered;

    Attendee() {
        id = 0;
        name = "";
        requestedSessionID = 0;
        startHour = 0;
        endHour = 0;
        isBooked = false;
        hasEntered = false;
        requestedSessionTitle = "";
        requestedSessionSpeaker = "";
        
    }

    Attendee(int attendeeId, string attendeeName, int sessionId, bool bookedStatus, int sHour, int eHour, string sessionTitle = "", string sessionSpeaker = "") {
        id = attendeeId;
        name = attendeeName;
        requestedSessionID = sessionId;
        isBooked = bookedStatus;
        hasEntered = false;
        startHour = sHour;
        endHour = eHour;
        requestedSessionTitle = sessionTitle;
        requestedSessionSpeaker = sessionSpeaker;
    }
    void printInfo() {
    cout << "ID: " << id << " | Name: " << name;
    cout     << " | Session ID: " << requestedSessionID;
     cout    << " | Title: " << requestedSessionTitle;
    cout     << " | Speaker: " << requestedSessionSpeaker;
    if (isBooked) cout << " | Status: Booked\n";
    else cout << " | Status: Not Booked\n";
}
};

#endif