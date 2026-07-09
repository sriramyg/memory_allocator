#include "allocator.h"
#include <iostream>

using namespace std;

int main()
{
    size_t poolSize = 1024;
    Allocator allocator(poolSize);

    cout << "pool created, size:" << poolSize << '\n';
    allocator.debugPrintBlocks();

    void *a = allocator.allocate(100);
    cout << "allocated 100 bytes for a" << '\n';
    allocator.debugPrintBlocks();

    void *b = allocator.allocate(200);
    cout << "allocated 200 bytes for b" << '\n';
    allocator.debugPrintBlocks();

    allocator.deallocate(a);
    cout << "freed a" << '\n';
    allocator.debugPrintBlocks();

    void *c = allocator.allocate(50);
    cout << "allocated 50 bytes for c, should reuse a's space" << '\n';
    allocator.debugPrintBlocks();

    allocator.deallocate(b);
    allocator.deallocate(c);
    cout << "freed b and c" << '\n';
    allocator.debugPrintBlocks();

    return 0;
}