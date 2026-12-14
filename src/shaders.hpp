#pragma once

// Вершинный шейдер общий для всех способов закрашивания.
inline constexpr const char* vertexShaderSource = R"glsl(
#version 330 core
layout (location = 0) in vec2 aPosition;

void main()
{
    // Преобразуем двумерную позицию в однородные координаты.
    gl_Position = vec4(aPosition, 0.0, 1.0);
}
)glsl";

// Задание 2: цвет каждой фигуры задан непосредственно в её фрагментном шейдере.
inline constexpr const char* quadrilateralFragmentShaderSource = R"glsl(
#version 330 core
out vec4 FragColor;

void main()
{
    FragColor = vec4(0.95, 0.25, 0.25, 1.0); // Красный четырёхугольник.
}
)glsl";

inline constexpr const char* fanFragmentShaderSource = R"glsl(
#version 330 core
out vec4 FragColor;

void main()
{
    FragColor = vec4(0.20, 0.80, 0.35, 1.0); // Зелёный веер.
}
)glsl";

inline constexpr const char* pentagonFragmentShaderSource = R"glsl(
#version 330 core
out vec4 FragColor;

void main()
{
    FragColor = vec4(0.25, 0.45, 0.95, 1.0); // Синий пятиугольник.
}
)glsl";

// Задание 3: один фрагментный шейдер получает цвет из основной программы.
inline constexpr const char* uniformFragmentShaderSource = R"glsl(
#version 330 core
uniform vec4 uColor;
out vec4 FragColor;

void main()
{
    FragColor = uColor;
}
)glsl";
