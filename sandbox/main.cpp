//
// Created by Nemesis Verstraete on 22/12/2026.
//

#include <chrono>
#include <numeric>
#include <print>
#include <ranges>

#include "../include/core/Archetium.h"
#include "Components.h"
#include "../include/core/World.h"


using namespace archetium;

void function() {

}

void regularText() {
    World world;

    // camera
    const auto camera = world.spawn();
    world.add<Transform>(camera, {
        {0, 0, 0},
        {0, 0, 0},
        {1, 1, 1}
    });
    auto* component = world.add<Camera>(camera);
    component->FOV = 1;
    component->perspective = CameraPerspective::Orthographic;

    // logic
    const auto logic = world.spawn();
    auto script = []() {
        std::println("I am running!");

        // do work
        int a = 1;
        int b = 1;
        std::println("{} + {} = {}", a, b, a + b);

        std::println("Finished!");
    };
    world.add<Script>(logic, {script});

    const auto* transform = world.get<Transform>(camera);
    const auto rubbish = world.spawn();
    world.add<Transform>(rubbish, *transform);
    world.remove<Transform>(rubbish);

    world.destroy(camera);
    world.destroy(rubbish);
    world.destroy(logic);
}

void stressTest() {
    World world;

    auto start = std::chrono::steady_clock::now();

    for (auto _ : std::ranges::views::iota(0, 10000)) {
        const auto entity = world.spawn();
        world.add<Script>(entity, { &function });
        world.add<Transform>(entity);

        world.get<Script>(entity)->function();
    }

    auto elapsed = std::chrono::steady_clock::now() - start;

    std::println("Elapsed time is {}.", std::chrono::duration_cast<std::chrono::milliseconds>(elapsed));
}

int main() {
    stressTest();
    return 0;
}