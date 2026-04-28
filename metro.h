#ifndef METRO_H
#define METRO_H

#include <string>
#include <map>
#include <vector>

using namespace std;

// ── ANSI Color Codes ──────────────────────────────────────────
#define RESET    "\033[0m"
#define BOLD     "\033[1m"
#define C_BLUE   "\033[94m"
#define C_YELLOW "\033[93m"
#define C_RED    "\033[91m"
#define C_VIOLET "\033[35m"
#define C_CYAN   "\033[96m"
#define C_WHITE  "\033[97m"

// ── Route Optimization Mode ───────────────────────────────────
enum RouteMode { BY_TIME = 0, BY_FARE = 1 };

// ── Edge: connection between two stations ─────────────────────
struct Edge {
    int to;
    int time;   // travel time in minutes
    int fare;   // fare in Rs.
};

// ── Station: name + metro line(s) ─────────────────────────────
struct Station {
    string name;
    string line;  // e.g. "Blue", "Yellow", "Blue / Yellow" for interchanges
};

// ── DelhiMetro Class ──────────────────────────────────────────
class DelhiMetro {
    int V;
    map<int, Station>       stations;
    vector<vector<Edge>>    adj;

    string getLineColor(const string& line);

public:
    DelhiMetro(int v);
    void addStation(int id, const string& name, const string& line);
    void addRoute(int u, int v, int time, int fare);

    void displayStations();
    void displayByLine();
    void findRoute(int src, int dst, RouteMode mode);
};

#endif
