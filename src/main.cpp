// GLEW подключаем до заголовков, которые могут подключать OpenGL.
#include <GL/glew.h>
#include <SFML/Window.hpp>

#include "shaders.hpp"
#include "shapes.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

// Компилируем шейдер и при ошибке выводим сообщение драйвера.
GLuint compileShader(GLenum type, const char* source)
{
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (success != GL_TRUE) {
        GLint length = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
        std::vector<char> log(std::max(length, 1), '\0');
        glGetShaderInfoLog(shader, length, nullptr, log.data());
        glDeleteShader(shader);
        throw std::runtime_error(std::string("Shader compilation failed: ") + log.data());
    }
    return shader;
}

// Объединяем вершинный и фрагментный шейдеры в одну программу.
GLuint createProgram()
{
    const GLuint vertex = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint fragment = 0;
    try {
        fragment = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    } catch (...) {
        glDeleteShader(vertex);
        throw;
    }

    const GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    GLint success = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (success != GL_TRUE) {
        GLint length = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
        std::vector<char> log(std::max(length, 1), '\0');
        glGetProgramInfoLog(program, length, nullptr, log.data());
        glDeleteProgram(program);
        throw std::runtime_error(std::string("Program linking failed: ") + log.data());
    }
    return program;
}

struct Mesh {
    // VAO хранит настройки атрибутов, VBO хранит координаты вершин.
    GLuint vao = 0;
    GLuint vbo = 0;
};

template <std::size_t N>
Mesh upload(const std::array<shapes::Vertex, N>& vertices)
{
    Mesh mesh;
    glGenVertexArrays(1, &mesh.vao);
    glGenBuffers(1, &mesh.vbo);
    glBindVertexArray(mesh.vao);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    // Копируем координаты фигуры в память видеокарты.
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices.data(), GL_STATIC_DRAW);
    // Атрибут с индексом 0 содержит две координаты: x и y.
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(shapes::Vertex),
                          reinterpret_cast<void*>(offsetof(shapes::Vertex, x)));
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    return mesh;
}

void setShapeViewport(int index, int width, int height)
{
    // Три квадратные области вывода сохраняют пропорции фигур при изменении окна.
    const int side = std::min(width / 3, height);
    const int left = (width - 3 * side) / 2;
    glViewport(left + index * side, (height - side) / 2, side, side);
}

bool processEvents(sf::Window& window, bool& wireframe)
{
    while (const auto event = window.pollEvent()) {
        // Окно закроется после освобождения ресурсов OpenGL в функции run.
        if (event->is<sf::Event::Closed>()) {
            return false;
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Escape) {
                return false;
            }
            if (key->code == sf::Keyboard::Key::W) {
                // Переключаем отображение между треугольниками и их рёбрами.
                wireframe = !wireframe;
            }
        }
    }
    return true;
}

void run(sf::Window& window)
{
    const GLuint program = createProgram();
    const auto fanVertices = shapes::makeFan();
    const auto pentagonVertices = shapes::makePentagon();
    // Для каждой фигуры создаём отдельные VAO и VBO.
    const Mesh quadrilateral = upload(shapes::quadrilateral);
    const Mesh fan = upload(fanVertices);
    const Mesh pentagon = upload(pentagonVertices);

    bool wireframe = false;
    glClearColor(0.08f, 0.09f, 0.12f, 1.0f);
    glUseProgram(program);

    bool running = true;
    while (running) {
        running = processEvents(window, wireframe);
        // После обработки событий явно активируем контекст окна SFML.
        if (!window.setActive(true)) {
            throw std::runtime_error("Failed to activate the OpenGL context.");
        }
        if (!running) {
            break;
        }
        const auto size = window.getSize();
        const int width = static_cast<int>(size.x);
        const int height = static_cast<int>(size.y);
        glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
        glClear(GL_COLOR_BUFFER_BIT);

        // Слева рисуем четырёхугольник из двух треугольников с общим ребром.
        setShapeViewport(0, width, height);
        glBindVertexArray(quadrilateral.vao);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        // В центре рисуем веер из треугольников с общей вершиной.
        setShapeViewport(1, width, height);
        glBindVertexArray(fan.vao);
        glDrawArrays(GL_TRIANGLE_FAN, 0, static_cast<GLsizei>(fanVertices.size()));

        // Справа рисуем замкнутый веер, образующий правильный пятиугольник.
        setShapeViewport(2, width, height);
        glBindVertexArray(pentagon.vao);
        glDrawArrays(GL_TRIANGLE_FAN, 0, static_cast<GLsizei>(pentagonVertices.size()));

        // SFML меняет буферы и показывает готовый кадр.
        window.display();
    }

    // Освобождаем ресурсы, пока контекст OpenGL ещё доступен.
    glBindVertexArray(0);
    for (const Mesh mesh : {quadrilateral, fan, pentagon}) {
        glDeleteBuffers(1, &mesh.vbo);
        glDeleteVertexArrays(1, &mesh.vao);
    }
    glDeleteProgram(program);
}

} // Конец анонимного пространства имён.

int main()
{
    try {
        // SFML создаёт окно и контекст OpenGL 3.3 с профилем Core.
        sf::ContextSettings settings;
        settings.majorVersion = 3;
        settings.minorVersion = 3;
        settings.attributeFlags = sf::ContextSettings::Core;
        sf::Window window(
            sf::VideoMode({1080, 420}),
            "Lab 11 | SFML + GLEW | W: wireframe | Esc: exit",
            sf::Style::Default, sf::State::Windowed, settings);
        if (!window.isOpen() || !window.setActive(true)) {
            throw std::runtime_error("Failed to create an active SFML window.");
        }
        window.setVerticalSyncEnabled(true);
        window.setKeyRepeatEnabled(false);

        // Загружаем функции OpenGL через GLEW после активации контекста.
        glewExperimental = GL_TRUE;
        const GLenum status = glewInit();
        if (status != GLEW_OK) {
            throw std::runtime_error(
                std::string("GLEW initialization failed: ") +
                reinterpret_cast<const char*>(glewGetErrorString(status)));
        }
        if (!GLEW_VERSION_3_3) {
            throw std::runtime_error("OpenGL 3.3 is required.");
        }

        // GLEW может оставить GL_INVALID_ENUM при проверке расширений в Core.
        while (glGetError() != GL_NO_ERROR) {}

        run(window);
        // Окно и контекст освобождаются автоматически при выходе из блока.
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
