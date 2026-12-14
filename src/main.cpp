#include <glad/gl.h>
#include <GLFW/glfw3.h>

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

void onKey(GLFWwindow* window, int key, int, int action, int)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    if (key == GLFW_KEY_W && action == GLFW_PRESS) {
        // Переключаем отображение между заполненными треугольниками и их рёбрами.
        static bool wireframe = false;
        wireframe = !wireframe;
        glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
    }
}

void run(GLFWwindow* window)
{
    const GLuint program = createProgram();
    const auto fanVertices = shapes::makeFan();
    const auto pentagonVertices = shapes::makePentagon();
    // Для каждой фигуры создаём отдельные VAO и VBO.
    const Mesh quadrilateral = upload(shapes::quadrilateral);
    const Mesh fan = upload(fanVertices);
    const Mesh pentagon = upload(pentagonVertices);

    glfwSetKeyCallback(window, onKey);
    glClearColor(0.08f, 0.09f, 0.12f, 1.0f);
    glUseProgram(program);

    while (!glfwWindowShouldClose(window)) {
        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(window, &width, &height);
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

        // Показываем готовый кадр и обрабатываем события окна и клавиатуры.
        glfwSwapBuffers(window);
        glfwPollEvents();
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
    glfwSetErrorCallback([](int code, const char* description) {
        std::cerr << "GLFW error " << code << ": " << description << '\n';
    });
    if (!glfwInit()) {
        return 1;
    }

    // Запрашиваем контекст OpenGL 3.3 с современным профилем Core.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif
    GLFWwindow* window = glfwCreateWindow(
        1080, 420, "Lab 11 | Quadrilateral - Fan - Pentagon | W: wireframe | Esc: exit",
        nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    int result = 0;
    // Загружаем адреса функций OpenGL после создания и активации контекста.
    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "Failed to load OpenGL 3.3 functions.\n";
        result = 1;
    } else {
        try {
            run(window);
        } catch (const std::exception& error) {
            std::cerr << error.what() << '\n';
            result = 1;
        }
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return result;
}
