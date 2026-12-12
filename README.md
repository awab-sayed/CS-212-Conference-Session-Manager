# Conference Session Manager (Idea #99)
**Course:** CS212 — Data Structures  
**Institution:** Faculty of Information Technology, Misr University for Science and Technology (MUST)  
**Practical Section Schedule:** Sunday, 9:00 AM – 11:00 AM  
**Registered CRNs:** 7237 & 7233  

## Overview
A menu-driven C++ console application for managing conference sessions, attendee bookings, hall check-ins, waitlists, and completed session archives using manually implemented data structures (`Linked List`, `BST`, `Queue`, `Stack`) and `Bubble Sort`.

## Repository Structure
```text
CS212_Conference_Session_Manager/
├── README.md
├── Source_Code/
│   ├── main.cpp
│   ├── Session.h
│   ├── linkedlist.h
│   ├── BST.h
│   ├── Queue.h
│   ├── Stack.h
│   └── Booking.h
├── Report/
│   └── CS212_Project_Report.pdf
├── Screenshots/
│   ├── Main_Menu_And_Input_Validation.png
│   ├── Empty_Waiting_Queue.png
│   ├── Empty_Completed_Stack.png
│   ├── Add_Sessions.png
│   ├── Duplicate_Session_ID.png
│   ├── BST_InOrder_Traversal.png
│   ├── BST_PreOrder_Traversal.png
│   ├── BST_PostOrder_Traversal.png
│   ├── BST_Min_Max_Count.png
│   ├── Bubble_Sort_Schedule.png
│   ├── Update_And_Search_BST.png
│   ├── Delete_And_View_All_Sessions.png
│   ├── Book_And_CheckIn.png
│   ├── Book_Queue_And_Cancel.png
│   ├── CheckIn_And_Closed_Queue.png
│   ├── Advance_Time_And_Stack.png
│   
│   
└── Tests/
    └── test_cases.txt
## How to Setup, Compile & Run
1. **Setup:** Download or clone the repository and open a terminal inside the `Source_Code/` folder:
   ```bash
   cd Source_Code
   ```
2. **Compile:** Build the program using `g++` (C++11 or later):
   ```bash
   g++ -std=c++11 main.cpp -o main
   ```
3. **Run:**
   * **Windows (CMD):** `main.exe`
   * **Windows (PowerShell):** `.\main.exe`
   * **Linux / macOS:** `./main`

## Main Functionality Usage
* **1. Session Management:** Add, update, delete, display, or sort sessions (`Linked List` & `Bubble Sort`), and search by ID or traverse the tree (`BST`).
* **2. Booking & Check-In:** Reserve seats, record hall check-ins, or cancel bookings (automatically promotes the first waiting attendee from the FIFO `Queue`).
* **3. Waiting Queue:** View attendees waiting for full sessions.
* **4. Completed Sessions Stack:** View the latest finished session or run `Undo` to reopen it (LIFO `Stack`).
* **5. Time Simulation:** Advance conference time (`+2 Hours`) to automatically close ended sessions and push them onto the `Stack`.
## Design Justification & Limitations

- **Why These Structures & Bubble Sort:** `BST` provides fast ID-based lookup and ordered traversals (`In-Order`, `Pre-Order`, `Post-Order`), `Linked List` supports dynamic session schedule updates with `Bubble Sort` on smaller session lists, `Queue` (FIFO) preserves fair waitlist order with automatic promotion on cancellation, and `Stack` (LIFO) tracks completed sessions and enables `Undo`.
- **Limitations:** Session and booking data reside in memory during runtime without persistent file/database storage, and time progression is simulated in discrete `+2 Hours` steps rather than real-time clocks.-
- ## Limitations

- **In-Memory Storage Only:** All sessions, bookings, waiting lists, and completed session records are stored in memory during runtime without persistent file or database storage, so data resets when the program exits.
- **Discrete Time Simulation:** Conference time advances in fixed `+2 Hours` steps rather than real-time system clock tracking.
- **Unbalanced BST Skew Risk:** Inserting session IDs in strictly sorted order can degrade BST search/insertion from $O(\log n)$ average time to $O(n)$ in the worst case.
-  
## Team Members & Contributions
| # | Member Name | University ID | CRN | Role & Contribution |
| :-: | :--- | :--- | :-: | :--- |
| 1 | **Awab Sayed Ibrahim Mahmoud Mohamed** | 200082151 | 7237 | `Session.h` & `BST.h` (Session data model, Binary Search Tree implementation, recursive traversals, Min/Max lookup, time-overlap validation), and GitHub repository setup. |
| 2 | **Mohamed Ayman Kadryi Nabeh Abdelaal** | 200068994 | 7237 | `main.cpp` integration (cross-structure sync, auto-promotion, `+2 Hours` time simulation), `test_cases.txt`, and Project Report compilation. |
| 3 | **Youssef Hany Alam Al-Din Hussein Khalil** | 200081748 | 7237 | `Queue.h` (Manual FIFO Waiting Queue implementation, `enqueue`/`dequeue`/`front` operations, and capacity handling). |
| 4 | **Omar Adel Abdelrazek Amin Mohamed** | 200069071 | 7233 | `linkedlist.h` (Singly Linked List schedule, seat enrollment validation, and in-place Bubble Sort). |
| 5 | **Tarek Mohamed Ramadan ElSayed** | 200072169 | 7233 | `Booking.h` (Booking & check-in validation rules), test cases execution (`TC-01`–`TC-09`), and capturing screenshots. |
| 6 | **Mohamed Ali Mohamed Ali Alshafai** | 200069225 | 7233 | `Stack.h` (Manual LIFO Completed Sessions Stack implementation, `push`/`pop`/`peek` operations, and Undo support). |
