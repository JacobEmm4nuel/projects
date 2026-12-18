#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
#include <cstdlib>

using namespace std;

const int LEVELS = 3;
const int SLOTS_PER_LEVEL = 15;
const int TOTAL_SLOTS = LEVELS * SLOTS_PER_LEVEL;
const int MAX_HISTORY = 500;

const int AVAILABLE = 0;
const int OCCUPIED  = 1;
const int RESERVED  = 2;

struct Vehicle {
    string plateNumber;
    string vehicleType;
    string driverName;
    string timeIn;
    string timeOut;
};

struct ReserveInfo {
    string plateNumber;
    string reservedBy;
    string reserveTime;
};

struct HistoryRecord {
    string action;
    string plateNumber;
    int level;
    int slot;
    string timestamp;
    string person;
};

int slotStatus[LEVELS][SLOTS_PER_LEVEL];
Vehicle parkedVehicles[LEVELS][SLOTS_PER_LEVEL];
ReserveInfo reservations[LEVELS][SLOTS_PER_LEVEL];
HistoryRecord history[MAX_HISTORY];
int historyCount = 0;

void initializeSystem();
void displayMainMenu();
void clearScreen();
string getCurrentTime();
bool confirmAction(string prompt);
void addHistory(string action, string plate, int level, int slot, string person);

void parkVehicle();
void autoPickSlot(int &outLevel, int &outSlot);
void manualPickSlot(int &outLevel, int &outSlot);
void removeVehicle();
void reserveSlot();
void cancelReservation();
void searchVehicle();

void printParkingLayout();
void printLevel(int level);
void displayHistory();
void displaySlotSummary();

int findVehicleByPlate(string plate, int &outLevel, int &outSlot);
int findReservationByPlate(string plate, int &outLevel, int &outSlot);
int countByStatus(int status);

int main() {
    initializeSystem();
    int choice;

    do {
        clearScreen();
        cout << "\n==================================\n";
        cout << "  UNCIANO HOSPITAL PARKING SYSTEM\n";
        cout << "         (3-Level Parking)\n";
        cout << "==================================\n";
        displayMainMenu();
        cout << "\nEnter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: parkVehicle();        break;
            case 2: removeVehicle();      break;
            case 3: reserveSlot();        break;
            case 4: cancelReservation();  break;
            case 5: searchVehicle();      break;
            case 6: printParkingLayout(); break;
            case 7: displayHistory();     break;
            case 8: displaySlotSummary(); break;
            case 0:
                cout << "\nThank you for using Unciano Hospital Parking System!\n";
                cout << "Program Terminated.\n";
                break;
            default:
                cout << "\nInvalid choice! Please enter 0-8.\n";
        }

        if (choice != 0) {
            cout << "\n(Enter to continue)";
            cin.get();
        }
    } while (choice != 0);

    return 0;
}

void initializeSystem() {
    for (int lvl = 0; lvl < LEVELS; lvl++) {
        for (int s = 0; s < SLOTS_PER_LEVEL; s++) {
            slotStatus[lvl][s] = AVAILABLE;
            parkedVehicles[lvl][s].plateNumber = "";
            parkedVehicles[lvl][s].vehicleType = "";
            parkedVehicles[lvl][s].driverName = "";
            parkedVehicles[lvl][s].timeIn = "";
            parkedVehicles[lvl][s].timeOut = "";
            reservations[lvl][s].plateNumber = "";
            reservations[lvl][s].reservedBy = "";
            reservations[lvl][s].reserveTime = "";
        }
    }
    historyCount = 0;
}

void displayMainMenu() {
    cout << "\n           MAIN MENU\n";
    cout << "-------------------------------\n";
    cout << "  [1] Park a Vehicle\n";
    cout << "  [2] Vehicle Exit / Remove\n";
    cout << "  [3] Reserve a Slot\n";
    cout << "  [4] Cancel Reservation\n";
    cout << "  [5] Search Vehicle\n";
    cout << "  [6] View Parking Layout (L1-L3)\n";
    cout << "  [7] View History Log\n";
    cout << "  [8] Slot Summary\n";
    cout << "  [0] Exit Program\n";
    cout << "-------------------------------";
}

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

string getCurrentTime() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%m/%d/%Y %I:%M %p", ltm);
    return string(buffer);
}

