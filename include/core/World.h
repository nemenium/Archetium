//
// Created by Nemesis Verstraete on 22/12/2026.
//

#pragma once
#include <cstdint>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

#include "Archetype.h"
#include "Entity.h"
#include "Hash.h"

namespace archetium {

class World {
public:
    EntityID spawn();
    void destroy(EntityID id);

    template<typename Component>
    Component* add(EntityID id);
    template<typename Component>
    Component* add(EntityID id, const Component& component);

    template<typename Component>
    void set(EntityID id, const Component& component);
    template<typename Component>
    Component* get(EntityID id);

    template<typename Component>
    void remove(EntityID id);
private:
    uint32_t addArchetype(uint32_t entitySize, uint32_t currentOffset, IndexHash<std::pair<uint32_t, std::size_t>> typeHashes);
    // true == invalid
    [[nodiscard]] bool checkId(EntityID id) const {
        if (id.index >= entities.size()) return true;
        const auto& entity = entities[id.index];
        return id.version != entity.version || entity.archetype == UINT32_MAX;
    }

    IndexHash<uint32_t> archetypeHashes; // hash -> index

    std::vector<Archetype> archetypes;
    std::vector<uint32_t> freeEntities;
    std::vector<SpecificEntityID> entities;
};

template<typename Component>
Component* World::add(const EntityID id) {
    if constexpr (std::is_trivially_copyable_v<Component>)
        static_assert("Archetium: Component isn't trivially copyable!");
    if (checkId(id)) return nullptr;

    auto& entity = entities[id.index];
    auto& oldArchetype = archetypes[entity.archetype];

    constexpr std::size_t typeHash = hashType<Component>();
    const std::size_t newHash = oldArchetype.archetypeTypeHash + typeHash;
    const auto it = archetypeHashes.find(newHash);

    uint32_t archetypeIndex = 0;
    if (it == archetypeHashes.end()) {
        auto typeHashes = oldArchetype.typeHashes;
        typeHashes.emplace(typeHash, std::pair{oldArchetype.currentOffset, sizeof(Component)});

        archetypeIndex = addArchetype(oldArchetype.entitySize + sizeof(Component),
            oldArchetype.currentOffset + sizeof(Component), std::move(typeHashes));
    } else {
        archetypeIndex = it->second;
    }

    auto& archetype = archetypes[archetypeIndex];
    auto& secondeOldArchetype = archetypes[entity.archetype]; // The OLD-OLD archetype would now be dangling.
    const auto newId = archetype.addFromExisting(id, secondeOldArchetype.getEntity(entity.chunk, entity.chunkIndex), secondeOldArchetype.entitySize);
    secondeOldArchetype.remove({id, entity.chunk, entity.chunkIndex});

    entity.archetype = archetypeIndex;
    entity.chunk = newId.chunk;
    entity.chunkIndex = newId.chunkIndex;

    return archetype.getComponent<Component>(entity.chunk, entity.chunkIndex);
}

template<typename Component>
Component* World::add(const EntityID id, const Component& component) {
    if constexpr (std::is_trivially_copyable_v<Component>)
        static_assert("Archetium: Component isn't trivially copyable!");
    auto* ptr = add<Component>(id);
    if (ptr) *ptr = component;
    return ptr;
}

template<typename Component>
void World::set(const EntityID id, const Component& component) {
    if constexpr (std::is_trivially_copyable_v<Component>)
        static_assert("Archetium: Component isn't trivially copyable!");
    auto* componentPtr = get<Component>(id);
    if (componentPtr) *componentPtr = component;
}

template<typename Component>
Component* World::get(const EntityID id) {
    if constexpr (std::is_trivially_copyable_v<Component>)
        static_assert("Archetium: Component isn't trivially copyable!");
    if (checkId(id)) return nullptr;
    const auto& entity = entities[id.index];
    auto& archetype = archetypes[entity.archetype];

    return archetype.getComponent<Component>(entity.chunk, entity.chunkIndex);
}

template<typename Component>
void World::remove(const EntityID id) {
    if constexpr (std::is_trivially_copyable_v<Component>)
        static_assert("Archetium: Component isn't trivially copyable!");
    if (checkId(id)) return;
    auto& entity = entities[id.index];
    const uint32_t oldArchetypeIndex = entity.archetype;
    const uint32_t oldChunk = entity.chunk;
    const uint32_t oldChunkIndex = entity.chunkIndex;
    const auto& oldArchetype = archetypes[oldArchetypeIndex];

    constexpr std::size_t typeHash = hashType<Component>();
    const auto itAvoid = oldArchetype.typeHashes.find(typeHash);
    if (itAvoid == oldArchetype.typeHashes.end())
        throw std::runtime_error("Archetium: An unexpected error occurred while trying to remove a component from an entity.");

    const uint32_t componentOffset = itAvoid->second.first;
    const std::size_t componentSize = itAvoid->second.second;
    const std::size_t newHash = oldArchetype.archetypeTypeHash - typeHash;

    uint32_t archetypeIndex = 0;
    const auto archetypeIt = archetypeHashes.find(newHash);
    if (archetypeIt == archetypeHashes.end()) {
        auto typeHashes = oldArchetype.typeHashes;
        typeHashes.erase(typeHash);
        for (auto& [hash, layout] : typeHashes) {
            if (layout.first > componentOffset) layout.first -= componentSize;
        }

        archetypeIndex = addArchetype(oldArchetype.entitySize - componentSize,
            oldArchetype.currentOffset - componentSize, std::move(typeHashes));
    } else {
        archetypeIndex = archetypeIt->second;
    }

    auto& sourceArchetype = archetypes[oldArchetypeIndex];
    auto& newArchetype = archetypes[archetypeIndex];

    const auto archetypeId = newArchetype.addFromRemovedExisting(id,
        sourceArchetype.getEntity(oldChunk, oldChunkIndex), componentOffset,
        componentSize, sourceArchetype.entitySize);

    entity.archetype = archetypeIndex;
    entity.chunk = archetypeId.chunk;
    entity.chunkIndex = archetypeId.chunkIndex;

    sourceArchetype.remove({id, oldChunk, oldChunkIndex});
}

}