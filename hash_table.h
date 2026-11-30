#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "asset.h"
#include <cmath>
#include <iostream>
#include <vector>

struct HashNode {
    Asset* data;
    HashNode* next;

    explicit HashNode(Asset* asset)
        : data(asset), next(nullptr) {}
};

class AssetHashTable {
private:
    std::vector<HashNode*> buckets;
    size_t capacity;
    size_t count;

    size_t computeBucket(int id) const {
        return static_cast<size_t>(std::abs(id)) % capacity;
    }

public:
    explicit AssetHashTable(size_t bucketCapacity = 11)
        : buckets(bucketCapacity == 0 ? 11 : bucketCapacity, nullptr),
        capacity(bucketCapacity == 0 ? 11 : bucketCapacity),
        count(0) {}

    ~AssetHashTable() {
        for (size_t i = 0; i < capacity; ++i) {
            HashNode* current = buckets[i];
            while (current != nullptr) {
                HashNode* nextNode = current->next;
                delete current;
                current = nextNode;
            }
            buckets[i] = nullptr;
        }
        count = 0;
    }
    AssetHashTable(const AssetHashTable&) = delete;
    AssetHashTable& operator=(const AssetHashTable&) = delete;

    size_t bucketIndex(int id) const {
        return computeBucket(id);
    }

    bool contains(int id) const {
        return search(id) != nullptr;
    }

    bool insert(Asset* asset) {
        if (asset == nullptr || asset->id <= 0) {
            return false;
        }

        size_t idx = computeBucket(asset->id);
        HashNode* current = buckets[idx];
        while (current != nullptr) {
            if (current->data->id == asset->id) {
                // Duplicate ID: reject without changing the bucket
                return false;
            }
            current = current->next;
        }

        HashNode* newNode = new HashNode(asset);
        newNode->next = buckets[idx];
        buckets[idx] = newNode;
        count++;
        return true;
    }

    Asset* search(int id) const {
        size_t idx = computeBucket(id);
        HashNode* current = buckets[idx];
        while (current != nullptr) {
            if (current->data->id == id) {
                return current->data;
            }
            current = current->next;
        }
        return nullptr;
    }

    void printBucketsWithCollisions() const {
        std::cout << "\n=== Hash Table Buckets (Capacity = " << capacity << ") ===\n";
        bool hasCollision = false;

        for (size_t i = 0; i < capacity; ++i) {
            if (buckets[i] == nullptr) {
                continue;
            }

            std::cout << "Bucket [" << i << "]: ";
            HashNode* current = buckets[i];
            size_t chainLength = 0;

            while (current != nullptr) {
                std::cout << "[" << current->data->id << ": " << current->data->name << "]";
                if (current->next != nullptr) {
                    std::cout << " -> ";
                }
                current = current->next;
                chainLength++;
            }

            if (chainLength > 1) {
                std::cout << " <-- COLLISION (" << chainLength << " keys)";
                hasCollision = true;
            }
            std::cout << "\n";
        }

        if (!hasCollision) {
            std::cout << "No multi-key collisions in current dataset.\n";
        }
    }

    size_t size() const { return count; }
    size_t bucketCount() const { return capacity; }
    bool empty() const { return count == 0; }
};

#endif // HASH_TABLE_H
