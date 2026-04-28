
#include "metro.h"
#include <iostream>
#include <limits>

using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showMenu() {
    cout << "\n" << BOLD << C_WHITE
         << "  ======================================\n"
         << "        DELHI METRO NAVIGATOR\n"
         << "         4 Lines | 28 Stations\n"
         << "  ======================================\n"
         << RESET << "\n"
         << C_BLUE   << "  [1]" << RESET << "  View All Stations\n"
         << C_YELLOW << "  [2]" << RESET << "  View Stations by Line\n"
         << C_CYAN   << "  [3]" << RESET << "  Find Fastest Route\n"
         << C_CYAN   << "  [4]" << RESET << "  Find Cheapest Route\n"
         << C_RED    << "  [5]" << RESET << "  Exit\n"
         << "\n  Your choice: ";
}

int main() {
    // ── Metro system: 28 stations (IDs 0–27) ─────────────────
    DelhiMetro dm(28);

    // ── BLUE LINE (Line 3) ────────────────────────────────────
    dm.addStation(0,  "Dwarka Sec-21",          "Blue");
    dm.addStation(1,  "Dwarka",                 "Blue");
    dm.addStation(2,  "Janakpuri West",          "Blue");
    dm.addStation(3,  "Rajouri Garden",          "Blue");
    dm.addStation(4,  "Kirti Nagar",             "Blue");
    dm.addStation(5,  "Rajiv Chowk",             "Blue / Yellow");  // ★
    dm.addStation(6,  "Mandi House",             "Blue / Violet");  // ★
    dm.addStation(7,  "Yamuna Bank",             "Blue");
    dm.addStation(8,  "Laxmi Nagar",             "Blue");
    dm.addStation(9,  "Anand Vihar",             "Blue");
    dm.addStation(10, "Vaishali",                "Blue");

    // ── YELLOW LINE (Line 2) ──────────────────────────────────
    dm.addStation(11, "Samaypur Badli",          "Yellow");
    dm.addStation(12, "Jahangirpuri",            "Yellow");
    dm.addStation(13, "Kashmere Gate",           "Yellow / Red / Violet"); // ★
    dm.addStation(14, "Chandni Chowk",           "Yellow");
    dm.addStation(15, "New Delhi",               "Yellow");
    // Rajiv Chowk (ID 5) is shared Blue/Yellow
    dm.addStation(16, "Central Secretariat",     "Yellow / Violet");  // ★
    dm.addStation(17, "INA",                     "Yellow");
    dm.addStation(18, "Hauz Khas",               "Yellow");
    dm.addStation(19, "HUDA City Centre",        "Yellow");

    // ── RED LINE (Line 1) ─────────────────────────────────────
    dm.addStation(20, "Rithala",                 "Red");
    dm.addStation(21, "Pitampura",               "Red");
    dm.addStation(22, "Netaji Subhash Place",    "Red");
    // Kashmere Gate (ID 13) is shared Yellow/Red/Violet
    dm.addStation(23, "Welcome",                 "Red");
    dm.addStation(24, "Dilshad Garden",          "Red");

    // ── VIOLET LINE (Line 6) ──────────────────────────────────
    // Kashmere Gate (ID 13), Mandi House (ID 6), Central Sec (ID 16) shared
    dm.addStation(25, "Khan Market",             "Violet");
    dm.addStation(26, "Lajpat Nagar",            "Violet");
    dm.addStation(27, "Faridabad",               "Violet");

    // ── BLUE LINE ROUTES ──────────────────────────────────────
    dm.addRoute(0,  1,  3,  10);  // Dwarka Sec-21 → Dwarka
    dm.addRoute(1,  2,  6,  10);  // Dwarka → Janakpuri West
    dm.addRoute(2,  3,  4,  10);  // Janakpuri West → Rajouri Garden
    dm.addRoute(3,  4,  5,  10);  // Rajouri Garden → Kirti Nagar
    dm.addRoute(4,  5,  8,  20);  // Kirti Nagar → Rajiv Chowk
    dm.addRoute(5,  6,  5,  10);  // Rajiv Chowk → Mandi House
    dm.addRoute(6,  7,  9,  20);  // Mandi House → Yamuna Bank
    dm.addRoute(7,  8,  4,  10);  // Yamuna Bank → Laxmi Nagar
    dm.addRoute(8,  9,  9,  20);  // Laxmi Nagar → Anand Vihar
    dm.addRoute(9,  10, 5,  10);  // Anand Vihar → Vaishali

    // ── YELLOW LINE ROUTES ────────────────────────────────────
    dm.addRoute(11, 12, 5,  10);  // Samaypur Badli → Jahangirpuri
    dm.addRoute(12, 13, 12, 30);  // Jahangirpuri → Kashmere Gate
    dm.addRoute(13, 14, 4,  10);  // Kashmere Gate → Chandni Chowk
    dm.addRoute(14, 15, 3,  10);  // Chandni Chowk → New Delhi
    dm.addRoute(15, 5,  3,  10);  // New Delhi → Rajiv Chowk  (Blue↔Yellow)
    dm.addRoute(5,  16, 8,  20);  // Rajiv Chowk → Central Secretariat
    dm.addRoute(16, 17, 6,  10);  // Central Secretariat → INA
    dm.addRoute(17, 18, 6,  10);  // INA → Hauz Khas
    dm.addRoute(18, 19, 20, 40);  // Hauz Khas → HUDA City Centre

    // ── RED LINE ROUTES ───────────────────────────────────────
    dm.addRoute(20, 21, 5,  10);  // Rithala → Pitampura
    dm.addRoute(21, 22, 7,  20);  // Pitampura → Netaji Subhash Place
    dm.addRoute(22, 13, 6,  20);  // Netaji Subhash Place → Kashmere Gate (Red↔Yellow↔Violet)
    dm.addRoute(13, 23, 8,  20);  // Kashmere Gate → Welcome
    dm.addRoute(23, 24, 5,  10);  // Welcome → Dilshad Garden

    // ── VIOLET LINE ROUTES ────────────────────────────────────
    dm.addRoute(13, 6,  8,  20);  // Kashmere Gate → Mandi House (Violet↔Blue)
    dm.addRoute(6,  16, 10, 25);  // Mandi House → Central Secretariat (Violet↔Yellow)
    dm.addRoute(16, 25, 5,  10);  // Central Secretariat → Khan Market
    dm.addRoute(25, 26, 5,  10);  // Khan Market → Lajpat Nagar
    dm.addRoute(26, 27, 20, 40);  // Lajpat Nagar → Faridabad

    // ── Main Menu Loop ────────────────────────────────────────
    int choice;
    do {
        showMenu();
        if (!(cin >> choice)) {
            clearInput();
            choice = 0;
        }

        switch (choice) {
            case 1:
                dm.displayStations();
                break;

            case 2:
                dm.displayByLine();
                break;

            case 3:
            case 4: {
                RouteMode mode = (choice == 3) ? BY_TIME : BY_FARE;
                dm.displayStations();
                int src, dst;
                cout << "\n  Enter Source Station ID      : ";
                cin >> src;
                cout << "  Enter Destination Station ID : ";
                cin >> dst;
                dm.findRoute(src, dst, mode);
                break;
            }

            case 5:
                cout << "\n" << BOLD
                     << "  Thank you for using Delhi Metro Navigator!\n"
                     << "  Have a safe journey.\n\n" << RESET;
                break;

            default:
                cout << "\n  [!] Invalid option. Please choose 1–5.\n";
        }

    } while (choice != 5);

    return 0;
}
