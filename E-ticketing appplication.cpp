#include <iostream>
#include <fstream>
using namespace std;

// CONSTANTS
const int COACHES = 5;
const int COMPARTMENTS = 5;
const int SEATS_PER_COMP = 6;
const int MAX_ROUTES = 5;

//  GLOBAL ARRAYS
int trainSeats[COACHES][COMPARTMENTS][SEATS_PER_COMP];  // 3D seat map
string routes[MAX_ROUTES] = {
    "Karachi to Lahore",
    "Lahore to Islamabad",
    "Quetta to Karachi",
    "Rawalpindi to Multan",
    "Hyderabad to Peshawar"
};
string timings[3] = {
    "08:00 AM", "02:00 PM", "09:00 PM"
};
int fares[MAX_ROUTES] = {2000, 1800, 2200, 1900, 2100}; // Fare for each route

//  STRUCTS
struct Passenger {
    string name;
    int age;
    string contact;
    string cnic;
};

struct Ticket {
    Passenger passenger;
    string route;
    string timing;
    int coach, compartment, seatNumber;
    int fare;
};

//  FUNCTIONS USED
void clearScreen();
void initializeSeats();
void mainMenu();
void trainBooking();
void displayTrainSeats(int coach);
bool isSeatAvailable(int c, int comp, int s);
void bookSeat(int c, int comp, int s);
void saveTicketToFile(const Ticket &t);
void printTicket(const Ticket &t);
int getValidatedInput(string prompt, int min, int max);

// MAIN FUNCTION
int main() {
    initializeSeats();  // Set all seats as available
    mainMenu();         // Start the system
    return 0;
}

// CLEAR SCREEN FUNCTION (Prints 50 blank lines)
void clearScreen() {
    for (int i = 0; i < 50; i++) cout << endl; // Simulated clear
}

// INITIALIZE SEATS
void initializeSeats() {
    for (int c = 0; c < COACHES; c++) {
        for (int comp = 0; comp < COMPARTMENTS; comp++) {
            for (int s = 0; s < SEATS_PER_COMP; s++) {
                trainSeats[c][comp][s] = 0; // 0 = Available
            }
        }
    }
}

//  INPUT VALIDATION FUNCTION (To Handle wrong inputs by the user)/Error Handling
int getValidatedInput(string prompt, int min, int max) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail() || value < min || value > max) {
            cin.clear(); // clear error state
            cin.ignore(1000, '\n'); // discard bad input
            cout << "Invalid input. Please enter a number between " << min << " and " << max << ".\n";
        } else {
            cin.ignore(1000, '\n'); // discard newline
            return value;
        }
    }
}

//  MAIN MENU FUNCTION
void mainMenu() {
    while (true) {
        cout << "========== PAKISTAN TRAIN E-TICKETING ==========\n";
        cout << "1. Book Train Ticket\n";
        cout << "2. Exit\n";
        int choice = getValidatedInput("Enter your choice (1-2): ", 1, 2);

        if (choice == 1) {
            trainBooking();
        } else {
            cout << "Thank you for using our system!\n";
            break;
        }

        // Post-booking choice
        int postChoice = getValidatedInput("\n1. Return to Main Menu\n2. Exit\nYour choice: ", 1, 2);
        if (postChoice == 2) {
            cout << "Goodbye!\n";
            break;
        }

        clearScreen();
    }
}

//  DISPLAY TRAIN SEATS IN BOXED ASCII FORMAT
void displayTrainSeats(int coach) {
    cout << "\nCOACH NO " << coach + 1 << endl;
    cout << "_____________________" << endl;

    for (int comp = 0; comp < COMPARTMENTS; comp++) {
        cout << "| COMP " << comp + 1 << " __________|" << endl;

        // Two seat rows per compartment
        for (int row = 0; row < 2; row++) {
            cout << "|         |";

            for (int seat = 0; seat < 3; seat++) {
                // Calculate the actual seat index
                int seatIndex = row * 3 + seat;
                if (trainSeats[coach][comp][seatIndex] == 0)
                    cout << "  0 ";
                else
                    cout << "  X ";
            }

            cout << " |\n";
        }
    }

    cout << "|____________________|" << endl;
    cout << "Legend: 0 = Available, X = Booked\n";
}

