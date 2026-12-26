#version 330 core
in vec3 vNormal;
in vec3 vWorldPos;

uniform vec3 objectColor;
out vec4 FragColor;

void main() {
    vec3 lightDir = normalize(vec3(0.3, 1.0, 0.4));
    float diff = max(dot(normalize(vNormal), lightDir), 0.25);
    vec3 lit = objectColor * diff;

    float dist = length(vWorldPos);
    float fog = clamp(dist / 80.0, 0.0, 1.0);
    vec3 fogColor = vec3(0.05, 0.28, 0.42);

    FragColor = vec4(mix(lit, fogColor, fog), 1.0);
}