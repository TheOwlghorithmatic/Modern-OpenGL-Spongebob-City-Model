#version 330 core
uniform mat4 invViewProj;
out vec3 farPoint;
void main() {
    // one triangle that covers the whole screen
    vec2 p = vec2((gl_VertexID << 1) & 2, gl_VertexID & 2) * 2.0 - 1.0;
    vec4 w = invViewProj * vec4(p, 1.0, 1.0);
    farPoint = w.xyz / w.w;
    gl_Position = vec4(p, 0.0, 1.0);
}