#include "common.h"
#include "bst.h"
#include "hash_table.h"
#include "request_heap.h"
#include "graph.h"
#include "sorting.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

namespace {

struct InputClosed {};

struct City {
    AssetBST bst;
    AssetHashTable hash;
    RequestHeap heap;
    RouteGraph graph;

    std::vector<Asset*> assets;
    std::vector<std::pair<std::string, std::string>> locations;
    std::vector<int> requestIds;
    int nextArrival = 1;
    std::string depot = "A";

    ~City() {
        for (Asset* a : assets) delete a;
    }
};

std::string toUpperCopy(const std::string& s) {
    std::string out = s;
    for (char& ch : out)
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    return out;
}

std::string trim(const std::string& s) {
    const std::string ws = " \t\r\n";
    std::size_t b = s.find_first_not_of(ws);
    if (b == std::string::npos) return "";
    std::size_t e = s.find_last_not_of(ws);
    return s.substr(b, e - b + 1);
}

bool toInt(const std::string& s, int& out) {
    if (s.empty() || s.size() > 9) return false;
    std::size_t i = (s[0] == '-' || s[0] == '+') ? 1 : 0;
    if (i == s.size()) return false;
    for (std::size_t k = i; k < s.size(); ++k)
        if (s[k] < '0' || s[k] > '9') return false;
    out = std::stoi(s);
    return true;
}

std::string readLine(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    if (!std::getline(std::cin, line)) throw InputClosed{};
    return trim(line);
}

std::string readNonEmpty(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        if (!line.empty()) return line;
        std::cout << "Input cannot be empty.\n";
    }
}

int readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::string line = readLine(prompt);
        int value = 0;
        if (toInt(line, value) && value >= minVal && value <= maxVal)
            return value;
        std::cout << "Invalid input. Enter a whole number from " << minVal << " to "
                  << maxVal << ".\n";
    }
}

const int MAX_INT = std::numeric_limits<int>::max();

std::string describeLocation(const City& c, const std::string& code) {
    for (const auto& p : c.locations)
        if (p.first == code) return code + " (" + p.second + ")";
    return code;
}

std::string joinPath(const City& c, const std::vector<std::string>& path) {
    std::string out;
    for (std::size_t i = 0; i < path.size(); ++i) {
        if (i > 0) out += " -> ";
        out += path[i];
    }
    (void)c;
    return out;
}

void printAssetTable(const std::vector<Asset*>& list, const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
    std::cout << std::left << std::setw(8) << "ID" << std::setw(26) << "Name"
              << std::setw(10) << "Location" << "Status\n";
    std::cout << std::string(60, '-') << "\n";
    for (const Asset* a : list) {
        std::cout << std::left << std::setw(8) << a->id << std::setw(26) << a->name
                  << std::setw(10) << a->location << a->status << "\n";
    }
}

void printRequestLine(const City& c, const ServiceRequest& r) {
    const Asset* asset = c.hash.search(r.assetID);
    std::cout << "  Request R" << r.requestID << " | asset " << r.assetID;
    if (asset) std::cout << " (" << asset->name << " at " << asset->location << ")";
    std::cout << " | urgency " << r.urgency << " | arrival " << r.arrivalOrder << " | "
              << r.description << "\n";
}

bool queueRequest(City& c, const ServiceRequest& req, std::string& why) {
    if (std::find(c.requestIds.begin(), c.requestIds.end(), req.requestID) !=
        c.requestIds.end()) {
        why = "request ID R" + std::to_string(req.requestID) + " is already used";
        return false;
    }
    if (c.hash.search(req.assetID) == nullptr) {
        why = "asset " + std::to_string(req.assetID) + " does not exist";
        return false;
    }
    if (req.urgency < MIN_URGENCY || req.urgency > MAX_URGENCY) {
        why = "urgency must be " + std::to_string(MIN_URGENCY) + " to " +
              std::to_string(MAX_URGENCY);
        return false;
    }
    if (!c.heap.insert(req)) {
        why = "the heap rejected the request";
        return false;
    }
    c.requestIds.push_back(req.requestID);
    c.nextArrival = std::max(c.nextArrival, req.arrivalOrder + 1);
    return true;
}

