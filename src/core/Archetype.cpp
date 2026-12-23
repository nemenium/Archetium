//
// Created by Nemesis Verstraete on 22/12/2026.
//

#include "../../include/core/Archetype.h"

#include <ranges>

namespace archetium {

Archetype::Archetype(const uint32_t entitySize, IndexHash<std::pair<uint32_t, std::size_t>> typeHashes,
    uint32_t archetypeTypeHash, uint32_t currentOffset) : archetypeTypeHash(archetypeTypeHash),
    currentOffset(currentOffset), typeHashes(std::move(typeHashes)), entitySize(entitySize) {
    chunks.emplace_back(entitySize);
}

ArchetypeEntityID Archetype::add(const uint32_t availableEntityIndex) {
    if (!freeIds.empty()) {
        ArchetypeEntityID id = freeIds.back();
        freeIds.pop_back();

        auto* entityIndex = chunks[id.chunk].getComponent<uint32_t>(id.chunkIndex, 0);
        if (entityIndex == nullptr) throw std::runtime_error("Archetium: An unexpected error occurred while creating an entity!");

        id.id = {availableEntityIndex, 1};
        *entityIndex = availableEntityIndex;
        return id;
    }

    // Adds a chunk if there aren't any free left
    const uint32_t chunkIndex = chunks.back().full() ? addChunk() : chunks.size() - 1;
    auto& chunk = chunks[chunkIndex];
    const uint32_t insideChunkIndex = chunk.incrementEntityIndex();
    auto* id = chunk.getComponent<uint32_t>(insideChunkIndex, 0);

    // panic
    if (id == nullptr) throw std::runtime_error("Archetium: An unexpected error occurred while creating an entity!");

    *id = availableEntityIndex;

    return {{availableEntityIndex, 1}, chunkIndex, insideChunkIndex};
}

ArchetypeEntityID Archetype::addFromExisting(const EntityID id, void *data, const std::size_t previousSize) {
    const auto archetypeId = findFreeChunk(id);

    // Copies the components onto the new entities memory without the size of the entities index
    void* ptr = chunks[archetypeId.chunk].getEntity(archetypeId.chunkIndex);
    std::memcpy(static_cast<char*>(ptr) + sizeof(uint32_t), static_cast<char *>(data) + sizeof(uint32_t), previousSize - sizeof(uint32_t));

    // Copy the new entity index too
    std::memcpy(ptr, &archetypeId.id.index, sizeof(uint32_t));

    return archetypeId;
}

ArchetypeEntityID Archetype::addFromRemovedExisting(const EntityID id, void *data, const uint32_t avoidIndexBytes,
        const std::size_t avoidSize, const std::size_t previousSize) {
    const auto archetypeId = findFreeChunk(id);

    if (avoidIndexBytes < sizeof(uint32_t) || avoidIndexBytes + avoidSize > previousSize)
        throw std::runtime_error("Archetium: An unexpected error occurred while copying the entities data!");

    void* ptr = chunks[archetypeId.chunk].getEntity(archetypeId.chunkIndex);
    auto dst = static_cast<char*>(ptr) + sizeof(uint32_t);
    auto src = static_cast<char*>(data) + sizeof(uint32_t);

    const std::size_t frontSize = avoidIndexBytes - sizeof(uint32_t);
    if (frontSize > 0) {
        std::memcpy(dst, src, frontSize);
    }

    const std::size_t backSize = previousSize - (avoidIndexBytes + avoidSize);
    if (backSize > 0) {
        std::memcpy(dst + frontSize, src + frontSize + avoidSize, backSize);
    }

    std::memcpy(ptr, &archetypeId.id.index, sizeof(uint32_t));

    return archetypeId;
}

void* Archetype::getEntity(const uint32_t chunk, const uint32_t chunkIndex) {
    return chunks[chunk].getEntity(chunkIndex);
}
void Archetype::remove(const ArchetypeEntityID id) {
    // check if invalid
    if (id.chunk >= chunks.size() || chunks[id.chunk].getLatestEntityIndex() < id.chunkIndex) return;
    freeIds.emplace_back(id);
}

uint32_t Archetype::addChunk() {
    const uint32_t index = chunks.size();
    chunks.emplace_back(entitySize);
    return index;
}

ArchetypeEntityID Archetype::findFreeChunk(const EntityID id) {
    ArchetypeEntityID archetypeId{};
    archetypeId.id = id;
    if (!freeIds.empty()) {
        archetypeId = freeIds.back();
        freeIds.pop_back();
    } else {
        if (chunks.back().full()) addChunk();
        const uint32_t chunkIndex = chunks.size() - 1;
        archetypeId.chunk = chunkIndex;
        archetypeId.chunkIndex = chunks[chunkIndex].incrementEntityIndex();
    }
    return archetypeId;
}

}