#version 460 core

layout(location=0) uniform int renderMode;
layout(location=1) uniform bool enableRestoreEnergy;

const int RENDERMODE_ALBEDO = 0;
const int RENDERMODE_ALBEDO_PLUS_AO = 1;
const int RENDERMODE_AO = 2;
const int RENDERMODE_NORMAL = 3;
const int RENDERMODE_DEPTH = 4;
const int RENDERMODE_VIEW_POSITION = 5;

layout(binding=0) uniform sampler2D albedoTexture;
layout(binding=1) uniform sampler2D normalTexture;
layout(binding=2) uniform sampler2D occlusionRoughMetalTexture;
layout(binding=3) uniform sampler2D depthTexture;
layout(binding=4) uniform sampler2D aoTexture;

layout(std140, binding=0) uniform CameraData {
    float A, B;
    uvec2 windowSize;
    vec3 viewRays[3];
};

smooth in vec3 viewRay;

out vec4 pixel;

vec2 octahedronFlip(vec2 point) {
    return (1. - abs(point.yx)) * mix(vec2(-1.), vec2(+1.), greaterThanEqual(point, vec2(0.)));
}

vec3 octahedronDecode(vec2 point) {
    const float z = 1. - abs(point.x) - abs(point.y);
    return normalize(vec3(z >= 0 ? point : octahedronFlip(point), z));
}

vec3 restoreEnergyApprox(vec3 albedo, float ao) {
    const float ao2 = ao * ao;
    const float ao3 = ao2 * ao;
    return (2.0404 * albedo - 0.3324) * ao3
         - (4.7951 * albedo - 0.6417) * ao2
         + (2.7552 * albedo + 0.6903) * ao;
}

float getAo(vec2 uv) {
    const float ormAo = texture(occlusionRoughMetalTexture, uv).x;
    const float gtaoAo = texture(aoTexture, uv).x;
    return min(ormAo, gtaoAo);
}

void main() {
    const vec2 uv = (vec2(gl_FragCoord.xy) + .5) / windowSize;
    const float ao = getAo(uv);
    const vec3 albedo = texture(albedoTexture, uv).xyz;
    switch (renderMode) {
        case RENDERMODE_ALBEDO:
            pixel = vec4(albedo, 1);
            break;
        case RENDERMODE_ALBEDO_PLUS_AO:
            pixel = vec4(albedo * mix(vec3(ao), restoreEnergyApprox(albedo, ao), enableRestoreEnergy), 1);
            break;
        case RENDERMODE_AO:
            pixel = vec4(mix(vec3(ao), restoreEnergyApprox(albedo, ao), enableRestoreEnergy), 1);
            break;
        case RENDERMODE_NORMAL:
            pixel = vec4(octahedronDecode(texture(normalTexture, uv).xy), 1);
            break;
        case RENDERMODE_DEPTH:
            pixel = vec4(texture(depthTexture, uv).xxx, 1.);
            break;
        case RENDERMODE_VIEW_POSITION:
            const float nonLinearDepth = texture(depthTexture, uv).x * 2. - 1.;
            const float linearDepth = B / (nonLinearDepth + A);
            pixel = vec4(viewRay * linearDepth, 1.);
            break;
        default:
            pixel = vec4(.9, .7, .1, 1.); // default to purple
    }
}