bool chooseDepot(City& c) {
    std::string in = readLine("Depot location (Enter for " + c.depot + "): ");
    if (!in.empty()) {
        in = toUpperCopy(in);
        if (!c.graph.hasNode(in)) {
            std::cout << "[Invalid location] '" << in << "' is not a known location.\n";
            return false;
        }
        c.depot = in;
    }
    return true;
}

bool showRoute(const City& c, const ServiceRequest& req) {
    const Asset* asset = c.hash.search(req.assetID);
    if (asset == nullptr) {
        std::cout << "[Error] Asset " << req.assetID << " was not found.\n";
        return false;
    }
    const std::string& dest = asset->location;
    if (!c.graph.hasNode(c.depot)) {
        std::cout << "[Invalid location] Depot " << c.depot << " is not in the graph.\n";
        return false;
    }
    if (!c.graph.hasNode(dest)) {
        std::cout << "[Invalid location] Asset location " << dest
                  << " is not in the graph.\n";
        return false;
    }
    std::vector<std::string> path = c.graph.shortestPathBFS(c.depot, dest);
    if (path.empty()) {
        std::cout << "[Unreachable] No road route from " << describeLocation(c, c.depot)
                  << " to " << describeLocation(c, dest) << ".\n";
        return false;
    }
    std::cout << "Route: " << joinPath(c, path) << "\n"
              << "Links: " << (path.size() - 1) << "\n"
              << "From " << describeLocation(c, c.depot) << " to "
              << describeLocation(c, dest) << "\n";
    return true;
}

// Menu actions
// Asset entry
void handleAssetEntry(City& c) {
    int id = readIntInRange("Asset ID (1 or more): ", 1, MAX_INT);
    if (c.bst.contains(id) || c.hash.contains(id)) {
        std::cout << "[Rejected] Asset ID " << id << " already exists. Nothing changed.\n";
        return;
    }
    std::string name = readNonEmpty("Asset name: ");

    std::string loc;
    while (true) {
        loc = toUpperCopy(readNonEmpty("Location code (A-G): "));
        if (c.graph.hasNode(loc)) break;
        std::cout << "[Invalid location] '" << loc << "' is not a known location.\n";
    }

    std::string status = readLine("Status (Enter for " + DEFAULT_STATUS + "): ");
    if (status.empty()) status = DEFAULT_STATUS;

    Asset* asset = new Asset{id, name, loc, status};
    c.assets.push_back(asset);
    c.bst.insert(asset);
    c.hash.insert(asset);
    std::cout << "[Added] Asset " << id << " is now in both indexes.\n";
}

// Lookup: BST and hash on the same ID, with a timing comparison
void handleLookup(City& c) {
    int id = readIntInRange("Asset ID to look up: ", 1, MAX_INT);
    const Asset* viaBst = c.bst.search(id);
    const Asset* viaHash = c.hash.search(id);

    auto show = [](const char* label, const Asset* a) {
        std::cout << label;
        if (a)
            std::cout << "ID " << a->id << ", " << a->name << ", location " << a->location
                      << ", status " << a->status << "\n";
        else
            std::cout << "not found\n";
    };
    std::cout << "\n";
    show("BST lookup : ", viaBst);
    show("Hash lookup: ", viaHash);

    if (viaBst == nullptr && viaHash == nullptr) {
        std::cout << "Not found in either index.\n";
        return;
    }
    if (viaBst == viaHash)
        std::cout << "Both indexes returned the same record.\n";
    else
        std::cout << "[WARNING] The indexes returned different records.\n";
    std::cout << "Hash bucket for this ID: " << c.hash.bucketIndex(id) << " of "
              << c.hash.bucketCount() << "\n";

    const int REPEATS = 100000;
    std::size_t sink = 0;
    auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < REPEATS; ++i) sink = sink + (c.bst.search(id) != nullptr);
    auto t1 = std::chrono::steady_clock::now();
    for (int i = 0; i < REPEATS; ++i) sink = sink + (c.hash.search(id) != nullptr);
    auto t2 = std::chrono::steady_clock::now();

    double bstNs = std::chrono::duration<double, std::nano>(t1 - t0).count() / REPEATS;
    double hashNs = std::chrono::duration<double, std::nano>(t2 - t1).count() / REPEATS;
    std::cout << std::fixed << std::setprecision(1)
              << "Average time over " << REPEATS << " lookups: BST " << bstNs
              << " ns, hash " << hashNs << " ns (checksum " << sink << ")\n"
              << std::defaultfloat;
}

