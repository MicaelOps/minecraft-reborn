#ifndef MEMORYPOOL_ALLOCATOR_H
#define MEMORYPOOL_ALLOCATOR_H

#include <cstddef>
#include <array>

namespace Minecraft {

namespace Network {

/**
 *  @brief A simple ring buffer container.
 */
template <typename T , size_t N = 2>
class MemoryPool {

    static_assert((N & (N - 1)) == 0);
    std::array<T, N> buf_{};
    std::size_t head_ = 0, tail_ = N; 

public:

    bool returnContext(T* v) {
        if (tail_ - head_ == N) return false;
        buf_[tail_++ & (N - 1)] = *v;
        return true;
    }

    bool AcquireContext(T*& out) {
        if (tail_ == head_) return false;
        out = &buf_[head_++ & (N - 1)];
        return true;
    }
};


}

}
#endif