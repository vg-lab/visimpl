#version 460

const int GRADIENT_SIZE = 256;

layout(location = 0) in vec3 vertex;

layout(location = 1) in vec3 position;
layout(location = 2) in float timestamp;

out float gl_ClipDistance[2];

layout(location = 0) out vec2 outLocalPosition;
layout(location = 1) out vec4 outColor;

// GLOBAL DATA
layout (set = 0, binding = 0) uniform Global {
    mat4 view;
    mat4 projection;
    mat4 viewProjection;
    vec4 leftPlane;
    vec4 rightPlane;
    float time;
    float decay;
    int solidMode;
    int accumulativeMode;
    int planesEnabled;
    int showPlanes;
} global;

// MODEL DATA
layout (set = 2, binding = 0) uniform Model {
    vec4 gradient[GRADIENT_SIZE];
    vec4 sizes[GRADIENT_SIZE / 4];
    float gradientDuration;// Always 1
    float sizeDuration;// Always 1
} model;

void fetchData(float t, out vec4 color, out float size) {
    int index = clamp(int(floor(t * (GRADIENT_SIZE - 1))), 0, GRADIENT_SIZE - 1);
    color = model.gradient[index];
    size = model.sizes[index / 4][index & 0x3];
}

void main() {
    // Fetch time data
    float time = (global.time - timestamp) / global.decay;
    if (time < 0.0f) time = 1.0f;

    float size;
    vec4 color;
    fetchData(time, color, size);

    vec3 right = vec3(global.view[0][0], global.view[1][0], global.view[2][0]);
    vec3 up = vec3(global.view[0][1], global.view[1][1], global.view[2][1]);

    vec3 x = vertex.x * size * right;
    vec3 y = vertex.y * size * up;

    gl_Position = global.viewProjection * vec4(x + y + position, 1.0f);
    outLocalPosition = vertex.rg;
    outColor = color;

    if (global.planesEnabled > 0) {
        gl_ClipDistance[0] = dot(vec4(position, 1.0f), global.leftPlane);
        gl_ClipDistance[1] = dot(vec4(position, 1.0f), global.rightPlane);
    } else {
        gl_ClipDistance[0] = 1.0f;
        gl_ClipDistance[1] = 1.0f;
    }
}