// Ordered listing
void handleOrderedListing(City& c) { c.bst.printInOrder(); }

// Request entry
void handleRequestEntry(City& c) {
    int reqId = readIntInRange("Request ID (1 or more): ", 1, MAX_INT);
    int assetId = readIntInRange("Asset ID: ", 1, MAX_INT);
    int urgency = readIntInRange("Urgency (1 to 5, 5 is highest): ", MIN_URGENCY, MAX_URGENCY);
    std::string desc = readLine("Description: ");

    ServiceRequest req{reqId, assetId, urgency, c.nextArrival, desc};
    std::string why;
    if (queueRequest(c, req, why))
        std::cout << "[Queued] Request R" << reqId << " (arrival " << req.arrivalOrder << ").\n";
    else
        std::cout << "[Rejected] " << why << ".\n";
}

// Queue preview: next request plus the full dispatch order (heap unchanged)
void handleQueuePreview(City& c) {
    if (c.heap.isEmpty()) {
        std::cout << "No pending requests.\n";
        return;
    }
    std::cout << "\nNext request to be served:\n";
    printRequestLine(c, *c.heap.peek());

    std::cout << "\nDispatch order (highest urgency first, earlier arrival breaks ties):\n";
    RequestHeap copy = c.heap;          // work on a copy so the real heap is unchanged
    ServiceRequest r{};
    int rank = 1;
    while (!copy.isEmpty()) {
        copy.removeTop(r);
        std::cout << " " << rank++ << ".";
        printRequestLine(c, r);
    }
}

// Route preview for the next pending request
void handleRoutePreview(City& c) {
    if (c.heap.isEmpty()) {
        std::cout << "No pending requests.\n";
        return;
    }
    ServiceRequest next = *c.heap.peek();
    std::cout << "\nNext request:\n";
    printRequestLine(c, next);
    if (!chooseDepot(c)) return;
    if (!showRoute(c, next))
        std::cout << "The request stays pending. Nothing was changed.\n";
}

// Dispatch: needs a route, removes the request, updates the asset status
void handleDispatch(City& c) {
    if (c.heap.isEmpty()) {
        std::cout << "No pending requests to dispatch.\n";
        return;
    }
    ServiceRequest next = *c.heap.peek();
    std::cout << "\nNext request:\n";
    printRequestLine(c, next);
    if (!chooseDepot(c)) return;

    if (!showRoute(c, next)) {
        std::cout << "[Kept pending] R" << next.requestID
                  << " was not dispatched because the crew cannot reach the asset.\n";
        return;
    }

    ServiceRequest removed{};
    if (!c.heap.removeTop(removed)) return;

    Asset* asset = c.hash.search(removed.assetID);
    asset->status = STATUS_DISPATCHED;

    std::cout << "[Dispatched] R" << removed.requestID << " removed from the queue.\n"
              << "Asset " << asset->id << " status is now " << asset->status << "\n"
              << "  BST  shows: " << c.bst.search(asset->id)->status << "\n"
              << "  Hash shows: " << c.hash.search(asset->id)->status << "\n";
}

// Sorted report: by name, then ID as the tie-breaker
void handleSortedReport(City& c) {
    std::vector<Asset*> list = c.bst.inOrderList();
    if (list.empty()) {
        std::cout << "No assets to report.\n";
        return;
    }
    sortByName(list);
    printAssetTable(list, "Asset Report (sorted by name, then ID)");
}

// Hash table buckets (shows the collision)
void handleHashBuckets(City& c) { c.hash.printBucketsWithCollisions(); }
struct SeedAsset {
    int id;
    std::string name;
    std::string location;
    std::string status;
};

struct SeedRequest {
    int id;
    int assetId;
    int urgency;
    std::string description;
};

