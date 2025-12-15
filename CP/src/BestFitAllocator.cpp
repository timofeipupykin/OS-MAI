#include "Allocator.hpp"

struct BlockHeader {
    std::size_t size;
    bool free;
    BlockHeader* next;
};


class BestFitAllocator final : public Allocator {
private:
    static constexpr std::size_t MIN_SPLIT = 8;

    void* memory_;
    std::size_t memory_size_;
    BlockHeader* head_;

    static void* payload(BlockHeader* b) {
        return reinterpret_cast<char*>(b) + sizeof(BlockHeader);
    }

    static BlockHeader* header(void* p) {
        return reinterpret_cast<BlockHeader*>(
            reinterpret_cast<char*>(p) - sizeof(BlockHeader)
        );
    }

    void split(BlockHeader* block, std::size_t size) {
        if (block->size < size + sizeof(BlockHeader) + MIN_SPLIT) return;

        auto* next = reinterpret_cast<BlockHeader*>(
            reinterpret_cast<char*>(block) + sizeof(BlockHeader) + size
        );

        next->size = block->size - size - sizeof(BlockHeader);
        next->free = true;
        next->next = block->next;

        block->size = size;
        block->next = next;
    }

    void join() {
        for (auto* curr = head_; curr && curr->next; ) {
            if (curr->free && curr->next->free) {
                curr->size += sizeof(BlockHeader) + curr->next->size;
                curr->next = curr->next->next;
            } else {
                curr = curr->next;
            }
        }
    }

public:
    BestFitAllocator(void* memory, std::size_t memory_size)
        : memory_(memory), memory_size_(memory_size) {

        head_ = static_cast<BlockHeader*>(memory_);
        head_->size = memory_size_ - sizeof(BlockHeader);
        head_->free = true;
        head_->next = nullptr;
    }

    void* alloc(std::size_t size) override {
        BlockHeader* best = nullptr;

        for (auto* curr = head_; curr; curr = curr->next) {
            if (curr->free && curr->size >= size) {
                if (!best || curr->size < best->size)
                    best = curr;
            }
        }

        if (!best)
            return nullptr;

        if (best->size >= size + sizeof(BlockHeader) + MIN_SPLIT) {
            split(best, size);
        }

        best->free = false;
        return payload(best);
    }

    void free(void* ptr) override {
        if (!ptr) return;

        auto* block = header(ptr);
        block->free = true;
        join();
    }

    double usageFactor() const {
        size_t used = 0;
        for (auto* curr = head_; curr; curr = curr->next) {
            if (!curr->free) used += curr->size;
        }
        return static_cast<double>(used) / memory_size_;
    }

};