bool confirmAction(string prompt) {
    char c;
    cout << prompt << " (Y/N): ";
    cin >> c;
    cin.ignore();
    return (c == 'Y' || c == 'y');
}

void addHistory(string action, string plate, int level, int slot, string person) {
    if (historyCount < MAX_HISTORY) {
        history[historyCount].action = action;
        history[historyCount].plateNumber = plate;
        history[historyCount].level = level + 1;
        history[historyCount].slot = slot + 1;
        history[historyCount].timestamp = getCurrentTime();
        history[historyCount].person = person;
        historyCount++;
    }
}

void autoPickSlot(int &outLevel, int &outSlot) {
    outLevel = -1;
    outSlot = -1;
    for (int lvl = 0; lvl < LEVELS; lvl++) {
        for (int s = 0; s < SLOTS_PER_LEVEL; s++) {
            if (slotStatus[lvl][s] == AVAILABLE) {
                outLevel = lvl;
                outSlot = s;
                return;
            }
        }
    }
}

void manualPickSlot(int &outLevel, int &outSlot) {
    outLevel = -1;
    outSlot = -1;
    int lvl, slot;
    cout << "Enter Level (1-" << LEVELS << "): ";
    cin >> lvl;
    cout << "Enter Slot Number (1-" << SLOTS_PER_LEVEL << "): ";
    cin >> slot;
    cin.ignore();

    if (lvl < 1 || lvl > LEVELS || slot < 1 || slot > SLOTS_PER_LEVEL) {
        cout << "\nInvalid level or slot number!\n";
        return;
    }

    outLevel = lvl - 1;
    outSlot = slot - 1;

    if (slotStatus[outLevel][outSlot] != AVAILABLE) {
        string st = (slotStatus[outLevel][outSlot] == OCCUPIED) ? "OCCUPIED" : "RESERVED";
        cout << "\n*** Slot " << slot << " on Level " << lvl << " is " << st << "! ***\n";
        outLevel = -1;
        outSlot = -1;
    }
}

void parkVehicle() {
    cout << "\n========================================\n";
    cout << "           PARK A VEHICLE\n";
    cout << "========================================\n";

    int avail = countByStatus(AVAILABLE);
    if (avail == 0) {
        cout << "\nPARKING LOT IS FULL! No available slots.\n";
        return;
    }

    int pickChoice;
    cout << "\nParking Method:\n";
    cout << "  [1] Automated Picker (recommended - nearest slot)\n";
    cout << "  [2] Manual Slot Selection\n";
    cout << "Enter choice: ";
    cin >> pickChoice;
    cin.ignore();

    int lvl = -1, slot = -1;

    if (pickChoice == 1) {
        autoPickSlot(lvl, slot);
        cout << "\n>> Automated Picker assigned: Level " << (lvl + 1)
             << " - Slot " << (slot + 1) << endl;
    } else if (pickChoice == 2) {
        manualPickSlot(lvl, slot);
        if (lvl == -1) return;
    } else {
        cout << "\nInvalid choice.\n";
        return;
    }

    string plate, type, driver;
    cout << "\nEnter Vehicle Plate Number : ";
    getline(cin, plate);

    int chkLvl, chkSlot;
    if (findVehicleByPlate(plate, chkLvl, chkSlot) != -1) {
        cout << "\nVehicle '" << plate << "' is ALREADY PARKED at Level "
             << (chkLvl + 1) << " Slot " << (chkSlot + 1) << "!\n";
        return;
    }
    if (findReservationByPlate(plate, chkLvl, chkSlot) != -1) {
        cout << "\nVehicle '" << plate << "' has an EXISTING RESERVATION at Level "
             << (chkLvl + 1) << " Slot " << (chkSlot + 1) << ". ***\n";
        cout << "Would you like to use that reserved slot? (Y/N): ";
        char useRes;
        cin >> useRes;
        cin.ignore();
        if (useRes == 'Y' || useRes == 'y') {
            lvl = chkLvl;
            slot = chkSlot;

            reservations[lvl][slot].plateNumber = "";
            reservations[lvl][slot].reservedBy = "";
            reservations[lvl][slot].reserveTime = "";
        } else {
            return;
        }
    }

    cout << "Enter Vehicle Type (Car/Motorcycle/SUV/Van): ";
    getline(cin, type);
    cout << "Enter Driver's Name        : ";
    getline(cin, driver);

    cout << "\n--- Parking Summary ---\n";
    cout << "  Level/Slot   : L" << (lvl + 1) << " - Slot " << (slot + 1) << "\n";
    cout << "  Plate Number : " << plate << "\n";
    cout << "  Vehicle Type : " << type << "\n";
    cout << "  Driver       : " << driver << "\n";

    if (!confirmAction("\nDo you want to proceed with parking?")) {
        cout << "\nParking cancelled.\n";
        return;
    }

    parkedVehicles[lvl][slot].plateNumber = plate;
    parkedVehicles[lvl][slot].vehicleType = type;
    parkedVehicles[lvl][slot].driverName = driver;
    parkedVehicles[lvl][slot].timeIn = getCurrentTime();
    parkedVehicles[lvl][slot].timeOut = "";
    slotStatus[lvl][slot] = OCCUPIED;

    addHistory("PARK-IN", plate, lvl, slot, driver);

    cout << "\n========================================\n";
    cout << "     VEHICLE SUCCESSFULLY PARKED!\n";
    cout << "========================================\n";
    cout << "  Location     : Level " << (lvl + 1) << " - Slot " << (slot + 1) << "\n";
    cout << "  Plate Number : " << plate << "\n";
    cout << "  Time In      : " << parkedVehicles[lvl][slot].timeIn << "\n";
    cout << "========================================\n";
}

