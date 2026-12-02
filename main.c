/*
 * Railway Passenger Record Management System
 * Concepts : Linked List (confirmed passengers), Queue (waiting list), Sorting
 * Language : C
 *
 * Rules:
 *  - Train me sirf MAX_SEATS seats hain.
 *  - Seat available ho to passenger CONFIRMED list (linked list) me jata hai.
 *  - Seat full ho to passenger WAITING queue (FIFO) me jata hai.
 *  - Ticket cancel hone par waiting queue ka pehla passenger confirm ho jata hai.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SEATS 5

typedef struct Passenger {
    int pnr;
    char name[50];
    int age;
    int seat;                 /* 0 = waiting */
    struct Passenger *next;
} Passenger;

Passenger *head = NULL;                 /* confirmed passengers (linked list) */
Passenger *front = NULL, *rear = NULL;  /* waiting list (queue) */
int confirmedCount = 0;
int nextPNR = 1001;
int seatTaken[MAX_SEATS + 1] = {0};     /* index 1..MAX_SEATS */

/* ---------- helper functions ---------- */

Passenger *createNode(int pnr, const char *name, int age, int seat) {
    Passenger *p = (Passenger *)malloc(sizeof(Passenger));
    if (p == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    p->pnr = pnr;
    strcpy(p->name, name);
    p->age = age;
    p->seat = seat;
    p->next = NULL;
    return p;
}

int getFreeSeat(void) {
    int i;
    for (i = 1; i <= MAX_SEATS; i++)
        if (!seatTaken[i]) return i;
    return 0;
}

/* Linked list: insert at end */
void insertConfirmed(Passenger *p) {
    if (head == NULL) {
        head = p;
    } else {
        Passenger *temp = head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = p;
    }
    seatTaken[p->seat] = 1;
    confirmedCount++;
}

/* Queue: enqueue at rear */
void enqueue(Passenger *p) {
    if (rear == NULL) {
        front = rear = p;
    } else {
        rear->next = p;
        rear = p;
    }
}

/* Queue: dequeue from front */
Passenger *dequeue(void) {
    Passenger *p;
    if (front == NULL) return NULL;
    p = front;
    front = front->next;
    if (front == NULL) rear = NULL;
    p->next = NULL;
    return p;
}

/* ---------- main features ---------- */

void bookTicket(void) {
    char name[50];
    int age, seat;

    printf("Passenger name : ");
    scanf(" %49[^\n]", name);
    printf("Age            : ");
    scanf("%d", &age);

    seat = getFreeSeat();
    if (seat != 0) {
        Passenger *p = createNode(nextPNR++, name, age, seat);
        insertConfirmed(p);
        printf("\nTicket CONFIRMED! PNR: %d, Seat No: %d\n", p->pnr, p->seat);
    } else {
        Passenger *p = createNode(nextPNR++, name, age, 0);
        enqueue(p);
        printf("\nTrain FULL. Added to WAITING list. PNR: %d\n", p->pnr);
    }
}

void cancelTicket(void) {
    int pnr;
    Passenger *curr, *prev = NULL;

    printf("Enter PNR to cancel: ");
    scanf("%d", &pnr);

    /* 1) confirmed list me dhundo */
    curr = head;
    while (curr != NULL && curr->pnr != pnr) {
        prev = curr;
        curr = curr->next;
    }

    if (curr != NULL) {
        int freedSeat = curr->seat;
        if (prev == NULL) head = curr->next;
        else prev->next = curr->next;
        seatTaken[freedSeat] = 0;
        confirmedCount--;
        printf("Ticket %d (%s) cancelled.\n", curr->pnr, curr->name);
        free(curr);

        /* waiting list se pehle passenger ko confirm karo */
        Passenger *w = dequeue();
        if (w != NULL) {
            w->seat = getFreeSeat();
            insertConfirmed(w);
            printf("Waiting passenger %s (PNR %d) is now CONFIRMED, Seat %d.\n",
                   w->name, w->pnr, w->seat);
        }
        return;
    }

    /* 2) waiting queue me dhundo */
    curr = front;
    prev = NULL;
    while (curr != NULL && curr->pnr != pnr) {
        prev = curr;
        curr = curr->next;
    }
    if (curr != NULL) {
        if (prev == NULL) front = curr->next;
        else prev->next = curr->next;
        if (curr == rear) rear = prev;
        printf("Waiting ticket %d (%s) cancelled.\n", curr->pnr, curr->name);
        free(curr);
        return;
    }

    printf("PNR %d not found.\n", pnr);
}

void searchPassenger(void) {
    int pnr;
    Passenger *temp;

    printf("Enter PNR to search: ");
    scanf("%d", &pnr);

    for (temp = head; temp != NULL; temp = temp->next) {
        if (temp->pnr == pnr) {
            printf("\nFound (CONFIRMED)\nPNR: %d | Name: %s | Age: %d | Seat: %d\n",
                   temp->pnr, temp->name, temp->age, temp->seat);
            return;
        }
    }
    for (temp = front; temp != NULL; temp = temp->next) {
        if (temp->pnr == pnr) {
            printf("\nFound (WAITING)\nPNR: %d | Name: %s | Age: %d\n",
                   temp->pnr, temp->name, temp->age);
            return;
        }
    }
    printf("PNR %d not found.\n", pnr);
}

void displayConfirmed(void) {
    Passenger *temp = head;
    if (temp == NULL) {
        printf("\nNo confirmed passengers.\n");
        return;
    }
    printf("\n--- CONFIRMED PASSENGERS (%d/%d seats) ---\n", confirmedCount, MAX_SEATS);
    printf("%-6s %-20s %-5s %-5s\n", "PNR", "Name", "Age", "Seat");
    while (temp != NULL) {
        printf("%-6d %-20s %-5d %-5d\n", temp->pnr, temp->name, temp->age, temp->seat);
        temp = temp->next;
    }
}

void displayWaiting(void) {
    Passenger *temp = front;
    int pos = 1;
    if (temp == NULL) {
        printf("\nWaiting list is empty.\n");
        return;
    }
    printf("\n--- WAITING LIST (FIFO) ---\n");
    printf("%-4s %-6s %-20s %-5s\n", "No.", "PNR", "Name", "Age");
    while (temp != NULL) {
        printf("%-4d %-6d %-20s %-5d\n", pos++, temp->pnr, temp->name, temp->age);
        temp = temp->next;
    }
}

/* ---------- sorting (bubble sort on linked list) ---------- */

/* node ka data swap karte hain, links nahi (simple approach) */
void swapData(Passenger *a, Passenger *b) {
    int t;
    char tmp[50];

    t = a->pnr;  a->pnr = b->pnr;   b->pnr = t;
    t = a->age;  a->age = b->age;   b->age = t;
    t = a->seat; a->seat = b->seat; b->seat = t;
    strcpy(tmp, a->name);
    strcpy(a->name, b->name);
    strcpy(b->name, tmp);
}

/* choice 1 = name (A-Z), 2 = age (low to high), 3 = PNR */
void sortPassengers(void) {
    int choice, swapped;
    Passenger *p, *last = NULL;

    if (head == NULL || head->next == NULL) {
        printf("Not enough passengers to sort.\n");
        return;
    }

    printf("Sort by: 1.Name  2.Age  3.PNR : ");
    scanf("%d", &choice);

    do {
        swapped = 0;
        for (p = head; p->next != last; p = p->next) {
            int needSwap = 0;
            if (choice == 1 && strcmp(p->name, p->next->name) > 0) needSwap = 1;
            else if (choice == 2 && p->age > p->next->age) needSwap = 1;
            else if (choice == 3 && p->pnr > p->next->pnr) needSwap = 1;

            if (needSwap) {
                swapData(p, p->next);
                swapped = 1;
            }
        }
        last = p;
    } while (swapped);

    printf("Sorted successfully!\n");
    displayConfirmed();
}

/* ---------- main ---------- */

void freeAll(void) {
    Passenger *t;
    while (head) { t = head; head = head->next; free(t); }
    while (front) { t = front; front = front->next; free(t); }
}

int main(void) {
    int choice;

    do {
        printf("\n===== RAILWAY PASSENGER RECORD MANAGEMENT =====\n");
        printf("1. Book Ticket\n");
        printf("2. Cancel Ticket\n");
        printf("3. Search Passenger (by PNR)\n");
        printf("4. Display Confirmed Passengers\n");
        printf("5. Display Waiting List\n");
        printf("6. Sort Confirmed Passengers\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');   /* galat input clear karo */
            choice = -1;
        }

        switch (choice) {
            case 1: bookTicket();         break;
            case 2: cancelTicket();       break;
            case 3: searchPassenger();    break;
            case 4: displayConfirmed();   break;
            case 5: displayWaiting();     break;
            case 6: sortPassengers();     break;
            case 0: printf("Thank you!\n"); break;
            default: printf("Invalid choice, try again.\n");
        }
    } while (choice != 0);

    freeAll();
    return 0;
}