#include "Order.hpp"
#include <cstddef>

struct Node {
    Order data={};
    int prev=0;
    int next=0;
    Node() = default;
};

class MemoryPool {
private:
    Node* pool;
    int free=0;
    size_t capacity;
public:
    MemoryPool(size_t capacity) : capacity(capacity) {
        pool = new Node[capacity];

        pool[free].prev = -1;
        for (int i = 0; i < capacity-1; i++) {
            pool[i].next = i+1;
            pool[i].prev = i-1;
        }
        pool[capacity-1].next = -1;
    }

    MemoryPool(const MemoryPool&) = delete;
    MemoryPool& operator=(const MemoryPool&) = delete;
};