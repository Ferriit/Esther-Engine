#version 330 core

layout(location = 0) in vec3 aPos;   // vertex position
layout(location = 1) in vec3 aColor; // vertex color

out vec3 vertexColor; // pass to fragment shader

void main() {
    gl_Position = vec4(aPos, 1.0); // **must set this**
    vertexColor = aColor;           // pass color along
}
