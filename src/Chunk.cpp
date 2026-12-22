//
// Created by Nemesis Verstraete on 22/12/2026.
//

#include "../include/Chunk.h"

namespace archetium {
Chunk::Chunk(const uint32_t entitySize) : entitySize(entitySize) {
    entities.resize(chunkSize / entitySize);
}

}