void removeVehicle() {
    cout << "\n========================================\n";
    cout << "        VEHICLE EXIT / REMOVE\n";
    cout << "========================================\n";

    string plate;
    cout << "\nEnter Vehicle Plate Number to exit: ";
    getline(cin, plate);

    int lvl, slot;
    if (findVehicleByPlate(plate, lvl, slot) == -1) {
        cout << "\nVehicle '" << plate << "' is NOT currently parked.\n";
        return;
    }

    cout << "\n--- Vehicle Found ---\n";
    cout << "  Location     : Level " << (lvl + 1) << " - Slot " << (slot + 1) << "\n";
    cout << "  Plate Number : " << parkedVehicles[lvl][slot].plateNumber << "\n";
    cout << "  Vehicle Type : " << parkedVehicles[lvl][slot].vehicleType << "\n";
    cout << "  Driver       : " << parkedVehicles[lvl][slot].driverName << "\n";
    cout << "  Time In      : " << parkedVehicles[lvl][slot].timeIn << "\n";

    if (!confirmAction("\nConfirm vehicle exit?")) {
        cout << "\nExit cancelled.\n";
        return;
    }

    string timeOut = getCurrentTime();
    string driver = parkedVehicles[lvl][slot].driverName;

    addHistory("PARK-OUT", plate, lvl, slot, driver);

    cout << "\n========================================\n";
    cout << "        VEHICLE EXIT RECORDED!\n";
    cout << "========================================\n";
    cout << "  Plate Number : " << plate << "\n";
    cout << "  Time In      : " << parkedVehicles[lvl][slot].timeIn << "\n";
    cout << "  Time Out     : " << timeOut << "\n";
    cout << "  Level " << (lvl + 1) << " Slot " << (slot + 1)
         << " is now AVAILABLE.\n";
    cout << "========================================\n";

    parkedVehicles[lvl][slot].plateNumber = "";
    parkedVehicles[lvl][slot].vehicleType = "";
    parkedVehicles[lvl][slot].driverName = "";
    parkedVehicles[lvl][slot].timeIn = "";
    parkedVehicles[lvl][slot].timeOut = "";
    slotStatus[lvl][slot] = AVAILABLE;
}

