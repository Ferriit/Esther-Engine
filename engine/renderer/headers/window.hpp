//#include <GL/gl.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_video.h>

#include <GL/glew.h>
#include <GL/gl.h>

#include "../../utils/utils.hpp"
#include "../../utils/engineutils.hpp"

// hewo

namespace window {
class window {
    private:
        SDL_GLContext glContext;

    public:
    SDL_Window* ctx = nullptr;
    ShaderProgram Shader;

    window(const char* title, int width, int height) {
        // Initialize SDL with OpenGL
        if (!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO)) {
            SDL_Log("SDL_Init Error: %s", SDL_GetError());
        }
        ctx = SDL_CreateWindow(title, width, height, SDL_WINDOW_OPENGL);

        // Initialize OpenGL
        glContext = SDL_GL_CreateContext(ctx);
        if (!glContext) {
            SDL_Log("SDL_GL_CreateContext Error: %s", SDL_GetError());
            SDL_DestroyWindow(ctx);
        }

        glewExperimental = GL_TRUE;
        GLenum glewRes = glewInit();
        if (glewRes != GLEW_OK) {
            SDL_Log("glewInit failed: %s", glewGetErrorString(glewRes));
            SDL_GL_DestroyContext(glContext);
            SDL_DestroyWindow(ctx);
        }

        // Load shaders
        Shader.VertexShader = glCreateShader(GL_VERTEX_SHADER);
        std::string VertSource = utils::readfile("engine/renderer/shaders/vert.glsl");
        const char* VertSourceCStr = VertSource.c_str();
        glShaderSource(Shader.VertexShader, 1, &VertSourceCStr, nullptr);
        glCompileShader(Shader.VertexShader);

        // Check vertex shader compilation
        GLint success;
        char infoLog[512];
        glGetShaderiv(Shader.VertexShader, GL_COMPILE_STATUS, &success);
        if (!success) {
            std::cout << VertSource << std::endl << std::endl << VertSourceCStr << std::endl;
            glGetShaderInfoLog(Shader.VertexShader, 512, nullptr, infoLog);
            SDL_Log("Vertex shader compilation failed:\n%s", infoLog);
        }

        Shader.FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        std::string FragSource = utils::readfile("engine/renderer/shaders/frag.glsl");
        const char* FragSourceCStr = FragSource.c_str();
        glShaderSource(Shader.FragmentShader, 1, &FragSourceCStr, nullptr);
        glCompileShader(Shader.FragmentShader);

        // Check fragment shader compilation
        glGetShaderiv(Shader.FragmentShader, GL_COMPILE_STATUS, &success);
        if (!success) {
            std::cout << FragSource << std::endl << std::endl << FragSourceCStr << std::endl;
            glGetShaderInfoLog(Shader.FragmentShader, 512, nullptr, infoLog);
            SDL_Log("Fragment shader compilation failed:\n%s", infoLog);
        }

        // Create program and attach shaders
        Shader.Program = glCreateProgram();
        glAttachShader(Shader.Program, Shader.VertexShader);
        glAttachShader(Shader.Program, Shader.FragmentShader);

        // Link program
        glLinkProgram(Shader.Program);

        // Check program linking
        glGetProgramiv(Shader.Program, GL_LINK_STATUS, &success);
        if (!success) {
            std::cout << VertSource << std::endl << std::endl << VertSourceCStr << std::endl;
            std::cout << FragSource << std::endl << std::endl << FragSourceCStr << std::endl;
            glGetProgramInfoLog(Shader.Program, 512, nullptr, infoLog);
            SDL_Log("Shader program linking failed:\n%s", infoLog);
        }
    }

    ~window() {
        glDeleteShader(Shader.VertexShader);
        glDeleteShader(Shader.FragmentShader);

        SDL_DestroyWindow(ctx);
        SDL_Quit();
    }

    inline MeshBuffer uploadMesh(float* vertices, size_t sizeInBytes) {
        GLuint VAO, VBO;
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeInBytes, vertices, GL_STATIC_DRAW);

        // Positions
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        // Colors
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        return MeshBuffer({.Data=VAO, .Buffer=VBO});
    }

    bool isOpen() const { return ctx != nullptr; }
    void poll() { SDL_PumpEvents(); }
};
}
