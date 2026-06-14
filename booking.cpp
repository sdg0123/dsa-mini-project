#include <iostream>
#include <string>
#include <stack>
#include <queue>
#include <iomanip>

using namespace std;

struct Movie {
    int id;
    string name;
    int seats;
};

Movie movies[5] = {
    {101, "Avengers", 50},
    {102, "Batman", 40},
    {103, "Inception", 30},
    {104, "Joker", 25},
    {105, "Interstellar", 35}
};

stack<int> bookingHistory;
queue<string> bookingQueue;

// Display Movies
void displayMovies() {
    cout << "\nAvailable Movies:\n\n";

    cout << left
         << setw(10) << "ID"
         << setw(20) << "Movie"
         << setw(10) << "Seats" << endl;

    cout << "----------------------------------------\n";

    for (int i = 0; i < 5; i++) {
        cout << left
             << setw(10) << movies[i].id
             << setw(20) << movies[i].name
             << setw(10) << movies[i].seats
             << endl;
    }
}

// Linear Search
int linearSearch(int id) {
    for (int i = 0; i < 5; i++) {
        if (movies[i].id == id)
            return i;
    }
    return -1;
}

// Bubble Sort
void bubbleSort() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4 - i; j++) {
            if (movies[j].id > movies[j + 1].id) {
                Movie temp = movies[j];
                movies[j] = movies[j + 1];
                movies[j + 1] = temp;
            }
        }
    }
}

// Binary Search
int binarySearch(int id) {
    int low = 0;
    int high = 4;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (movies[mid].id == id) {
            return mid;
        }

        if (movies[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

// Book Ticket
void bookTicket() {
    int id, seats;

    cout << "Enter Movie ID: ";
    cin >> id;

    int index = linearSearch(id);

    if (index == -1) {
        cout << "Movie not found!\n";
        return;
    }

    cout << "Enter Number of Seats: ";
    cin >> seats;

    if (seats <= 0) {
        cout << "Invalid seat count!\n";
        return;
    }

    if (movies[index].seats >= seats) {
        movies[index].seats -= seats;

        bookingHistory.push(id);
        bookingQueue.push(movies[index].name);

        cout << "Booking Successful!\n";
    } else {
        cout << "Not enough seats available!\n";
    }
}

// Undo Booking
void undoBooking() {
    if (bookingHistory.empty()) {
        cout << "No booking to undo.\n";
        return;
    }

    int lastMovie = bookingHistory.top();
    bookingHistory.pop();

    int index = linearSearch(lastMovie);

    if (index != -1) {
        movies[index].seats += 1;
    }

    cout << "Last booking undone.\n";
}

// Show Queue
void showQueue() {
    if (bookingQueue.empty()) {
        cout << "Booking queue is empty.\n";
        return;
    }

    queue<string> temp = bookingQueue;

    cout << "\nBooking Queue:\n";

    while (!temp.empty()) {
        cout << temp.front() << endl;
        temp.pop();
    }
}

int main() {
    int choice;

    do {
        cout << "\n\n===== MOVIE BOOKING SYSTEM =====\n";
        cout << "1. Display Movies\n";
        cout << "2. Book Ticket\n";
        cout << "3. Search Movie (Linear Search)\n";
        cout << "4. Search Movie (Binary Search)\n";
        cout << "5. Sort Movies (Bubble Sort)\n";
        cout << "6. Undo Last Booking\n";
        cout << "7. Show Booking Queue\n";
        cout << "8. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            displayMovies();
            break;

        case 2:
            bookTicket();
            break;

        case 3: {
            int id;
            cout << "Enter Movie ID: ";
            cin >> id;

            int index = linearSearch(id);

            if (index != -1)
                cout << "Movie Found: " << movies[index].name << endl;
            else
                cout << "Movie Not Found!\n";

            break;
        }

        case 4: {
            bubbleSort();

            int id;
            cout << "Enter Movie ID: ";
            cin >> id;

            int index = binarySearch(id);

            if (index != -1)
                cout << "Movie Found: " << movies[index].name << endl;
            else
                cout << "Movie Not Found!\n";

            break;
        }

        case 5:
            bubbleSort();
            cout << "Movies Sorted Successfully.\n";
            displayMovies();
            break;

        case 6:
            undoBooking();
            break;

        case 7:
            showQueue();
            break;

        case 8:
            cout << "Thank You!\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}