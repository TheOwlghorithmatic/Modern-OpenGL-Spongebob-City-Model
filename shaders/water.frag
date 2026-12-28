#version 330 core
in vec3 worldPos;
uniform vec3 cameraPos;
uniform float time;
out vec4 color;
void main() {
    float s = sin(worldPos.x * 0.5 + time) * sin(worldPos.z * 0.4 - time)
            + sin((worldPos.x - worldPos.z) * 0.3 + time * 0.7);
    vec3 c = vec3(0.25, 0.65, 0.80) + pow(max(s * 0.5, 0.0), 3.0) * 0.6;
    color = vec4(c, 0.15 * exp(-length(cameraPos - worldPos) * 0.015));
}