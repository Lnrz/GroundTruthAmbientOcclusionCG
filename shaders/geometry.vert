#version 460 core

layout(location=0) uniform mat4 projectionMatrix;
layout(location=1) uniform mat4 modelViewMatrix;
layout(location=2) uniform mat4 previousModelViewMatrix;

layout(location=0) in vec3 position;
layout(location=1) in vec3 normal;
layout(location=2) in vec3 tangent;
layout(location=3) in vec2 uv;

out VertexOutput {
    smooth vec3 viewSpaceTangent;
    smooth vec3 viewSpaceBitangent;
    smooth vec3 viewSpaceNormal;
    smooth vec2 uv;
    smooth vec4 clipPosition;
    smooth vec4 previousClipPosition;
} vertexOutput;

void main() {
    const vec4 clipPosition = projectionMatrix * modelViewMatrix * vec4(position, 1);
    const vec4 previousClipPosition = projectionMatrix * previousModelViewMatrix * vec4(position, 1);
    const vec3 viewSpaceTangent = (modelViewMatrix * vec4(tangent, 0)).xyz;
    const vec3 viewSpaceNormal = (modelViewMatrix * vec4(normal, 0)).xyz; // TODO: the matrix should be the transposed inverse
    const vec3 viewSpaceBitangent = cross(viewSpaceNormal, viewSpaceTangent); // TODO: pass bitangent to vertex

    gl_Position = clipPosition;
    vertexOutput.viewSpaceNormal = viewSpaceNormal;
    vertexOutput.viewSpaceTangent = viewSpaceTangent;
    vertexOutput.viewSpaceBitangent = viewSpaceBitangent;
    vertexOutput.uv = uv;
    vertexOutput.clipPosition = clipPosition;
    vertexOutput.previousClipPosition = previousClipPosition;
}