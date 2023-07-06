#version 460

layout(location = 0) in vec2 localPosition;
layout(location = 1) in vec4 color;

layout(location = 0) out vec4 accumulation;
layout(location = 1) out float reveal;

layout (set = 1, binding = 0) uniform SolidMode {
    int solidMode;
};

void main() {
    float alpha = 1.0f - length(2.0f * localPosition);

    if (solidMode > 0) {
        alpha = float(alpha > 0.0f);
    } else {
        alpha = clamp(alpha, 0.0f, 1.0f);
    }

    vec4 c = vec4(color.rgb, alpha * color.a);

    float weight = clamp(pow(min(1.0f, c.a * 10.0f) + 0.01f, 3.0f) * 1e8f
    * pow(1.0f - gl_FragCoord.z * 0.9f, 3.0f), 1e-2f, 3e3f);

    accumulation = vec4(c.rgb * c.a, c.a) * weight;
    reveal = c.a;
}