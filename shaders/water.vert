#version 330 core
layout(location = 0) in vec3 aPos;
uniform mat4 view, projection;
uniform float time;
out vec3 worldPos;
void main() {
    vec3 p = aPos;
    p.y += sin(p.x * 0.25 + time) * 0.5 + cos(p.z * 0.3 + time * 1.2) * 0.4;
    worldPos = p;
    gl_Position = projection * view * vec4(p, 1.0);
}