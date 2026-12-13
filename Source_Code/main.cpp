#include <iostream>
#include <string>
#include <limits>
#include "Session.h"
#include "BST.h"
#include "linkedlist.h"
#include "Stack.h"
#include "Queue.h"
#include "booking.h"

using namespace std;


LinkedList schedule;
BST sessionTree;
Queue waitingQueue(50);
Stack completedStack(50);
BookingManager bookings;
int currentConferenceHour = 10; 

int readInt(string promptMessage) {
    int inputNumber;
    while (true) {
        cout << promptMessage;
        cin >> inputNumber;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a valid number.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return inputNumber;
        }
    }
}

string readLine(string promptMessage) {
    string inputText;
    cout << promptMessage;
    getline(cin, inputText);
    return inputText;
}

int getLatestEndHour(Node* currentNode, int earliestStartHour) {
    if (currentNode == nullptr) return earliestStartHour;
    int latestHour = earliestStartHour;
    if (!currentNode->data.isCompleted && currentNode->data.endHour > latestHour) {
        latestHour = currentNode->data.endHour;
    }
    int leftSubtreeMax = getLatestEndHour(currentNode->left, latestHour);
    return getLatestEndHour(currentNode->right, leftSubtreeMax);
}

bool hasTreeTimeOverlap(Node* currentNode, int startHour, int endHour, int excludedSessionId) {
    if (currentNode == nullptr) return false;
    if (!currentNode->data.isCompleted && currentNode->data.sessionID != excludedSessionId) {
        if (startHour < currentNode->data.endHour && currentNode->data.startHour < endHour) return true;
    }
    return hasTreeTimeOverlap(currentNode->left, startHour, endHour, excludedSessionId) ||
           hasTreeTimeOverlap(currentNode->right, startHour, endHour, excludedSessionId);
}

int countOpenSessions(Node* currentNode) {
    if (currentNode == nullptr) return 0;
    int isOpen = (!currentNode->data.isCompleted && currentNode->data.endHour > currentConferenceHour) ? 1 : 0;
    return isOpen + countOpenSessions(currentNode->left) + countOpenSessions(currentNode->right);
}

void showSessionsForBooking(Node* currentNode) {
    if (currentNode == nullptr) return;
    showSessionsForBooking(currentNode->left);
    if (!currentNode->data.isCompleted && currentNode->data.endHour > currentConferenceHour) {
        int availableSeats = currentNode->data.maxSeats - currentNode->data.enrolledCount;
        cout << "  [ID: " << currentNode->data.sessionID << "] " << currentNode->data.title
             << " | Speaker: " << currentNode->data.speaker
             << " | Free Seats: " << availableSeats << " / " << currentNode->data.maxSeats
             << " | From: " << formatHour(currentNode->data.startHour)
             << " To: " << formatHour(currentNode->data.endHour);
        if (availableSeats == 0) {
            if (bookings.countCheckedIn(currentNode->data.sessionID) >= currentNode->data.maxSeats) {
                cout << " (FULL - Waiting Queue Closed)";
            } else {
                cout << " (FULL - Waiting Queue Open)";
            }
        }
        cout << "\n";
    }
    showSessionsForBooking(currentNode->right);
}

void autoCompleteEndedSessions(Node* currentNode) {
    if (currentNode == nullptr) return;
    autoCompleteEndedSessions(currentNode->left);
    if (!currentNode->data.isCompleted && currentNode->data.endHour <= currentConferenceHour) {
        Session completedSessionCopy;
        if (schedule.markCompleted(currentNode->data.sessionID, completedSessionCopy)) {
            currentNode->data.isCompleted = true;
            completedStack.push(completedSessionCopy);
            cout << "-> Time's up! Session " << currentNode->data.sessionID
                 << " (" << currentNode->data.title << ") finished and moved to Stack!\n";
        }
    }
    autoCompleteEndedSessions(currentNode->right);
}


