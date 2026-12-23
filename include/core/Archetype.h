//
// Created by Nemesis Verstraete on 22/12/2026.
//

#pragma once
#include <cstdint>
#include <unordered_map>
#include <vector>

#include "Chunk.h"
#include "Entity.h"
#include "Hash.h"

namespace archetium {

template<typename T>
using IndexHash = std::unordered_map<std::size_t, T>;

struct ArchetypeEntityID {
    EntityID id;
    uint32_t chunk;
    uint32_t chunkIndex;
};

class Archetype {
public:
    explicit Archetype(uint32_t entitySize, IndexHash<std::pair<uint32_t, std::size_t>> typeHashes, uint32_t archetypeTypeHash, uint32_t currentOffset);

    ArchetypeEntityID add(uint32_t availableEntityIndex);
    ArchetypeEntityID addFromExisting(EntityID id, void* data, std::size_t previousSize);
    ArchetypeEntityID addFromRemovedExisting(EntityID id, void* data, uint32_t avoidIndexBytes, std::size_t avoidSize, std::size_t previousSize);

    void* getEntity(uint32_t chunk, uint32_t chunkIndex);
    template<typename Component>
    Component* getComponent(uint32_t chunk, uint32_t chunkIndex);

    void remove(ArchetypeEntityID id);
private:
    uint32_t addChunk();

    ArchetypeEntityID findFreeChunk(EntityID id);

    uint32_t archetypeTypeHash;
    uint32_t currentOffset;
    IndexHash<std::pair<uint32_t, std::size_t>> typeHashes; // Hash -> index (in bytes) of component and size
    // this is done so the next inserted type doesn't need to know the type of the previous one when inserting

    std::vector<ArchetypeEntityID> freeIds;

    uint32_t entitySize;
    std::vector<Chunk> chunks;

    friend class World;
};

template<typename Component>
Component* Archetype::getComponent(const uint32_t chunk, const uint32_t chunkIndex) {
    if (chunk >= chunks.size()) return nullptr;
    const auto it = typeHashes.find(hashType<Component>());
    if (it == typeHashes.end()) return nullptr;
    return chunks[chunk].getComponent<Component>(chunkIndex, it->second.first);
}

}