void reserveSlot() {
    cout << "\n========================================\n";
    cout << "          RESERVE A SLOT\n";
    cout << "========================================\n";

    int avail = countByStatus(AVAILABLE);
    if (avail == 0) {
        cout << "\nNo available slots to reserve. Parking lot is full.\n";
        return;
    }

    int lvl = -1, slot = -1;
    int pickChoice;
    cout << "\nReservation Method:\n";
    cout << "  [1] Automated Picker (nearest available)\n";
    cout << "  [2] Manual Slot Selection\n";
    cout << "Enter choice: ";
    cin >> pickChoice;
    cin.ignore();

    if (pickChoice == 1) {
        autoPickSlot(lvl, slot);
        cout << "\n>> Automated Picker assigned: Level " << (lvl + 1)
             << " - Slot " << (slot + 1) << endl;
    } else if (pickChoice == 2) {
        manualPickSlot(lvl, slot);
        if (lvl == -1) return;
    } else {
        cout << "\nInvalid choice.\n";
        return;
    }

    string plate, reservedBy;
    cout << "\nEnter Vehicle Plate Number to reserve: ";
    getline(cin, plate);

    int chkLvl, chkSlot;
    if (findVehicleByPlate(plate, chkLvl, chkSlot) != -1) {
        cout << "\nVehicle '" << plate << "' is already parked!\n";
        return;
    }
    if (findReservationByPlate(plate, chkLvl, chkSlot) != -1) {
        cout << "\nVehicle '" << plate << "' already has a reservation at Level "
             << (chkLvl + 1) << " Slot " << (chkSlot + 1) << "! ***\n";
        return;
    }

    cout << "Enter Name of Person Reserving: ";
    getline(cin, reservedBy);

    cout << "\n--- Reservation Summary ---\n";
    cout << "  Level/Slot   : L" << (lvl + 1) << " - Slot " << (slot + 1) << "\n";
    cout << "  Plate Number : " << plate << "\n";
    cout << "  Reserved By  : " << reservedBy << "\n";

    if (!confirmAction("\nDo you want to proceed with this reservation?")) {
        cout << "\nReservation cancelled.\n";
        return;
    }

    reservations[lvl][slot].plateNumber = plate;
    reservations[lvl][slot].reservedBy = reservedBy;
    reservations[lvl][slot].reserveTime = getCurrentTime();
    slotStatus[lvl][slot] = RESERVED;

    addHistory("RESERVE", plate, lvl, slot, reservedBy);

    cout << "\n========================================\n";
    cout << "       SLOT RESERVED SUCCESSFULLY!\n";
    cout << "========================================\n";
    cout << "  Location     : Level " << (lvl + 1) << " - Slot " << (slot + 1) << "\n";
    cout << "  Plate Number : " << plate << "\n";
    cout << "  Reserved By  : " << reservedBy << "\n";
    cout << "  Reserved At  : " << reservations[lvl][slot].reserveTime << "\n";
    cout << "========================================\n";
}

void cancelReservation() {
    cout << "\n========================================\n";
    cout << "        CANCEL RESERVATION\n";
    cout << "========================================\n";

    string plate;
    cout << "\nEnter Plate Number of reservation to cancel: ";
    getline(cin, plate);

    int lvl, slot;
    if (findReservationByPlate(plate, lvl, slot) == -1) {
        cout << "\nNo reservation found for plate '" << plate << "'.\n";
        return;
    }

    cout << "\n--- Reservation Found ---\n";
    cout << "  Location     : Level " << (lvl + 1) << " - Slot " << (slot + 1) << "\n";
    cout << "  Plate Number : " << reservations[lvl][slot].plateNumber << "\n";
    cout << "  Reserved By  : " << reservations[lvl][slot].reservedBy << "\n";
    cout << "  Reserved At  : " << reservations[lvl][slot].reserveTime << "\n";

    if (!confirmAction("\nConfirm cancellation of this reservation?")) {
        cout << "\nCancellation aborted.\n";
        return;
    }

    string reservedBy = reservations[lvl][slot].reservedBy;
    addHistory("CANCEL-RESERVE", plate, lvl, slot, reservedBy);

    reservations[lvl][slot].plateNumber = "";
    reservations[lvl][slot].reservedBy = "";
    reservations[lvl][slot].reserveTime = "";
    slotStatus[lvl][slot] = AVAILABLE;

    cout << "\nReservation cancelled. Level " << (lvl + 1)
         << " Slot " << (slot + 1) << " is now AVAILABLE.\n";
}

