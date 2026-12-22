//
// Created by Nemesis Verstraete on 22/12/2026.
//

#pragma once
#include <vector>

namespace archetium {
class Component;

class Chunk {
public:
    explicit Chunk(uint32_t entitySize);
private:
    static constexpr uint32_t chunkSize = 2 << 14; // 16 KB

    uint32_t entitySize;
    std::vector<std::byte> entities;
};

}
