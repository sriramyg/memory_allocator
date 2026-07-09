#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <cstddef>

struct BlockHeader
{
    size_t size;
    bool free;
    BlockHeader *next;
    BlockHeader *prev;
};

class Allocator
{
public:
    explicit Allocator(size_t poolSize);
    ~Allocator();

    Allocator(const Allocator &) = delete;
    Allocator &operator=(const Allocator &) = delete;

    void *allocate(size_t size);
    void deallocate(void *ptr);

    void debugPrintBlocks() const;

private:
    void *pool;
    BlockHeader *head;
};

#endif