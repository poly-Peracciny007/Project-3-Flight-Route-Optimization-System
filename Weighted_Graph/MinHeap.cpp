#include "MinHeap.hpp"
#include <iostream>
#include <stdexcept>
#include <utility>

// Returns the parent's index.
int MinHeap::getParent(int index) const {
    if (index <= 0 || index >= data.size()) {
        return -1;
    }

    return (index - 1) / 2;
}

// Returns the left child's index.
int MinHeap::getLeftChild(int index) const {
    int child = 2 * index + 1;

    if (child >= data.size()) {
        return -1;
    }

    return child;
}

// Returns the right child's index.
int MinHeap::getRightChild(int index) const {
    int child = 2 * index + 2;

    if (child >= data.size()) {
        return -1;
    }

    return child;
}

// Moves an inserted element upward until the heap property is restored.
void MinHeap::percolateUp(int index) {
    while (getParent(index) != -1 &&
           data[getParent(index)] > data[index]) {

        std::swap(data[index], data[getParent(index)]);

        index = getParent(index);
    }
}

// Moves the root downward until the heap property is restored.
void MinHeap::percolateDown(int index) {
    while (true) {
        int smallest = index;

        int left = getLeftChild(index);
        int right = getRightChild(index);

        if (left != -1 && data[left] < data[smallest]) {
            smallest = left;
        }

        if (right != -1 && data[right] < data[smallest]) {
            smallest = right;
        }

        if (smallest == index) {
            break;
        }

        std::swap(data[index], data[smallest]);

        index = smallest;
    }
}

// Adds an element and restores the min-heap structure.
void MinHeap::insert(const std::pair<double, int>& val) {
    data.push_back(val);

    percolateUp(data.size() - 1);
}

// Removes and returns the element with the smallest priority.
std::pair<double, int> MinHeap::deleteMin() {
    if (data.empty()) {
        throw std::out_of_range("deleteMin: empty heap");
    }

    std::pair<double, int> result = data[0];

    data[0] = data.back();
    data.pop_back();

    if (!data.empty()) {
        percolateDown(0);
    }

    return result;
}

// Checks whether the heap is empty.
bool MinHeap::empty() const {
    return data.empty();
}