void loadDemoData(City& c) {
    std::vector<std::pair<std::string, std::string>> locs;
    locs.push_back({"A", "Water District Yard"});
    locs.push_back({"B", "Valve Chamber"});
    locs.push_back({"C", "Meter Station"});
    locs.push_back({"D", "Reservoir Gate"});
    locs.push_back({"E", "Distribution Hub"});
    locs.push_back({"F", "Tank Site"});
    locs.push_back({"G", "Isolated Service Lane"});
    for (const auto& l : locs) {
        c.locations.push_back(l);
        c.graph.addNode(l.first);
    }

    std::vector<std::pair<std::string, std::string>> links;
    links.push_back({"A", "B"});
    links.push_back({"B", "C"});
    links.push_back({"C", "D"});
    links.push_back({"D", "E"});
    links.push_back({"E", "F"});
    links.push_back({"A", "E"});
    for (const auto& l : links) c.graph.addEdge(l.first, l.second);   // two-way

    std::vector<SeedAsset> assets;
    assets.push_back({1001, "Isolation Valve 1", "B", "Operational"});
    assets.push_back({1002, "Isolation Valve 2", "D", "Operational"});
    assets.push_back({1003, "Hydrant 1", "E", "Operational"});
    assets.push_back({1004, "Hydrant 2", "F", "Operational"});
    assets.push_back({1005, "Flow Meter 1", "C", "Operational"});
    assets.push_back({1006, "Flow Meter 2", "G", "Operational"});
    assets.push_back({1007, "Isolation Valve 3", "A", "Operational"});
    assets.push_back({1008, "Flow Meter 3", "C", "Operational"});
    assets.push_back({1009, "Hydrant 3", "D", "Operational"});
    assets.push_back({1012, "Flow Meter 4", "E", "Operational"});
    for (const SeedAsset& a : assets) {
        Asset* asset = new Asset{a.id, a.name, a.location, a.status};
        c.assets.push_back(asset);          // the collection owns the record
        if (!c.bst.insert(asset) || !c.hash.insert(asset))
            std::cerr << "Asset " << a.id << " could not be indexed.\n";
    }

    std::vector<SeedRequest> requests;
    requests.push_back({1, 1001, 5, "Major leak at valve cabinet"});
    requests.push_back({2, 1005, 2, "Scheduled meter reading"});
    requests.push_back({3, 1003, 4, "Hydrant pressure check"});
    requests.push_back({4, 1009, 4, "Hydrant flushing"});
    requests.push_back({5, 1004, 3, "Hydrant inspection"});
    requests.push_back({6, 1006, 2, "Scheduled meter reading at isolated lane"});
    int queued = 0;
    for (const SeedRequest& r : requests) {
        ServiceRequest req{r.id, r.assetId, r.urgency, c.nextArrival, r.description};
        std::string why;
        if (queueRequest(c, req, why))
            ++queued;
        else
            std::cerr << "Request R" << r.id << " skipped: " << why << ".\n";
    }

    std::cout << "Loaded " << c.assets.size() << " assets, " << queued << " requests, "
              << c.locations.size() << " locations, " << links.size() << " links.\n";
}

void printMenu() {
    std::cout << "\n=== SMART CITY MENU: Public Water Distribution ===\n"
              << " 1. Asset entry\n"
              << " 2. Lookup (BST and hash)\n"
              << " 3. Ordered listing (BST in-order)\n"
              << " 4. Request entry\n"
              << " 5. Queue preview\n"
              << " 6. Route preview\n"
              << " 7. Dispatch\n"
              << " 8. Sorted report\n"
              << " 9. Exit\n"
              << "10. Hash table buckets (collision demo)\n";
}

void runMenu(City& c) {
    bool running = true;
    while (running) {
        printMenu();
        int choice = readIntInRange("> ", 1, 10);
        switch (choice) {
            case 1:  handleAssetEntry(c);     break;
            case 2:  handleLookup(c);         break;
            case 3:  handleOrderedListing(c); break;
            case 4:  handleRequestEntry(c);   break;
            case 5:  handleQueuePreview(c);   break;
            case 6:  handleRoutePreview(c);   break;
            case 7:  handleDispatch(c);       break;
            case 8:  handleSortedReport(c);   break;
            case 9:  running = false;         break;
            case 10: handleHashBuckets(c);    break;
            default: break;
        }
    }
}
}

int main() {
    City city;
    loadDemoData(city);
    try {
        runMenu(city);
    } catch (const InputClosed&) {
        std::cout << "\nInput closed.\n";
    }
    std::cout << "Goodbye.\n";
    return 0;
}
