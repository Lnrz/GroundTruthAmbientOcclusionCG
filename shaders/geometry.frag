#version 460 core
#extension GL_ARB_bindless_texture : require

layout(location=3) uniform uint textureIndex;
layout(binding=0, std430) readonly buffer ssbo {
    sampler2D textures[];
};

in VertexOutput {
    smooth vec3 viewSpaceTangent;
    smooth vec3 viewSpaceBitangent;
    smooth vec3 viewSpaceNormal;
    smooth vec2 uv;
    smooth vec4 clipPosition;
    smooth vec4 previousClipPosition;
} fragmentInput;

layout(location=0) out vec4 albedo;
layout(location=1) out vec2 viewSpaceNormal;
layout(location=2) out vec4 occlusionMetalRoughness;
layout(location=3) out vec2 motionVector;

vec2 octahedronFlip(vec2 point) {
    return (1. - abs(point.yx)) * mix(vec2(-1.), vec2(+1.), greaterThanEqual(point, vec2(0.)));
}

vec2 octahedronEncode(vec3 normal) {
    const float normalL1 = abs(normal.x) + abs(normal.y) + abs(normal.z);
    const vec2 point = normal.xy / normalL1;
    return normal.z > 0. ? point : octahedronFlip(point);
}

void main() {
    vec2 pixelUv = (fragmentInput.clipPosition.xy / fragmentInput.clipPosition.w) * 0.5 + 0.5;
    vec2 previousPixelUv = (fragmentInput.previousClipPosition.xy / fragmentInput.previousClipPosition.w) * 0.5 + 0.5;
    const mat3 tbn = mat3(
        normalize(fragmentInput.viewSpaceTangent),
        normalize(fragmentInput.viewSpaceBitangent),
        normalize(fragmentInput.viewSpaceNormal)
    );

    albedo = vec4(texture(textures[textureIndex], fragmentInput.uv).xyz, 1);
    viewSpaceNormal = octahedronEncode(tbn * (texture(textures[textureIndex+1], fragmentInput.uv).xyz * 2. - 1.));
    occlusionMetalRoughness = texture(textures[textureIndex+2], fragmentInput.uv);
    motionVector = pixelUv - previousPixelUv;
}