void sessionsMenu() {
    int subMenuChoice = -1;
    while (subMenuChoice != 0) {
        cout << "\n--- [1] Sessions Management (Time: " << formatHour(currentConferenceHour) << ") ---\n"
             << " 1. Add New Session\n"
             << " 2. View All Sessions (LinkedList)\n"
             << " 3. View Available Sessions Only\n"
             << " 4. View Sorted by ID (In-Order BST)\n"
             << " 5. View Pre-Order (BST)\n"
             << " 6. View Post-Order (BST)\n"
             << " 7. Search Session by ID (BST)\n"
             << " 8. Update Session Details\n"
             << " 9. Delete Session by ID\n"
             << "10. Sort Schedule (Bubble Sort)\n"
             << "11. Show Min, Max & Total Count (BST)\n"
             << " 0. Back to Main Menu\n";
        subMenuChoice = readInt("Choice: ");
        cout << "\n";

        if (subMenuChoice == 1) {
            Session newSession;
            newSession.sessionID = readInt("Enter Session ID: ");
            if (schedule.exists(newSession.sessionID)) { cout << "Error: Duplicate Session ID!\n"; continue; }
            newSession.title = readLine("Enter Title: ");
            newSession.speaker = readLine("Enter Speaker Name: ");

            int startHour = getLatestEndHour(sessionTree.root, currentConferenceHour);
            int endHour = startHour + 2;
            cout << "Suggested Next Slot -> From: " << formatHour(startHour) << " To: " << formatHour(endHour) << "\n";
            if (readInt("Use suggested slot? (1 = Yes, 2 = Enter Custom Time): ") == 2) {
                startHour = normalizeHour(readInt("Enter Start Hour (e.g. 10, 12, 2, 4): "));
                endHour = normalizeHour(readInt("Enter End Hour   (e.g. 12, 2, 4, 6): "));
            }
            if (startHour < currentConferenceHour || startHour >= endHour || endHour > 23 ||
                hasTreeTimeOverlap(sessionTree.root, startHour, endHour, -1)) {
                cout << "Error: Invalid time or conflict with another session!\n"; continue;
            }

            newSession.startHour = startHour;
            newSession.endHour = endHour;
            newSession.timeSlot = formatTimeSlot(startHour, endHour);
            newSession.maxSeats = readInt("Enter Max Seats: ");
            if (newSession.maxSeats <= 0) { cout << "Error: Max seats must be > 0.\n"; continue; }

            schedule.pushBack(newSession);
            sessionTree.insert(newSession);
            cout << "Session added! From: " << formatHour(startHour) << " To: " << formatHour(endHour) << "\n";
        }
        else if (subMenuChoice == 2) schedule.print();
        else if (subMenuChoice == 3) schedule.printAvailable();
        else if (subMenuChoice == 4) {
            if (sessionTree.isEmpty()) cout << "BST is empty.\n";
            else { sessionTree.inOrderPrint(sessionTree.root); cout << "Total: " << sessionTree.getSize() << "\n"; }
        }
        else if (subMenuChoice == 5) {
            if (sessionTree.isEmpty()) cout << "BST is empty.\n";
            else { sessionTree.preOrderPrint(sessionTree.root); cout << "Total: " << sessionTree.getSize() << "\n"; }
        }
        else if (subMenuChoice == 6) {
            if (sessionTree.isEmpty()) cout << "BST is empty.\n";
            else { sessionTree.postOrderPrint(sessionTree.root); cout << "Total: " << sessionTree.getSize() << "\n"; }
        }
        else if (subMenuChoice == 7) {
            Node* foundBstNode = sessionTree.search(readInt("Enter Session ID to search: "));
            if (foundBstNode == nullptr) cout << "Session not found.\n";
            else foundBstNode->data.printInfo();
        }
        else if (subMenuChoice == 8) {
            int targetSessionId = readInt("Enter Session ID to update: ");
            Session* existingSession = schedule.search(targetSessionId);
            if (existingSession == nullptr) { cout << "Session not found.\n"; continue; }
            string updatedTitle = readLine("New Title: ");
            string updatedSpeaker = readLine("New Speaker: ");
            int updatedStartHour = normalizeHour(readInt("New Start Hour: "));
            int updatedEndHour = normalizeHour(readInt("New End Hour: "));

            if (updatedStartHour < currentConferenceHour || updatedStartHour >= updatedEndHour || updatedEndHour > 23 ||
                hasTreeTimeOverlap(sessionTree.root, updatedStartHour, updatedEndHour, targetSessionId)) {
                cout << "Error: Invalid time or conflict!\n"; continue;
            }
            string updatedTimeSlot = formatTimeSlot(updatedStartHour, updatedEndHour);
            int updatedMaxSeats = readInt("New Max Seats: ");
           if (updatedMaxSeats <= 0 || updatedMaxSeats < existingSession->enrolledCount) {
                cout << "Error: Invalid max seats!\n"; continue;
            }
            if (schedule.updateSession(targetSessionId, updatedTitle, updatedSpeaker, updatedTimeSlot, updatedMaxSeats)) {
                existingSession->startHour = updatedStartHour;
                existingSession->endHour = updatedEndHour;
                Node* matchingBstNode = sessionTree.search(targetSessionId);
                if (matchingBstNode != nullptr) {
                    matchingBstNode->data.title = updatedTitle;
                    matchingBstNode->data.speaker = updatedSpeaker;
                    matchingBstNode->data.timeSlot = updatedTimeSlot;
                    matchingBstNode->data.startHour = updatedStartHour;
                    matchingBstNode->data.endHour = updatedEndHour;
                    matchingBstNode->data.maxSeats = updatedMaxSeats;
                }
                cout << "Session updated!\n";
            } else {
                cout << "Error: Failed to update session!\n";
            }
        }
        else if (subMenuChoice == 9) {
            int deleteSessionId = readInt("Enter Session ID to delete: ");
            if (schedule.removeByID(deleteSessionId)) {
                sessionTree.remove(deleteSessionId);
                bookings.removeBookingsBySession(deleteSessionId);

                int queueSize = waitingQueue.size();
                for (int i = 0; i < queueSize; i++) {
                    Attendee queuedAttendee = waitingQueue.dequeue();
                    if (queuedAttendee.requestedSessionID != deleteSessionId) {
                        waitingQueue.enqueue(queuedAttendee);
                    }
                }

                Stack tempStack(completedStack.capacity);
                while (!completedStack.isEmpty()) {
                    Session s = completedStack.pop();
                    if (s.sessionID != deleteSessionId) {
                        tempStack.push(s);
                    }
                }
                while (!tempStack.isEmpty()) {
                    completedStack.push(tempStack.pop());
                }

                cout << "Session deleted!\n";
            } else cout << "Session not found.\n";
        }
        else if (subMenuChoice == 10) {
            if (schedule.empty()) cout << "Schedule is empty.\n";
            else { schedule.bubbleSort(); schedule.print(); }
        }
        else if (subMenuChoice == 11) {
            if (sessionTree.isEmpty()) cout << "BST is empty.\n";
            else {
                cout << "Total Sessions : " << sessionTree.getSize() << "\n"
                     << "Min Session ID : " << sessionTree.getMin()->data.sessionID << "\n"
                     << "Max Session ID : " << sessionTree.getMax()->data.sessionID << "\n";
            }
  
        }
        else if (subMenuChoice != 0){ cout << "Invalid choice!\n";}
    }
   
}




