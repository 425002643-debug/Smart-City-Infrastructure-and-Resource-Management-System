#ifndef BST_H
#define BST_H

#include "asset.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

struct BSTNode {
    Asset* data;
    BSTNode* left;
    BSTNode* right;

    explicit BSTNode(Asset* asset)
        : data(asset), left(nullptr), right(nullptr) {}
};

class AssetBST {
private:
    BSTNode* root;
    size_t count;

    BSTNode* insertNode(BSTNode* node, Asset* asset, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            count++;
            return new BSTNode(asset);
        }

        if (asset->id < node->data->id) {
            node->left = insertNode(node->left, asset, inserted);
        } else if (asset->id > node->data->id) {
            node->right = insertNode(node->right, asset, inserted);
        } else {
            // Duplicate ID: do not modify the tree
            inserted = false;
        }
        return node;
    }

    Asset* searchNode(BSTNode* node, int id) const {
        if (node == nullptr) {
            return nullptr;
        }
        if (id == node->data->id) {
            return node->data;
        }
        if (id < node->data->id) {
            return searchNode(node->left, id);
        }
        return searchNode(node->right, id);
    }

    void collectInOrder(BSTNode* node, std::vector<Asset*>& result) const {
        if (node == nullptr) {
            return;
        }
        collectInOrder(node->left, result);
        result.push_back(node->data);
        collectInOrder(node->right, result);
    }

    void freeNodes(BSTNode* node) {
        if (node == nullptr) {
            return;
        }
        freeNodes(node->left);
        freeNodes(node->right);
        delete node;
    }

public:
    AssetBST() : root(nullptr), count(0) {}

    ~AssetBST() {
        freeNodes(root);
        root = nullptr;
        count = 0;
    }

    AssetBST(const AssetBST&) = delete;
    AssetBST& operator=(const AssetBST&) = delete;

    bool contains(int id) const {
        return searchNode(root, id) != nullptr;
    }
    bool insert(Asset* asset) {
        if (asset == nullptr || asset->id <= 0) {
            return false;
        }
        bool inserted = false;
        root = insertNode(root, asset, inserted);
        return inserted;
    }

    Asset* search(int id) const {
        return searchNode(root, id);
    }

    std::vector<Asset*> inOrderList() const {
        std::vector<Asset*> ordered;
        ordered.reserve(count);
        collectInOrder(root, ordered);
        return ordered;
    }

    void printInOrder() const {
        std::vector<Asset*> ordered = inOrderList();
        if (ordered.empty()) {
            std::cout << "[BST] No water distribution assets in tree.\n";
            return;
        }

        std::cout << "\n=== Water Distribution Assets (In-Order by ID) ===\n";
        std::cout << std::left
            << std::setw(8) << "ID"
            << std::setw(32) << "Name"
            << std::setw(10) << "Loc"
            << "Status\n";
        std::cout << std::string(64, '-') << "\n";

        for (const Asset* item : ordered) {
            std::cout << std::left
                << std::setw(8) << item->id
                << std::setw(32) << item->name
                << std::setw(10) << item->location
                << item->status << "\n";
        }
    }
    size_t size() const { return count; }
    bool empty() const { return count == 0; }
};

#endif // BST_H
