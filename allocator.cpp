#include "allocator.h"
#include <cstdlib>
#include <iostream>

using namespace std;

Allocator::Allocator(size_t poolSize)
{
    pool = malloc(poolSize);

    head = reinterpret_cast<BlockHeader *>(pool);

    size_t headerSize = sizeof(BlockHeader);
    size_t usableSize = poolSize - headerSize;

    head->size = usableSize;
    head->free = true;
    head->next = nullptr;
    head->prev = nullptr;
}

Allocator::~Allocator()
{
    free(pool);
}

void *Allocator::allocate(size_t size)
{
    BlockHeader *curr = head;

    while (curr != nullptr)
    {
        bool isFree = curr->free;
        bool bigEnough = curr->size >= size;

        if (isFree && bigEnough)
        {
            size_t leftoverSpace = curr->size - size;
            size_t headerSize = sizeof(BlockHeader);
            size_t minimumSplitSpace = headerSize + 1;

            bool worthSplitting = leftoverSpace >= minimumSplitSpace;

            if (worthSplitting)
            {
                char *currAsBytes = reinterpret_cast<char *>(curr);
                char *afterHeader = currAsBytes + headerSize;
                char *newBlockAddress = afterHeader + size;

                BlockHeader *newBlock = reinterpret_cast<BlockHeader *>(newBlockAddress);

                size_t newBlockSize = leftoverSpace - headerSize;
                newBlock->size = newBlockSize;
                newBlock->free = true;
                newBlock->next = curr->next;
                newBlock->prev = curr;

                if (curr->next != nullptr)
                {
                    curr->next->prev = newBlock;
                }

                curr->next = newBlock;
                curr->size = size;
            }

            curr->free = false;

            char *headerAddress = reinterpret_cast<char *>(curr);
            void *usableMemory = headerAddress + headerSize;

            return usableMemory;
        }

        curr = curr->next;
    }

    return nullptr;
}

void Allocator::deallocate(void *ptr)
{
    if (ptr == nullptr)
    {
        return;
    }

    size_t headerSize = sizeof(BlockHeader);

    char *ptrAsBytes = reinterpret_cast<char *>(ptr);
    char *headerAddress = ptrAsBytes - headerSize;
    BlockHeader *block = reinterpret_cast<BlockHeader *>(headerAddress);

    block->free = true;

    if (block->next != nullptr)
    {
        bool nextIsFree = block->next->free;

        if (nextIsFree)
        {
            BlockHeader *nextBlock = block->next;

            size_t mergedSize = block->size + headerSize;
            mergedSize = mergedSize + nextBlock->size;
            block->size = mergedSize;

            block->next = nextBlock->next;

            if (block->next != nullptr)
            {
                block->next->prev = block;
            }
        }
    }

    if (block->prev != nullptr)
    {
        bool prevIsFree = block->prev->free;

        if (prevIsFree)
        {
            BlockHeader *prevBlock = block->prev;

            size_t mergedSize = prevBlock->size + headerSize;
            mergedSize = mergedSize + block->size;
            prevBlock->size = mergedSize;

            prevBlock->next = block->next;

            if (prevBlock->next != nullptr)
            {
                prevBlock->next->prev = prevBlock;
            }
        }
    }
}

void Allocator::debugPrintBlocks() const
{
    BlockHeader *curr = head;
    int index = 0;

    while (curr != nullptr)
    {
        cout << "block" << index << ":size " << curr->size;

        if (curr->free)
        {
            cout << ":free yes" << '\n';
        }
        else
        {
            cout << ":free no" << '\n';
        }

        curr = curr->next;
        index = index + 1;
    }
}