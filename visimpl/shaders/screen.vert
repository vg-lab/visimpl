#version 460

layout(location = 0) in vec2 vertex;

void main() {
    gl_Position = vec4(vertex, 0.5f, 1.0f);
}