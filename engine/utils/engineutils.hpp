#include <GL/glew.h>
#include <GL/gl.h>

struct ShaderProgram {
    GLuint VertexShader;
    GLuint FragmentShader;
    GLuint Program;
};

struct MeshBuffer {
    GLuint Data;
    GLuint Buffer;
};
