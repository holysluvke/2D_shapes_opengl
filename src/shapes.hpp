#pragma once

#include <array>
#include <cmath>

namespace shapes {

struct Vertex {
    float x;
    float y;
};

constexpr float pi = 3.14159265358979323846f;

// GL_TRIANGLE_STRIP создаёт треугольники (0, 1, 2) и (2, 1, 3).
inline constexpr std::array<Vertex, 4> quadrilateral = {{
    {-0.75f, -0.65f},
    { 0.75f, -0.65f},
    {-0.55f,  0.65f},
    { 0.55f,  0.65f},
}};

inline constexpr int fanSegments = 8;

// Открытый полукруглый веер: сначала центр, затем точки дуги справа налево.
// Каждая пара соседних точек дуги образует треугольник с вершиной 0.
inline std::array<Vertex, fanSegments + 2> makeFan()
{
    std::array<Vertex, fanSegments + 2> vertices{};
    vertices[0] = {0.0f, -0.35f};
    for (int i = 0; i <= fanSegments; ++i) {
        const float angle = pi * static_cast<float>(i) / fanSegments;
        vertices[i + 1] = {0.8f * std::cos(angle),
                          -0.35f + 0.8f * std::sin(angle)};
    }
    return vertices;
}

// Пять точек с равным угловым шагом на окружности задают равные стороны и углы.
// Повтор первой точки контура в конце массива замыкает веер треугольников.
inline std::array<Vertex, 7> makePentagon()
{
    std::array<Vertex, 7> vertices{};
    vertices[0] = {0.0f, 0.0f};
    for (int i = 0; i < 5; ++i) {
        const float angle = pi / 2.0f + 2.0f * pi * static_cast<float>(i) / 5.0f;
        vertices[i + 1] = {0.8f * std::cos(angle), 0.8f * std::sin(angle)};
    }
    vertices[6] = vertices[1];
    return vertices;
}

} // Конец пространства имён shapes.
