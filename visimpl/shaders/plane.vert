#version 460

layout(location = 0) in float index;
layout(location = 1) in vec3 positions[4];

out float gl_ClipDistance[1];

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

void main() {
    gl_Position = global.viewProjection * vec4(positions[int(index)], 1.0f);

    if (global.planesEnabled > 0 && global.showPlanes > 0) {
        gl_ClipDistance[0] = 1.0f;
    } else {
        gl_ClipDistance[0] = -1.0f;
    }
}