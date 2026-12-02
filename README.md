# Railway Passenger Record Management System

A simple console project in **C language** that manages railway passenger records.
It is made to show how **Linked List**, **Queue** and **Sorting** work in real life.

---

## About the Project

This program works like a small ticket booking system for one train.
The train has a fixed number of seats (5 by default).

- If a seat is free, the passenger gets a **confirmed ticket**.
- If all seats are full, the passenger goes to the **waiting list**.
- If someone cancels a ticket, the first passenger in the waiting list gets that seat automatically.

---

## Data Structures Used

| Concept | Where it is used |
|---|---|
| **Linked List** | Stores confirmed passengers. Supports insert, search and delete. |
| **Queue (FIFO)** | Stores the waiting list. First to wait is first to get a seat. |
| **Sorting** | Bubble sort on the linked list. Sort by name, age or PNR. |

---

## Features

1. **Book Ticket** - Add a passenger. Gets a seat or goes to the waiting list.
2. **Cancel Ticket** - Cancel by PNR. Works for confirmed and waiting passengers.
3. **Search Passenger** - Find a passenger by PNR number.
4. **Display Confirmed Passengers** - Show all passengers who have seats.
5. **Display Waiting List** - Show the waiting queue in order.
6. **Sort Confirmed Passengers** - Sort by name (A-Z), age (low to high) or PNR.

---

## Passenger Details Stored

- PNR number (created automatically, starts from 1001)
- Name
- Age
- Seat number (0 means the passenger is waiting)

---

## Sample Output

```
===== RAILWAY PASSENGER RECORD MANAGEMENT =====
1. Book Ticket
2. Cancel Ticket
3. Search Passenger (by PNR)
4. Display Confirmed Passengers
5. Display Waiting List
6. Sort Confirmed Passengers
0. Exit
Enter choice: 1
Passenger name : Amit
Age            : 30

Ticket CONFIRMED! PNR: 1001, Seat No: 1
```

---

## How It Works

**Booking**
- The program looks for a free seat.
- Seat found: the passenger is added at the end of the linked list.
- No seat: the passenger is added at the rear of the queue.

**Cancelling**
- The passenger is searched in the linked list first, then in the queue.
- A confirmed passenger is deleted from the list and the seat becomes free.
- The first passenger in the queue (`dequeue`) is moved to the list with that seat.

**Sorting**
- Bubble sort is used on the linked list.
- Only the data of the nodes is swapped, not the links. This keeps the code simple.

---

## Time Complexity

| Operation | Complexity |
|---|---|
| Insert in linked list (at end) | O(n) |
| Search by PNR | O(n) |
| Delete from linked list | O(n) |
| Enqueue / Dequeue | O(1) |
| Bubble sort | O(n^2) |

---

## Limitations

- Only one train with a fixed number of seats.
- Data is not saved. All records are lost when the program closes.
- Search works only by PNR.

## Future Improvements

- Save and load data using file handling.
- Add multiple trains and travel classes (Sleeper, AC).
- Add search by passenger name.
- Add a duplicate passenger check using an ID number.

---

## Files

| File | Description |
|---|---|
| `main.c` | Complete source code of the project |
| `README.md` | Project description (this file) |