void searchVehicle() {
    cout << "\n========================================\n";
    cout << "           SEARCH VEHICLE\n";
    cout << "========================================\n";

    string plate;
    cout << "\nEnter Plate Number to search: ";
    getline(cin, plate);

    int lvl, slot;

    if (findVehicleByPlate(plate, lvl, slot) != -1) {
        cout << "\n========================================\n";
        cout << "         VEHICLE FOUND (PARKED)\n";
        cout << "========================================\n";
        cout << "  Location     : Level " << (lvl + 1) << " - Slot " << (slot + 1) << "\n";
        cout << "  Plate Number : " << parkedVehicles[lvl][slot].plateNumber << "\n";
        cout << "  Vehicle Type : " << parkedVehicles[lvl][slot].vehicleType << "\n";
        cout << "  Driver       : " << parkedVehicles[lvl][slot].driverName << "\n";
        cout << "  Time In      : " << parkedVehicles[lvl][slot].timeIn << "\n";
        cout << "  Status       : PARKED\n";
        cout << "========================================\n";
        return;
    }

    if (findReservationByPlate(plate, lvl, slot) != -1) {
        cout << "\n========================================\n";
        cout << "       VEHICLE FOUND (RESERVED)\n";
        cout << "========================================\n";
        cout << "  Location     : Level " << (lvl + 1) << " - Slot " << (slot + 1) << "\n";
        cout << "  Plate Number : " << reservations[lvl][slot].plateNumber << "\n";
        cout << "  Reserved By  : " << reservations[lvl][slot].reservedBy << "\n";
        cout << "  Reserved At  : " << reservations[lvl][slot].reserveTime << "\n";
        cout << "  Status       : RESERVED\n";
        cout << "========================================\n";
        return;
    }

    cout << "\nNo record found for plate '" << plate << "'.\n";
    cout << "Vehicle is neither parked nor reserved.\n";
}

void printLevel(int level) {
    cout << "\n  --------- LEVEL " << (level + 1) << " ---------\n";
    cout << "  ";
    for (int s = 0; s < SLOTS_PER_LEVEL; s++) {
        if (s % 5 == 0 && s != 0) cout << "\n  ";
        char mark;
        if (slotStatus[level][s] == AVAILABLE)  mark = ' ';
        else if (slotStatus[level][s] == OCCUPIED) mark = 'X';
        else mark = 'R';

        cout << "[" << mark << "]S" << setw(2) << left << (s + 1) << " ";
    }
    cout << "\n";
}

void printParkingLayout() {
    cout << "\n========================================================\n";
    cout << "          UNCIANO HOSPITAL - PARKING LAYOUT\n";
    cout << "========================================================\n";
    cout << "  Legend:  [ ] = Vacant    [X] = Parked    [R] = Reserved\n";

    for (int lvl = 0; lvl < LEVELS; lvl++) {
        printLevel(lvl);
    }

    cout << "\n--------------------------------------------------------\n";
    cout << "  DETAILS BY LEVEL:\n";
    for (int lvl = 0; lvl < LEVELS; lvl++) {
        int vac = 0, park = 0, res = 0;
        for (int s = 0; s < SLOTS_PER_LEVEL; s++) {
            if (slotStatus[lvl][s] == AVAILABLE) vac++;
            else if (slotStatus[lvl][s] == OCCUPIED) park++;
            else res++;
        }
        cout << "  Level " << (lvl + 1) << ":  Vacant=" << vac
             << "  Parked=" << park << "  Reserved=" << res << "\n";
    }
    cout << "========================================================\n";

    bool hasParked = false;
    cout << "\n  PARKED VEHICLES:\n";
    cout << "  " << left << setw(8) << "Level" << setw(8) << "Slot"
         << setw(15) << "Plate" << setw(14) << "Type"
         << setw(18) << "Driver" << "Time In\n";
    cout << "  " << string(75, '-') << "\n";
    for (int lvl = 0; lvl < LEVELS; lvl++) {
        for (int s = 0; s < SLOTS_PER_LEVEL; s++) {
            if (slotStatus[lvl][s] == OCCUPIED) {
                hasParked = true;
                cout << "  " << setw(8) << (lvl + 1) << setw(8) << (s + 1)
                     << setw(15) << parkedVehicles[lvl][s].plateNumber
                     << setw(14) << parkedVehicles[lvl][s].vehicleType
                     << setw(18) << parkedVehicles[lvl][s].driverName
                     << parkedVehicles[lvl][s].timeIn << "\n";
            }
        }
    }
    if (!hasParked) cout << "  (No vehicles currently parked)\n";

    bool hasRes = false;
    cout << "\n  RESERVED SLOTS:\n";
    cout << "  " << left << setw(8) << "Level" << setw(8) << "Slot"
         << setw(15) << "Plate" << setw(18) << "Reserved By"
         << "Reserved At\n";
    cout << "  " << string(75, '-') << "\n";
    for (int lvl = 0; lvl < LEVELS; lvl++) {
        for (int s = 0; s < SLOTS_PER_LEVEL; s++) {
            if (slotStatus[lvl][s] == RESERVED) {
                hasRes = true;
                cout << "  " << setw(8) << (lvl + 1) << setw(8) << (s + 1)
                     << setw(15) << reservations[lvl][s].plateNumber
                     << setw(18) << reservations[lvl][s].reservedBy
                     << reservations[lvl][s].reserveTime << "\n";
            }
        }
    }
    if (!hasRes) cout << "  (No slots currently reserved)\n";
}