void bookingMenu() {
    int subMenuChoice = -1;
    while (subMenuChoice != 0) {
        cout << "\n--- [2] Booking & Check-In (Time: " << formatHour(currentConferenceHour) << ") ---\n"
             << " 1. Book Seat for Attendee\n"
             << " 2. Enter Session / Check-In (by Attendee ID)\n"
             << " 3. View All Confirmed Bookings\n"
             << " 4. Cancel Booking (Auto-Books Next in Queue)\n"
             << " 0. Back to Main Menu\n";
        subMenuChoice = readInt("Choice: ");
        cout << "\n";

        if (subMenuChoice == 1) {
            if (countOpenSessions(sessionTree.root) == 0) { cout << "No open sessions available!\n"; continue; }
            cout << "--- Available Sessions to Book ---\n";
            showSessionsForBooking(sessionTree.root);
            cout << "----------------------------------\n";

            int selectedSessionId = readInt("Enter Session ID to book: ");
            Session* selectedSession = schedule.search(selectedSessionId);
            if (selectedSession == nullptr || selectedSession->isCompleted || selectedSession->endHour <= currentConferenceHour) {
                cout << "Error: Session not found or already ended!\n"; continue;
            }
            string attendeeName = readLine("Enter Attendee Name: ");
            if (attendeeName == "" || bookings.isAlreadyBooked(attendeeName, selectedSessionId) ||
                bookings.hasTimeConflict(attendeeName, selectedSession->startHour, selectedSession->endHour)) {
                cout << "Error: Invalid name, already booked, or time conflict!\n"; continue;
            }

            bool isAlreadyInQueue = false;
            int queueSize = waitingQueue.size();
            for (int i = 0; i < queueSize; i++) {
                Attendee queuedAttendee = waitingQueue.dequeue();
                if (queuedAttendee.name == attendeeName && queuedAttendee.requestedSessionID == selectedSessionId) isAlreadyInQueue = true;
                waitingQueue.enqueue(queuedAttendee);
            }
            if (isAlreadyInQueue) { cout << "Error: Already in Waiting Queue!\n"; continue; }

           Attendee newAttendee(bookings.generateAttendeeID(), attendeeName, selectedSessionId, false, selectedSession->startHour, selectedSession->endHour, selectedSession->title, selectedSession->speaker);
            int enrollResult = schedule.enroll(selectedSessionId);
            if (enrollResult == 0) {
                newAttendee.isBooked = true;
                bookings.saveBooking(newAttendee);
                Node* matchingBstNode = sessionTree.search(selectedSessionId);
                if (matchingBstNode != nullptr) matchingBstNode->data.enrolledCount++;
                cout << "Booked! ID: " << newAttendee.id << " | " << newAttendee.name << " | " << selectedSession->title
                     << " | From: " << formatHour(selectedSession->startHour) << " To: " << formatHour(selectedSession->endHour) << "\n";
            } else if (enrollResult == 3) {
                if (bookings.countCheckedIn(selectedSessionId) >= selectedSession->maxSeats) {
                    cout << "Session '" << selectedSession->title << "' is FULL and all attendees have already checked in! Waiting Queue is closed.\n";
                } else {
                    cout << "Session '" << selectedSession->title << "' is FULL!\n";
                    if (readInt("Add to Waiting Queue? (1 = Yes, 0 = No): ") == 1) {
                        if (!waitingQueue.isFull()) {
                            waitingQueue.enqueue(newAttendee);
                            cout << "Added to Waiting Queue -> ID: " << newAttendee.id << "\n";
                        } else {
                            cout << "Waiting Queue is FULL!\n";
                        }
                    }
                }
            }
        }
        else if (subMenuChoice == 2) {
            if (bookings.bookedCount == 0) { cout << "No bookings yet!\n"; continue; }
            int sessionId = readInt("Enter Session ID: ");
            Session* selectedSession = schedule.search(sessionId);
            if (selectedSession == nullptr || selectedSession->isCompleted) { cout << "Error: Invalid or completed session.\n"; continue; }
            int attendeeId = readInt("Enter Attendee ID: ");
            bookings.enterSession(attendeeId, sessionId);

            if (bookings.countCheckedIn(sessionId) >= selectedSession->maxSeats) {
                int queueSize = waitingQueue.size();
                for (int i = 0; i < queueSize; i++) {
                    Attendee queuedAttendee = waitingQueue.dequeue();
                    if (queuedAttendee.requestedSessionID == sessionId) {
                        cout << "-> Notice: " << queuedAttendee.name << " (ID: " << queuedAttendee.id
                             << ") was removed from Waiting Queue (all seats are now checked in!).\n";
                    } else {
                        waitingQueue.enqueue(queuedAttendee);
                    }
                }
            }
        }
        else if (subMenuChoice == 3) bookings.displayBookings();
        else if (subMenuChoice == 4) {
            int sessionId = readInt("Enter Session ID: ");
            int attendeeId = readInt("Enter Attendee ID to cancel: ");
            if (bookings.hasAttendeeEntered(attendeeId, sessionId)) {
                cout << "Error: Cannot cancel! Attendee has already entered the session.\n"; continue;
            }
            if (!bookings.deleteBooking(attendeeId, sessionId)) { cout << "Error: Booking not found.\n"; continue; }
            if (schedule.cancelEnrollment(sessionId)) {
                Node* matchingBstNode = sessionTree.search(sessionId);
                if (matchingBstNode != nullptr) matchingBstNode->data.enrolledCount--;
                cout << "Booking canceled!\n";
                int queueSize = waitingQueue.size();
                bool seatAssigned = false;
                for (int i = 0; i < queueSize; i++) {
                    Attendee nextInQueue = waitingQueue.dequeue();
                    if (!seatAssigned && nextInQueue.requestedSessionID == sessionId && schedule.enroll(sessionId) == 0) {
                        nextInQueue.isBooked = true;
                        bookings.saveBooking(nextInQueue);
                        if (matchingBstNode != nullptr) matchingBstNode->data.enrolledCount++;
                        cout << "Auto-Booked from Queue -> " << nextInQueue.name << " (ID: " << nextInQueue.id << ")\n";
                        seatAssigned = true;
                    } else waitingQueue.enqueue(nextInQueue);
                }
            }
            
        }
        else if (subMenuChoice != 0){ cout << "Invalid choice!\n";}
    }
}




