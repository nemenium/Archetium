// Created by Nemesis Verstraete on 22/12/2026.

#pragma once
#include <cstddef>
#include <cstdint>
#include <source_location>
#include <string_view>

namespace archetium {

constexpr std::size_t fnv1a(const std::string_view string) {
    std::uint64_t hash = 14695981039346656037ULL;
    for (const char c : string) {
        hash = (hash ^ static_cast<std::uint64_t>(c)) * 1099511628211ULL;
    }
    return hash;
}

template<typename T>
constexpr std::size_t hashType() noexcept {
    const std::string_view typeName = std::source_location::current().function_name();
    return fnv1a(typeName);
}

}