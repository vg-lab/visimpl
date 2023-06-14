#version 460

const float SIZE = 0.4f;

layout(location = 0) in vec3 vertex;
layout(location = 1) in vec3 position;

layout (set = 0, binding = 0) uniform Matrices {
    mat4 view;
    mat4 projection;
    mat4 viewProjection;
} matrices;

void main() {
    gl_Position = matrices.projection * vec4(matrices.view[3].xyz + vertex * SIZE, 1.0f);
}