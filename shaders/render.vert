#version 460 core

const vec4 points[3] = {
    vec4(-1.f, -1.f, 0.f, 1.f),
    vec4(-1.f, 3.f, 0.f, 1.f),
    vec4(3.f, -1.f, 0.f, 1.f)
};

layout(std140, binding=0) uniform CameraData {
    float A, B;
    uvec2 windowSize;
    vec3 viewRays[3];
};

smooth out vec3 viewRay;

void main() {
    gl_Position = points[gl_VertexID];
    viewRay = viewRays[gl_VertexID];
}