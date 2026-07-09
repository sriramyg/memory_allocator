#include "allocator.h"
#include <iostream>
#include <cassert>

using namespace std;

void testBasicAllocate()
{
    size_t poolSize = 1024;
    Allocator allocator(poolSize);

    void *a = allocator.allocate(100);

    bool gotMemory = a != nullptr;
    assert(gotMemory);

    cout << "testBasicAllocate passed" << '\n';
}

void testAllocateAndFree()
{
    size_t poolSize = 1024;
    Allocator allocator(poolSize);

    void *a = allocator.allocate(100);
    allocator.deallocate(a);

    void *b = allocator.allocate(100);

    bool reusedSameSpot = b == a;
    assert(reusedSameSpot);

    cout << "testAllocateAndFree passed" << '\n';
}

void testSplitting()
{
    size_t poolSize = 1024;
    Allocator allocator(poolSize);

    void *a = allocator.allocate(100);
    void *b = allocator.allocate(100);

    bool differentBlocks = a != b;
    assert(differentBlocks);

    cout << "testSplitting passed" << '\n';
}

void testCoalescing()
{
    size_t poolSize = 1024;
    Allocator allocator(poolSize);

    void *a = allocator.allocate(100);
    void *b = allocator.allocate(100);
    void *c = allocator.allocate(100);

    allocator.deallocate(a);
    allocator.deallocate(b);

    void *bigChunk = allocator.allocate(250);

    bool coalesceWorked = bigChunk != nullptr;
    assert(coalesceWorked);

    cout << "testCoalescing passed" << '\n';

    allocator.deallocate(c);
    allocator.deallocate(bigChunk);
}

void testOutOfMemory()
{
    size_t poolSize = 128;
    Allocator allocator(poolSize);

    void *a = allocator.allocate(1000);

    bool correctlyFailed = a == nullptr;
    assert(correctlyFailed);

    cout << "testOutOfMemory passed" << '\n';
}

void testFreeNullptr()
{
    size_t poolSize = 128;
    Allocator allocator(poolSize);

    allocator.deallocate(nullptr);

    cout << "testFreeNullptr passed" << '\n';
}

int main()
{
    testBasicAllocate();
    testAllocateAndFree();
    testSplitting();
    testCoalescing();
    testOutOfMemory();
    testFreeNullptr();

    return 0;
}