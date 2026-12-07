#ifndef MEMORYPOOL_ALLOCATOR_H
#define MEMORYPOOL_ALLOCATOR_H

#include <cstddef>
#include <array>
#include <iostream>

namespace Minecraft {

namespace Network {

/**
 *  @brief Whatever this is, I need to come up with a better data structure.
 */
template <typename T , size_t N = 2>
class MemoryPool {

    std::array<T, N> m_buf{};

public:

    bool returnContext(T* v) {
        
        size_t index = v - m_buf.data();

        m_buf[index].inUse = false;
        std::cout << "RETURN CONTEXT TO INDEX " << index << std::endl;

        return true;
    }

    bool AcquireContext(T*& out) {

        for(int i = 0; i < m_buf.size(); ++i) {
            if(!m_buf[i].inUse){
                std::cout << "acquired CONTEXT  INDEX " << i << std::endl;
                out = &m_buf[i];
                out->inUse = true;
                return true;
            }
        }
        return false;
    }
};


}

}
#endif