#version 460

// The Xbox's gamma ramp (SetGammaRamp), a table for each of red, green and blue, on the picture as it is shown.
layout(location = 0) in vec2 in_uv;
layout(location = 0) out vec4 out_color;

layout(binding = 0) uniform sampler2D u_picture;
layout(std140, binding = 0) uniform Gamma { vec4 u_ramp[256]; };

void main() {
    ivec2 size = textureSize(u_picture, 0);
    ivec2 at = clamp(ivec2(in_uv * vec2(size)), ivec2(0), size - 1);
    vec3 c = clamp(texelFetch(u_picture, at, 0).rgb, 0.0, 1.0);
    ivec3 i = ivec3(c * 255.0 + 0.5);
    out_color = vec4(u_ramp[i.r].r, u_ramp[i.g].g, u_ramp[i.b].b, 1.0);
}