void queueMenu() {
    int subMenuChoice = -1;
    while (subMenuChoice != 0) {
        cout << "\n--- [3] Waiting List (Queue) ---\n"
             << " 1. View Waiting Queue & Count\n"
             << " 2. Peek Next Waiting (Front)\n"
             << " 3. Dequeue Next Waiting Manually\n"
             << " 4. Set Queue Max Capacity\n"
             << " 0. Back to Main Menu\n";
        subMenuChoice = readInt("Choice: ");
        cout << "\n";

        if (subMenuChoice == 1) { cout << "Total Waiting: " << waitingQueue.size() << "\n"; waitingQueue.display(); }
        else if (subMenuChoice == 2) {
        if (waitingQueue.isEmpty()) cout << "Queue is empty.\n";
        else {
            cout << "Next -> ";
            waitingQueue.front().printInfo();
        }
    }
        else if (subMenuChoice == 3) {
            if (waitingQueue.isEmpty()) cout << "Queue is empty.\n";
            else { Attendee r = waitingQueue.dequeue(); cout << "Dequeued -> ID: " << r.id << " | Name: " << r.name << "\n"; }
        }
        else if (subMenuChoice == 4) {
            waitingQueue.setCapacity(readInt("New max capacity for Waiting Queue: "));
            cout << "Updated Queue Max: " << waitingQueue.capacity << "\n";
        }
        else if (subMenuChoice != 0){ cout << "Invalid choice!\n";}
    }
}




