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
        ShaderProgram Shader;

    public:
    SDL_Window* ctx = nullptr;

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
        std::string VertSource = utils::readfile("../shaders/vert.glsl");
        const char* VertSourceCStr = VertSource.c_str();
        glShaderSource(Shader.VertexShader, 1, &VertSourceCStr, nullptr);

        Shader.FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        std::string FragSource = utils::readfile("../shaders/frag.glsl");
        const char* FragSourceCStr = FragSource.c_str();
        glShaderSource(Shader.FragmentShader, 1, &FragSourceCStr, nullptr);

        Shader.Program = glCreateProgram();

        glCompileShader(Shader.VertexShader);
        glCompileShader(Shader.FragmentShader);

        glAttachShader(Shader.Program, Shader.VertexShader);
        glAttachShader(Shader.Program, Shader.FragmentShader);

        glLinkProgram(Shader.Program);
    }

    ~window() {
        glDeleteShader(Shader.VertexShader);
        glDeleteShader(Shader.FragmentShader);

        SDL_DestroyWindow(ctx);
        SDL_Quit();
    }

    bool isOpen() const { return ctx != nullptr; }
    void poll() { SDL_PumpEvents(); }
};
}
