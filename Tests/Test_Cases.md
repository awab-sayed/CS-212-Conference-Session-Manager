# CS212 Project Test Cases – Conference Session Manager (Idea #99)

| Test ID | Category | Test Input / Action | Expected Output | Actual Output | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-01** | Empty State | Run Queue Front and Stack Undo (Pop) while both are empty. | Displays `'Queue is empty.'` and `'Stack is empty.'` without crashing. | Safe empty messages shown (`Total Waiting: 0`, `Total Completed: 0`). | **Pass** |
| **TC-02** | Invalid Input | Type `'abc'` in menu choice; try adding duplicate Session ID `101`. | `readInt()` clears invalid input and re-prompts; duplicate ID rejected. | Handled cleanly without crash (`Invalid input!`, `Error: Duplicate Session ID!`). | **Pass** |
| **TC-03** | Normal CRUD | Add sessions `105`, `101`, `103`; search `101` in BST; update session title to `AI`. | Added to both Linked List & BST; BST search shows updated title. | Both structures stayed synced (`ID: 101 \| Title: AI \| Speaker: DR.Amr`). | **Pass** |
| **TC-04** | Sorting | Run Sort Schedule (Bubble Sort) on unsorted IDs `[105, 101, 103]`. | List sorted in ascending order `[101, 103, 105]`. | Sorted accurately in-place (`101 -> 103 -> 105`). | **Pass** |
| **TC-05** | BST Traversals | Run In-Order, Pre-Order, Post-Order, and Min/Max ID options. | In-Order prints `101, 103, 105`; Pre/Post follow tree order; `Min=101`, `Max=105`. | All traversals and Min/Max IDs verified (`Total: 3`). | **Pass** |
| **TC-06** | Check-In Guard | Book attendee `1001` (`Awab`), record Check-In, then try canceling the booking. | Cancellation blocked because attendee already entered the hall. | Cancellation rejected (`Error: Cannot cancel! Attendee has already entered the session.`). | **Pass** |
| **TC-07** | Queue Promotion | Create single-seat session (`maxSeats=1`), book `mohamed` (`1002`), queue `ahmed` (`1003`), cancel `1002`. | Attendee `1002` canceled; `ahmed` (`1003`) automatically dequeued and booked. | `ahmed` (`1003`) auto-booked from Queue. | **Pass** |
| **TC-08** | Queue Boundary | Check in all booked attendees up to `maxSeats` (`ahmed`, `1003`), then try joining Queue (`tarek`). | Waiting queue closes for that session and rejects new entries. | Queue closed as expected (`FULL and all attendees have already checked in!`). | **Pass** |
| **TC-09** | Stack & Time | Advance time (`+2 Hours`) past session `endHour` (`12:00 PM`), then run Stack Undo (Pop). | Session `105` auto-pushed to `completedStack`; Undo restores active session. | Auto-archive & Undo worked (`Session 105 is Active again`). | **Pass** |
