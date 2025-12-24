#include "Allocator.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <cassert>

static constexpr std::size_t MIN_ORDER = 5;
static constexpr std::size_t MAX_ORDER = 24;

struct BuddyBlock {
    BuddyBlock* next;
    std::size_t order;
};

class BuddyAllocator final : public Allocator {
private:
    void* memory_;
    std::size_t memory_size_;
    std::size_t max_order_;
    BuddyBlock* free_lists_[MAX_ORDER + 1];

    static std::size_t block_size(std::size_t order) {
        return std::size_t(1) << order;
    }

    static std::size_t order_for_size(std::size_t size) {
        size += sizeof(BuddyBlock);
        std::size_t order = MIN_ORDER;
        std::size_t block = 1 << order;
        while (block < size) {
            block <<= 1;
            ++order;
        }
        return order;
    }

public:
    BuddyAllocator(void* memory, std::size_t memory_size)
        : memory_size_(memory_size) 
    {
        uintptr_t addr = reinterpret_cast<uintptr_t>(memory);
        uintptr_t aligned = (addr + ((1 << MAX_ORDER) - 1)) & ~((1 << MAX_ORDER) - 1);
        memory_ = reinterpret_cast<void*>(aligned);

        std::memset(free_lists_, 0, sizeof(free_lists_));

        max_order_ = MAX_ORDER;
        BuddyBlock* block = static_cast<BuddyBlock*>(memory_);
        block->next = nullptr;
        block->order = max_order_;
        free_lists_[max_order_] = block;
    }

    void* alloc(std::size_t size) override {
        std::size_t order = order_for_size(size);
        if (order > MAX_ORDER) return nullptr;

        std::size_t i = order;
        while (i <= MAX_ORDER && !free_lists_[i]) ++i;
        if (i > MAX_ORDER) return nullptr;

        BuddyBlock* block = free_lists_[i];
        free_lists_[i] = block->next;

        while (i > order) {
            --i;
            BuddyBlock* buddy = reinterpret_cast<BuddyBlock*>(
                reinterpret_cast<char*>(block) + block_size(i)
            );
            buddy->next = free_lists_[i];
            buddy->order = i;
            free_lists_[i] = buddy;
        }

        block->order = order;
        return reinterpret_cast<char*>(block) + sizeof(BuddyBlock);
    }

    void free(void* ptr) override {
        if (!ptr) return;

        BuddyBlock* block = reinterpret_cast<BuddyBlock*>(
            reinterpret_cast<char*>(ptr) - sizeof(BuddyBlock)
        );
        std::size_t order = block->order;

        uintptr_t mem_start = reinterpret_cast<uintptr_t>(memory_);
        uintptr_t mem_end   = mem_start + memory_size_;

        while (order <= MAX_ORDER) {
            std::size_t size = 1ULL << order;
            uintptr_t buddy_addr = reinterpret_cast<uintptr_t>(block) ^ size;

            if (buddy_addr < mem_start || buddy_addr >= mem_end) {

                block->next = free_lists_[order];
                free_lists_[order] = block;
                return;
            }

            BuddyBlock* buddy = reinterpret_cast<BuddyBlock*>(buddy_addr);

            BuddyBlock** curr = &free_lists_[order];
            bool buddy_found = false;

            while (*curr) {
                if (*curr == buddy) {
                    *curr = buddy->next;
                    buddy_found = true;
                    break;
                }
                curr = &(*curr)->next;
            }

            if (!buddy_found) {
                block->next = free_lists_[order];
                free_lists_[order] = block;
                return;
            }

            if (block > buddy) std::swap(block, buddy);
            ++order;
            block->order = order;
        }

        block->next = free_lists_[MAX_ORDER];
        free_lists_[MAX_ORDER] = block;
    }

    double usageFactor() const {
        size_t free_mem = 0;
        for (size_t i = MIN_ORDER; i <= MAX_ORDER; ++i) {
            for (BuddyBlock* b = free_lists_[i]; b; b = b->next) {
                free_mem += block_size(i);
            }
        }
        return static_cast<double>(memory_size_ - free_mem) / memory_size_;
    }
};
