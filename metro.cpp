#include "metro.h"
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
#include <map>

using namespace std;

// ─────────────────────────────────────────────────────────────
DelhiMetro::DelhiMetro(int v) : V(v) {
    adj.resize(v);
}

void DelhiMetro::addStation(int id, const string& name, const string& line) {
    stations[id] = {name, line};
}

void DelhiMetro::addRoute(int u, int v, int time, int fare) {
    if (u < V && v < V) {
        adj[u].push_back({v, time, fare});
        adj[v].push_back({u, time, fare});
    }
}

// ── Returns ANSI color for a given line name ──────────────────
string DelhiMetro::getLineColor(const string& line) {
    if (line.find("Blue")   != string::npos) return C_BLUE;
    if (line.find("Yellow") != string::npos) return C_YELLOW;
    if (line.find("Red")    != string::npos) return C_RED;
    if (line.find("Violet") != string::npos) return C_VIOLET;
    return C_CYAN;
}

// ── Display all stations (sorted by ID) ───────────────────────
void DelhiMetro::displayStations() {
    cout << "\n" << BOLD << C_WHITE
         << "  ======================================\n"
         << "           ALL METRO STATIONS\n"
         << "  ======================================\n"
         << RESET << "\n";

    for (auto& p : stations) {
        int id         = p.first;
        Station& st    = p.second;
        bool isIc      = (st.line.find('/') != string::npos);
        string color   = getLineColor(st.line);

        cout << color
             << "  [" << (id < 10 ? " " : "") << id << "]  "
             << st.name
             << (isIc ? "  " : "")
             << (isIc ? BOLD : "")
             << (isIc ? "* INTERCHANGE" : "")
             << RESET << color
             << "   (" << st.line << " Line)"
             << RESET << "\n";
    }
    cout << "\n  " << BOLD << "* = Interchange Station\n" << RESET;
}

// ── Display stations grouped by line ─────────────────────────
void DelhiMetro::displayByLine() {
    // Build line → [(id, name)] map; interchange stations appear in both lines
    map<string, vector<pair<int, string>>> lineMap;

    for (auto& p : stations) {
        int id       = p.first;
        Station& st  = p.second;
        string lines = st.line;
        bool isIc    = (lines.find('/') != string::npos);
        string suffix = isIc ? "  * INTERCHANGE" : "";

        // Split on " / "
        size_t pos;
        while ((pos = lines.find(" / ")) != string::npos) {
            lineMap[lines.substr(0, pos)].push_back({id, st.name + suffix});
            lines = lines.substr(pos + 3);
        }
        lineMap[lines].push_back({id, st.name + suffix});
    }

    cout << "\n" << BOLD << C_WHITE
         << "  ======================================\n"
         << "             STATIONS BY LINE\n"
         << "  ======================================\n"
         << RESET;

    string lineOrder[] = {"Blue", "Yellow", "Red", "Violet"};
    for (auto& lineName : lineOrder) {
        if (lineMap.find(lineName) == lineMap.end()) continue;
        string color = getLineColor(lineName);
        cout << "\n" << color << BOLD
             << "  -- " << lineName << " Line --" << RESET << "\n";
        for (auto& pr : lineMap[lineName]) {
            cout << color
                 << "    [" << (pr.first < 10 ? " " : "") << pr.first << "]  "
                 << pr.second << RESET << "\n";
        }
    }
}

// ── Find route: Dijkstra optimizing time or fare ───────────────
void DelhiMetro::findRoute(int src, int dst, RouteMode mode) {
    // Validation
    if (stations.find(src) == stations.end() ||
        stations.find(dst) == stations.end()) {
        cout << "\n  [!] Invalid Station ID. Please check and try again.\n";
        return;
    }
    if (src == dst) {
        cout << "\n  [!] Source and destination are the same station!\n";
        return;
    }

    // ── Dijkstra ──────────────────────────────────────────────
    vector<int> dist(V, INT_MAX);
    vector<int> parent(V, -1);
    vector<int> totalTime(V, 0);
    vector<int> totalFare(V, 0);

    // Min-heap: {cost, node}
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (u == dst) break;
        if (d > dist[u]) continue;

        for (auto& e : adj[u]) {
            int cost = (mode == BY_TIME) ? e.time : e.fare;
            if (dist[e.to] > dist[u] + cost) {
                dist[e.to]   = dist[u] + cost;
                totalTime[e.to] = totalTime[u] + e.time;
                totalFare[e.to] = totalFare[u] + e.fare;
                parent[e.to] = u;
                pq.push({dist[e.to], e.to});
            }
        }
    }

    if (dist[dst] == INT_MAX) {
        cout << "\n  [!] No route found between these stations.\n";
        return;
    }

    // ── Reconstruct path ─────────────────────────────────────
    vector<int> path;
    for (int v = dst; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());

    // ── Display summary header ────────────────────────────────
    string srcColor = getLineColor(stations[src].line);
    string dstColor = getLineColor(stations[dst].line);
    string modeTag  = (mode == BY_TIME) ? "Fastest Route  [Time]"
                                        : "Cheapest Route [Fare]";

    cout << "\n" << BOLD << C_WHITE
         << "  ======================================\n"
         << "             JOURNEY SUMMARY\n"
         << "  ======================================\n"
         << RESET << "\n";

    cout << "  FROM  :  " << srcColor << BOLD << stations[src].name << RESET << "\n";
    cout << "  TO    :  " << dstColor << BOLD << stations[dst].name << RESET << "\n";
    cout << "  TIME  :  " << BOLD << totalTime[dst] << " mins"  << RESET << "\n";
    cout << "  FARE  :  " << BOLD << "Rs. " << totalFare[dst]   << RESET << "\n";
    cout << "  MODE  :  " << BOLD << modeTag << RESET << "\n";

    // ── Display step-by-step route ────────────────────────────
    cout << "\n  " << BOLD << "STEP-BY-STEP ROUTE:\n" << RESET;
    cout << "  " << string(40, '-') << "\n";

    for (int i = 0; i < (int)path.size(); i++) {
        int    id    = path[i];
        string& line = stations[id].line;
        string color = getLineColor(line);
        bool   isIc  = (line.find('/') != string::npos);

        // Interchange callout (not at start/end)
        if (isIc && i > 0 && i < (int)path.size() - 1) {
            cout << "\n  " << BOLD << C_WHITE
                 << "  INTERCHANGE -> " << stations[id].name
                 << RESET << "\n\n";
        }

        // Station row
        cout << color
             << "  " << (i + 1) << ".  " << stations[id].name
             << (isIc ? "  *" : "")
             << "   [ID: " << id << "]"
             << RESET << "\n";

        // Edge info to next station
        if (i < (int)path.size() - 1) {
            int nextId = path[i + 1];
            for (auto& e : adj[id]) {
                if (e.to == nextId) {
                    cout << color
                         << "       |  " << e.time << " min  |  Rs." << e.fare
                         << RESET << "\n"
                         << color << "       v\n" << RESET;
                    break;
                }
            }
        }
    }

    // ── Footer ────────────────────────────────────────────────
    cout << "  " << string(40, '-') << "\n";
    cout << BOLD
         << "  Stations : " << path.size()
         << "   Time : " << totalTime[dst] << " min"
         << "   Fare : Rs." << totalFare[dst]
         << RESET << "\n\n";
}