//  CHECK SEAT AVAILABILITY 
bool isSeatAvailable(int c, int comp, int s) {
    return trainSeats[c][comp][s] == 0;
}

// BOOK SEAT 
void bookSeat(int c, int comp, int s) {
    trainSeats[c][comp][s] = 1;
}

//  TRAIN BOOKING FUNCTION 
void trainBooking() {
    Ticket t;

    cout << "\n==== Train Ticket Booking ====\n";

    // Display routes
    cout << "\nAvailable Routes:\n";
    for (int i = 0; i < MAX_ROUTES; i++) {
        cout << i + 1 << ". " << routes[i] << " (Fare: Rs. " << fares[i] << ")\n";
    }
    int routeIndex = getValidatedInput("Choose a route (1-5): ", 1, MAX_ROUTES) - 1;
    t.route = routes[routeIndex];
    t.fare = fares[routeIndex];

    // Display timings
    cout << "\nAvailable Timings:\n";
    for (int i = 0; i < 3; i++) {
        cout << i + 1 << ". " << timings[i] << endl;
    }
    int timeIndex = getValidatedInput("Choose a timing (1-3): ", 1, 3) - 1;
    t.timing = timings[timeIndex];

    // Choose coach
    int coach = getValidatedInput("\nEnter coach number (1-5): ", 1, COACHES) - 1;
    displayTrainSeats(coach);

    // Choose seat
    int comp = getValidatedInput("Enter compartment number (1-5): ", 1, COMPARTMENTS) - 1;
    int seatNum = getValidatedInput("Enter seat number (1-6): ", 1, SEATS_PER_COMP) - 1;

    if (!isSeatAvailable(coach, comp, seatNum)) {
        cout << "Seat already booked. Try another.\n";
        return;
    }

    bookSeat(coach, comp, seatNum);

    // Enter passenger details
    cout << "\nEnter Passenger Details:\n";
    cout << "Name: ";
    getline(cin >> ws, t.passenger.name);
    cout << "Age: ";
    cin >> t.passenger.age;
    cin.ignore();
    cout << "Contact Number: ";
    getline(cin, t.passenger.contact);
    cout << "CNIC: ";
    getline(cin, t.passenger.cnic);

    t.coach = coach + 1;
    t.compartment = comp + 1;
    t.seatNumber = seatNum + 1;

    // Show ticket
    printTicket(t);
    saveTicketToFile(t);
}

// PRINT TICKET 
void printTicket(const Ticket &t) {
    cout << "\n=========== TICKET DETAILS ===========\n";
    cout << "Name       : " << t.passenger.name << endl;
    cout << "Age        : " << t.passenger.age << endl;
    cout << "Contact    : " << t.passenger.contact << endl;
    cout << "CNIC       : " << t.passenger.cnic << endl;
    cout << "Route      : " << t.route << endl;
    cout << "Timing     : " << t.timing << endl;
    cout << "Coach      : " << t.coach << endl;
    cout << "Compartment: " << t.compartment << endl;
    cout << "Seat No.   : " << t.seatNumber << endl;
    cout << "Fare       : Rs. " << t.fare << endl;
    cout << "=======================================\n";
}

// SAVE TICKET TO FILE 
void saveTicketToFile(const Ticket &t) {
    ofstream outFile("train_tickets.txt", ios::app);
    if (outFile.is_open()) {
        outFile << "=========== TICKET ===========\n";
        outFile << "Name       : " << t.passenger.name << endl;
        outFile << "Age        : " << t.passenger.age << endl;
        outFile << "Contact    : " << t.passenger.contact << endl;
        outFile << "CNIC       : " << t.passenger.cnic << endl;
        outFile << "Route      : " << t.route << endl;
        outFile << "Timing     : " << t.timing << endl;
        outFile << "Coach      : " << t.coach << endl;
        outFile << "Compartment: " << t.compartment << endl;
        outFile << "Seat No.   : " << t.seatNumber << endl;
        outFile << "Fare       : Rs. " << t.fare << endl;
        outFile << "===============================\n\n";
        outFile.close();
    } else {
        cout << "Failed to save ticket to file.\n";
    }
}

