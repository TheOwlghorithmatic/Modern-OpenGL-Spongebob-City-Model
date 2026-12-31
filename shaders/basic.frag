#version 330 core
in vec3 vNormal;
in vec3 vWorldPos;
in vec2 vUV;

uniform vec3 objectColor;
uniform vec3 cameraPos;
uniform int patternMode; // 0 = normal, 1 = pineapple diamond grid, 2 = rock pattern, 3 = glass fresnel
uniform float alpha;       // 1.0 for opaque objects, < 1.0 for glass/dome

out vec4 FragColor;

float diamondGrid(vec2 uv) {
    vec2 g = uv * vec2(16.0, 8.0);
    float d1 = abs(fract((g.x + g.y) * 0.5) - 0.5);
    float d2 = abs(fract((g.x - g.y) * 0.5) - 0.5);
    float w1 = max(fwidth(d1), 0.015);
    float w2 = max(fwidth(d2), 0.015);
    float l1 = 1.0 - smoothstep(0.0, w1 * 1.6, d1);
    float l2 = 1.0 - smoothstep(0.0, w2 * 1.6, d2);
    return clamp(max(l1, l2), 0.0, 1.0);
}

float rockPattern(vec3 p) {
    float n1 = sin(p.x * 1.4 + sin(p.y * 1.1)) * cos(p.z * 1.3 - cos(p.y * 0.9));
    float n2 = sin((p.x + p.z) * 2.7 - p.y * 2.1);
    return clamp(0.5 + 0.35 * n1 + 0.15 * n2, 0.0, 1.0);
}

void main() {
    vec3 N = normalize(vNormal);
    vec3 lightDir = normalize(vec3(0.5, 0.8, 0.3));
    float diff = max(dot(N, lightDir), 0.0);

    vec3 baseColor = objectColor;
    if (patternMode == 1) {
        float grid = diamondGrid(vUV);
        vec3 grooveColor = vec3(0.68, 0.22, 0.02);
        baseColor = mix(baseColor, grooveColor, grid * 0.78);
    } else if (patternMode == 2) {
        float r = rockPattern(vWorldPos);
        vec3 darkRock = objectColor * 0.58;
        vec3 warmRock = mix(objectColor, vec3(0.55, 0.30, 0.28), 0.45);
        baseColor = mix(darkRock, warmRock, r);
    }

    vec3 lit = baseColor * (0.62 + 0.40 * smoothstep(0.45, 0.50, diff));

    float finalAlpha = (alpha <= 0.0001) ? 1.0 : alpha;
    if (patternMode == 3) {
        vec3 V = normalize(cameraPos - vWorldPos);
        float fresnel = pow(1.0 - clamp(abs(dot(N, V)), 0.0, 1.0), 2.4);
        vec3 glassTint = mix(vec3(0.28, 0.68, 0.96), vec3(0.85, 0.95, 1.0), fresnel);
        lit = mix(lit, glassTint, 0.65);
        finalAlpha = clamp(finalAlpha + fresnel * 0.45, 0.15, 0.90);
    }

    float fog = smoothstep(45.0, 170.0, length(vWorldPos - cameraPos));
    FragColor = vec4(mix(lit, vec3(0.16, 0.66, 0.72), fog), finalAlpha);
}