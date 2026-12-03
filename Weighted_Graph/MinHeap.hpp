#ifndef MINHEAP_HPP
#define MINHEAP_HPP

#include <vector>
#include <utility>

class MinHeap {
private:
    std::vector<std::pair<double, int>> data;

    int getParent(int index) const;
    int getLeftChild(int index) const;
    int getRightChild(int index) const;

    void percolateUp(int index);
    void percolateDown(int index);

public:
    void insert(const std::pair<double, int>& val);
    std::pair<double, int> deleteMin();

    bool empty() const;
};

#endif