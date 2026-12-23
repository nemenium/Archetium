//
// Created by Nemesis Verstraete on 22/12/2026.
//

#include "../../include/core/Chunk.h"

#include <chrono>
#include <new>

namespace archetium {

Chunk::Chunk(const uint32_t entitySize) : entitySize(entitySize), entityCount(chunkSize / entitySize) {
    entities.resize(entityCount * entitySize);
}

bool Chunk::full() const {
    return latestEntityIndex >= entityCount;
}

void* Chunk::getEntity(const uint32_t index) {
    if (index >= entityCount) return nullptr;
    return entities.data() + index * entitySize;
}

}