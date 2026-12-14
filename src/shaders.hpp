#pragma once

// Минимальные шейдеры для отображения геометрии в контексте OpenGL Core.
// Пункты 2-4 можно реализовать здесь и в коде загрузки вершин в main.cpp.
inline constexpr const char* vertexShaderSource = R"glsl(
#version 330 core
layout (location = 0) in vec2 aPosition;

void main()
{
    // Преобразуем двумерную позицию в однородные координаты.
    gl_Position = vec4(aPosition, 0.0, 1.0);
}
)glsl";

inline constexpr const char* fragmentShaderSource = R"glsl(
#version 330 core
out vec4 FragColor;

void main()
{
    // Базовый белый цвет позволяет увидеть построенные фигуры.
    FragColor = vec4(1.0);
}
)glsl";
