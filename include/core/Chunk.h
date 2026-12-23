//
// Created by Nemesis Verstraete on 22/12/2026.
//

#pragma once
#include <cstddef>
#include <cstdint>
#include <new>
#include <vector>

namespace archetium {
class Component;

class Chunk {
public:
    explicit Chunk(uint32_t entitySize);

    [[nodiscard]] bool full() const;
    [[nodiscard]] uint32_t getLatestEntityIndex() const { return latestEntityIndex; }
    [[nodiscard]] uint32_t incrementEntityIndex() { return latestEntityIndex++; }

    void* getEntity(uint32_t index);
    template<typename T>
    T* getComponent(const uint32_t index, const uint32_t componentOffset) {
        if (index >= latestEntityIndex || componentOffset + sizeof(T) > entitySize) return nullptr;

        void* ptr = entities.data() + index * entitySize + componentOffset;
        return std::launder(static_cast<T*>(ptr));
    }
private:
    static constexpr uint32_t chunkSize = 2 << 14; // 16 KB

    uint32_t entitySize;
    uint32_t entityCount;
    uint32_t latestEntityIndex = 0;
    std::vector<std::byte> entities;
};

}