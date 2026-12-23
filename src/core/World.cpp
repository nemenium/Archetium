//
// Created by Nemesis Verstraete on 22/12/2026.
//

#include "../../include/core/World.h"

#include <ranges>

namespace archetium {

EntityID World::spawn() {
    // hash the type
    constexpr std::size_t beginHash = hashType<uint32_t>();

    // find suitable archetype for entity
    const auto it = archetypeHashes.find(beginHash);
    uint32_t archetypeIndex = 0;
    if (it == archetypeHashes.end()) {
        archetypeIndex = addArchetype(sizeof(uint32_t), sizeof(uint32_t),
            {{beginHash, {0, sizeof(uint32_t)}}});
    } else {
        archetypeIndex = it->second;
    }

    // create new entity inside archetype
    const uint32_t availableEntityIndex = entities.size();
    const ArchetypeEntityID archetypeId = archetypes[archetypeIndex].add(availableEntityIndex);

    // Create new entity inside the entity list or change it.
    if (archetypeId.id.index == availableEntityIndex) {
        entities.emplace_back(archetypeId.id.version, archetypeIndex, archetypeId.chunk, archetypeId.chunkIndex);
        entities[archetypeId.id.index].version = archetypeId.id.version;
    } else {
        auto& [version, archetype, chunk, chunkIndex] = entities[archetypeId.id.index];
        version = archetypeId.id.version;
        archetype = archetypeIndex;
        chunk = archetypeId.chunk;
        chunkIndex = archetypeId.chunkIndex;
    }

    return archetypeId.id;
}

void World::destroy(const EntityID id) {
    // It's an older version or the id is invalid
    if (checkId(id)) return;
    auto& entity = entities[id.index];
    auto& archetype = archetypes[entity.archetype];
    archetype.remove({id, entity.chunk, entity.chunkIndex});
    freeEntities.emplace_back(id.index);
    entity.archetype = UINT32_MAX;
}

uint32_t World::addArchetype(const uint32_t entitySize, const uint32_t currentOffset, IndexHash<std::pair<uint32_t, std::size_t>> typeHashes) {
    uint32_t hash = 0;
    uint32_t index = archetypes.size();

    // Generate hash from all the types
    for (const auto& type: typeHashes | std::views::keys) {
        hash += type;
    }

    archetypes.emplace_back(entitySize, std::move(typeHashes), hash, currentOffset);
    archetypeHashes.emplace(hash, index);

    return index;
}

}