void stackMenu() {
    int subMenuChoice = -1;
    while (subMenuChoice != 0) {
        cout << "\n--- [4] Completed Sessions (Stack) ---\n"
             << " 1. Mark Session as Completed Manually (Push)\n"
             << " 2. View Completed Sessions & Count\n"
             << " 3. Peek Most Recent Completed (Top)\n"
             << " 4. Undo Last Completed Session (Pop)\n"
             << " 5. Set Stack Max Capacity\n"
             << " 0. Back to Main Menu\n";
        subMenuChoice = readInt("Choice: ");
        cout << "\n";

        if (subMenuChoice == 1) {
            int sessionId = readInt("Enter Session ID to complete: ");
            Session completedCopy;
            if (schedule.markCompleted(sessionId, completedCopy)) {
                Node* matchingBstNode = sessionTree.search(sessionId);
                if (matchingBstNode != nullptr) matchingBstNode->data.isCompleted = true;
                completedStack.push(completedCopy);
                cout << "Session " << sessionId << " completed and pushed to Stack!\n";
            } else cout << "Failed (Not found or already completed).\n";
        }
        else if (subMenuChoice == 2) { cout << "Total Completed: " << completedStack.size() << "\n"; completedStack.display(); }
        else if (subMenuChoice == 3) {
            if (completedStack.isEmpty()) cout << "Stack is empty.\n";
            else completedStack.peek().printInfo();
        }
        else if (subMenuChoice == 4) {
            if (completedStack.isEmpty()) cout << "Stack is empty.\n";
            else {
                Session lastSession = completedStack.pop();
                Session* s = schedule.search(lastSession.sessionID);
                if (s != nullptr) s->isCompleted = false;
                Node* b = sessionTree.search(lastSession.sessionID);
                if (b != nullptr) b->data.isCompleted = false;
                cout << "Undo successful! Session " << lastSession.sessionID << " is Active again.\n";
            }
        }
        else if (subMenuChoice == 5) {
            completedStack.setCapacity(readInt("New max capacity for Completed Stack: "));
            cout << "Updated Stack Max: " << completedStack.capacity << "\n";
        }
        else if (subMenuChoice != 0){ cout << "Invalid choice!\n";}
    }
}




int main() {
    int mainMenuChoice = -1;
    while (mainMenuChoice != 0) {
        cout << "\n========================================\n"
             << "      CONFERENCE SESSION MANAGER\n"
             << "   Current Conference Time: " << formatHour(currentConferenceHour) << "\n"
             << "========================================\n"
             << " 1. Sessions Management (LinkedList & BST)\n"
             << " 2. Booking & Check-In\n"
             << " 3. Waiting List (Queue)\n"
             << " 4. Completed Sessions (Stack)\n"
             << " 5. Advance Conference Time (+2 Hours)\n"
             << " 0. Exit\n"
             << "========================================\n";
        mainMenuChoice = readInt("Select section (0-5): ");
        cout << "\n";

        if (mainMenuChoice == 1) sessionsMenu();
        else if (mainMenuChoice == 2) bookingMenu();
        else if (mainMenuChoice == 3) queueMenu();
        else if (mainMenuChoice == 4) stackMenu();
        else if (mainMenuChoice == 5) {
            if (currentConferenceHour >= 22) cout << "Conference day has ended (10:00 PM)!\n";
            else {
                currentConferenceHour += 2;
                cout << "Conference Time advanced to: " << formatHour(currentConferenceHour) << "\n";
                autoCompleteEndedSessions(sessionTree.root);
            }
        }
        else if (mainMenuChoice == 0) cout << "Goodbye!\n";
        else cout << "Invalid choice! Select 0-5.\n";
    }
    return 0;
}