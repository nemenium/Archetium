//
// Created by Nemesis Verstraete on 22/12/2026.
//

#pragma once
#include <functional>

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Transform {
    Vec3 position;
    Vec3 rotation;
    Vec3 size;
};

enum class CameraPerspective {
    Orthographic,
    Perspective
};
struct Camera {
    float FOV = 1; // 45 degrees
    CameraPerspective perspective = CameraPerspective::Perspective;
};

struct Script {
    void(*function)();
};