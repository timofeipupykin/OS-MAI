#include "Allocator.hpp"

template<typename T>
class STLAllocator {
    Allocator* allocator_;

public:
    using value_type = T;

    explicit STLAllocator(Allocator* alloc) : allocator_(alloc) {}

    template<typename U>
    STLAllocator(const STLAllocator<U>& other) noexcept : allocator_(other.getAllocator()) {}

    T* allocate(std::size_t n) {
        return static_cast<T*>(allocator_->alloc(n * sizeof(T)));
    }

    void deallocate(T* p, std::size_t) {
        allocator_->free(p);
    }

    template<typename U>
    bool operator==(const STLAllocator<U>& other) const noexcept { return allocator_ == other.allocator_; }

    template<typename U>
    bool operator!=(const STLAllocator<U>& other) const noexcept { return !(*this == other); }

    // добавляем публичный геттер
    Allocator* getAllocator() const { return allocator_; }

    // делаем STLAllocator<U> другом, чтобы можно было копировать
    template<typename U> friend class STLAllocator;
};
