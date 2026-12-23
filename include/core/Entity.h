//
// Created by Nemesis Verstraete on 22/12/2026.
//

#pragma once
#include <cstdint>

namespace archetium {

struct EntityID {
    uint32_t index;
    uint32_t version;
};

struct SpecificEntityID {
    uint32_t version;
    uint32_t archetype; // is max when dead
    uint32_t chunk;
    uint32_t chunkIndex;
};

}