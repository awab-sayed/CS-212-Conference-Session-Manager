#ifndef BOOKING_H
#define BOOKING_H
#include <iostream>
#include <string>
#include "Session.h"

using namespace std;

struct BookingManager {
    Attendee bookedList[200];
    int bookedCount = 0;
    int nextAttendeeID = 1001;

    int generateAttendeeID() {
        int id = nextAttendeeID;
        nextAttendeeID++;
        return id;
    }

    bool isAlreadyBooked(string attendeeName, int sessionId) {
        for (int i = 0; i < bookedCount; i++) {
            if (bookedList[i].name == attendeeName && bookedList[i].requestedSessionID == sessionId) {
                return true;
            }
        }
        return false;
    }

   
    bool hasTimeConflict(string attendeeName, int startH, int endH) {
        for (int i = 0; i < bookedCount; i++) {
            if (bookedList[i].name == attendeeName) {
                if (startH < bookedList[i].endHour && bookedList[i].startHour < endH) {
                    return true;
                }
            }
        }
        return false;
    }

    bool saveBooking(Attendee person) {
        if (bookedCount >= 200) {
            cout << "Error: Booking list is full (Max 200)!\n";
            return false;
        }
        bookedList[bookedCount] = person;
        bookedCount++;
        return true;
    }
    bool deleteBooking(int attendeeId, int sessionId) {
        int foundIndex = -1;
        for (int i = 0; i < bookedCount; i++) {
            if (bookedList[i].id == attendeeId && bookedList[i].requestedSessionID == sessionId) {
                foundIndex = i;
                break;
            }
        }

        if (foundIndex == -1) {
            return false;
        }

        for (int i = foundIndex; i < bookedCount - 1; i++) {
            bookedList[i] = bookedList[i + 1];
        }
        bookedCount--;
        return true;
    }

    void removeBookingsBySession(int sessionId) {
        int i = 0;
        while (i < bookedCount) {
            if (bookedList[i].requestedSessionID == sessionId) {
                for (int j = i; j < bookedCount - 1; j++) {
                    bookedList[j] = bookedList[j + 1];
                }
                bookedCount--;
            } else {
                i++;
            }
        }
    }

    bool enterSession(int attendeeId, int sessionId) {
        for (int i = 0; i < bookedCount; i++) {
            if (bookedList[i].id == attendeeId && bookedList[i].requestedSessionID == sessionId) {
                if (bookedList[i].hasEntered == true) {
                    cout << "Notice: Attendee " << bookedList[i].name
                         << " (ID: " << attendeeId << ") is already inside Session " << sessionId << "!\n";
                    return false;
                }

                bookedList[i].hasEntered = true;
                cout << "Welcome! Attendee " << bookedList[i].name
                     << " (ID: " << attendeeId << ") entered Session " << sessionId << " successfully!\n";
                return true;
            }
        }

        cout << "Access Denied: No booking found for Attendee ID " << attendeeId
             << " in Session " << sessionId << "!\n";
        return false;
    }

    void displayBookings() {
        if (bookedCount == 0) {
            cout << "No confirmed bookings yet.\n";
            return;
        }
        for (int i = 0; i < bookedCount; i++) {
            cout << "Attendee ID: " << bookedList[i].id
                 << " | Name: " << bookedList[i].name
                 << " | Session: " << bookedList[i].requestedSessionID
                 << " (" << formatTimeSlot(bookedList[i].startHour, bookedList[i].endHour) << ")";

            if (bookedList[i].hasEntered == true) {
                cout << " | Status: Booked & Entered\n";
            } else {
                cout << " | Status: Booked (Not Entered Yet)\n";
            }
        }
        cout << "Total confirmed bookings: " << bookedCount << "\n";
    }
    bool hasAttendeeEntered(int attendeeId, int sessionId) {
        for (int i = 0; i < bookedCount; i++) {
            if (bookedList[i].id == attendeeId && bookedList[i].requestedSessionID == sessionId) {
                return bookedList[i].hasEntered;
            }
        }
        return false;
    }
 int countCheckedIn(int sessionId) {
        int enteredCount = 0;
        for (int i = 0; i < bookedCount; i++) {
            if (bookedList[i].requestedSessionID == sessionId && bookedList[i].hasEntered) {
                enteredCount++;
            }
        }
        return enteredCount;
    }   

};

#endif