void displayHistory() {
    cout << "\n========================================================\n";
    cout << "              PARKING HISTORY LOG\n";
    cout << "========================================================\n";

    if (historyCount == 0) {
        cout << "\n  No history records yet.\n";
        cout << "========================================================\n";
        return;
    }

    cout << "  " << left << setw(5) << "#" << setw(16) << "ACTION"
         << setw(14) << "PLATE" << setw(7) << "Level" << setw(7) << "Slot"
         << setw(18) << "Person" << "Timestamp\n";
    cout << "  " << string(85, '-') << "\n";

    for (int i = historyCount - 1; i >= 0; i--) {
        cout << "  " << setw(5) << (historyCount - i)
             << setw(16) << history[i].action
             << setw(14) << history[i].plateNumber
             << setw(7) << history[i].level
             << setw(7) << history[i].slot
             << setw(18) << history[i].person
             << history[i].timestamp << "\n";
    }
    cout << "========================================================\n";
    cout << "  Total records: " << historyCount << "\n";
    cout << "========================================================\n";
}

void displaySlotSummary() {
    int vacant = countByStatus(AVAILABLE);
    int parked = countByStatus(OCCUPIED);
    int reserved = countByStatus(RESERVED);

    cout << "\n========================================\n";
    cout << "           SLOT SUMMARY\n";
    cout << "========================================\n";
    cout << "  Total Slots     : " << TOTAL_SLOTS << " (3 Levels x "
         << SLOTS_PER_LEVEL << " slots)\n";
    cout << "  Vacant          : " << vacant << "\n";
    cout << "  Parked          : " << parked << "\n";
    cout << "  Reserved        : " << reserved << "\n";
    cout << "  ------------------------------------\n";
    cout << "  Occupancy Rate  : " << fixed << setprecision(1)
         << (static_cast<double>(parked) / TOTAL_SLOTS * 100) << "%\n";
    cout << "  Utilization     : " << fixed << setprecision(1)
         << (static_cast<double>(parked + reserved) / TOTAL_SLOTS * 100) << "%\n";
    cout << "========================================\n";
}

int findVehicleByPlate(string plate, int &outLevel, int &outSlot) {
    for (int lvl = 0; lvl < LEVELS; lvl++) {
        for (int s = 0; s < SLOTS_PER_LEVEL; s++) {
            if (slotStatus[lvl][s] == OCCUPIED &&
                parkedVehicles[lvl][s].plateNumber == plate) {
                outLevel = lvl;
                outSlot = s;
                return 0;
            }
        }
    }
    return -1;
}

int findReservationByPlate(string plate, int &outLevel, int &outSlot) {
    for (int lvl = 0; lvl < LEVELS; lvl++) {
        for (int s = 0; s < SLOTS_PER_LEVEL; s++) {
            if (slotStatus[lvl][s] == RESERVED &&
                reservations[lvl][s].plateNumber == plate) {
                outLevel = lvl;
                outSlot = s;
                return 0;
            }
        }
    }
    return -1;
}

int countByStatus(int status) {
    int count = 0;
    for (int lvl = 0; lvl < LEVELS; lvl++) {
        for (int s = 0; s < SLOTS_PER_LEVEL; s++) {
            if (slotStatus[lvl][s] == status) count++;
        }
    }
    return count;
}