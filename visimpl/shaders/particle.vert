#version 460

const float SIZE = 0.4f;

layout(location = 0) in vec3 vertex;
layout(location = 1) in vec3 position;

layout(location = 0) out vec2 localPosition;

layout (set = 0, binding = 0) uniform Matrices {
    mat4 view;
    mat4 projection;
    mat4 viewProjection;
} matrices;

void main() {
    vec3 right = vec3(matrices.view[0][0], matrices.view[1][0], matrices.view[2][0]);
    vec3 up = vec3(matrices.view[0][1], matrices.view[1][1], matrices.view[2][1]);

    vec3 x = vertex.x * SIZE * right;
    vec3 y = vertex.y * SIZE * up;

    gl_Position = matrices.viewProjection * vec4(x + y + position, 1.0f);
    localPosition = vertex.rg;
}