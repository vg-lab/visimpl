#version 460

// shader outputs
layout(location = 0) out vec4 frag;

// color accumulation buffer
layout(set = 1, binding = 0) uniform sampler2D accumulation;

// revealage threshold buffer
layout(set = 1, binding = 1) uniform sampler2D reveal;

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

// epsilon number
const float EPSILON = 0.00001f;

// caluclate floating point numbers equality accurately
bool isApproximatelyEqual(float a, float b)
{
    return abs(a - b) <= (abs(a) < abs(b) ? abs(b) : abs(a)) * EPSILON;
}

// get the max value between three values
float max3(vec3 v)
{
    return max(max(v.x, v.y), v.z);
}

void main()
{
    // fragment coordination
    ivec2 coords = ivec2(gl_FragCoord.xy);

    if (global.accumulativeMode > 0) {
        // fragment color
        vec4 accumulation = texelFetch(accumulation, coords, 0);
        frag = accumulation;
    } else {
        // fragment revealage
        float revealage = texelFetch(reveal, coords, 0).r;

        // save the blending and color texture fetch cost if there is not a transparent fragment
        if (isApproximatelyEqual(revealage, 1.0f)) discard;

        // fragment color
        vec4 accumulation = texelFetch(accumulation, coords, 0);

        // suppress overflow
        if (isinf(max3(abs(accumulation.rgb)))) {
            accumulation.rgb = vec3(accumulation.a);
        }

        // prevent floating point precision bug
        vec3 average_color = accumulation.rgb / max(accumulation.a, EPSILON);

        // blend pixels
        frag = vec4(average_color, 1.0f - revealage);
    }
}