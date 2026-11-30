#ifndef REQUEST_HEAP_H
#define REQUEST_HEAP_H

#include <iostream>
#include <vector>
#include <string>
#include <utility>

using namespace std;

// ========== Structure for a service request ==========
struct ServiceRequest {
    int requestID;
    int assetID;
    int urgency;
    int arrivalOrder;

    string description;
};

// ========== Binary Max Heap for prioritizing service requests ==========
class RequestHeap {
private:
    vector<ServiceRequest> heap;

    bool hasHigherPriority(const ServiceRequest& a,
        const ServiceRequest& b) const {

        // ========== Higher urgency comes first ==========
        if (a.urgency != b.urgency) {
            return a.urgency > b.urgency;
        }

        // ========== Earlier arrival comes first if urgency is equal ==========
        return a.arrivalOrder < b.arrivalOrder;
    }

    // ========== Move a newly inserted request upward ==========
    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (hasHigherPriority(heap[index], heap[parent])) {
                swap(heap[index], heap[parent]);
                index = parent;
            } else {
                break;
            }
        }
    }

    // ========== Move the root downward after removal ==========
    void siftDown(int index) {
        int size = static_cast<int>(heap.size());

        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int highest = index;

            if (left < size &&
                hasHigherPriority(heap[left], heap[highest])) {
                highest = left;
            }

            if (right < size &&
                hasHigherPriority(heap[right], heap[highest])) {
                highest = right;
            }

            if (highest == index) {
                break;
            }

            swap(heap[index], heap[highest]);
            index = highest;
        }
    }

public:

    // ========== Insert a new service request ==========
    bool insert(const ServiceRequest& request) {

        if (request.urgency < 1 || request.urgency > 5) {
            cout << "Invalid urgency level! Use 1 to 5.\n";
            return false;
        }
        heap.push_back(request);

        siftUp(static_cast<int>(heap.size()) - 1);

        return true;
    }

    // ========== Display the highest-priority request ==========
    const ServiceRequest* peek() const {
        if (heap.empty()) {
            return nullptr;
        }

        return &heap[0];
    }

    bool removeTop(ServiceRequest& removedRequest) {

        if (heap.empty()) {
            cout << "No pending requests.\n";
            return false;
        }

        removedRequest = heap[0];

        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty()) {
            siftDown(0);
        }

        return true;
    }

    // ========== Display all pending requests ==========
    void displayHeap() const {

        if (heap.empty()) {
            cout << "No pending requests.\n";
            return;
        }
        cout << "\n===== PENDING SERVICE REQUESTS =====\n";

        for (const auto& request : heap) {
            cout << "Request ID: R" << request.requestID << endl;
            cout << "Asset ID: " << request.assetID << endl;
            cout << "Description: " << request.description << endl;
            cout << "Urgency: " << request.urgency << endl;
            cout << "Arrival Order: " << request.arrivalOrder << endl;
            cout << "-----------------------------------\n";
        }
    }

    bool isEmpty() const {
        return heap.empty();
    }

    int size() const {
        return static_cast<int>(heap.size());
    }

    void clear() {
        heap.clear();
    }
};

#endif
