#version 330 core
in vec3 vNormal;
in vec3 vWorldPos;

uniform vec3 objectColor;
uniform vec3 cameraPos;
out vec4 FragColor;

void main() {
    vec3 lightDir = normalize(vec3(0.5, 0.8, 0.3));
    float diff = max(dot(normalize(vNormal), lightDir), 0.0);
    vec3 lit = objectColor * (0.62 + 0.40 * smoothstep(0.45, 0.50, diff));
    float fog = smoothstep(45.0, 170.0, length(vWorldPos - cameraPos));
    FragColor = vec4(mix(lit, vec3(0.16, 0.66, 0.72), fog), 1.0);
}