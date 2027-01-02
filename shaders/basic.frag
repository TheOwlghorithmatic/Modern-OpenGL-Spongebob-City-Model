#version 330 core
in vec3 vNormal;
in vec3 vWorldPos;
in vec2 vUV;

uniform vec3 objectColor;
uniform vec3 cameraPos;
uniform int patternMode; // 0 = normal, 1 = pineapple diamond grid, 2 = rock pattern, 3 = glass fresnel, 4 = goldfish scales
uniform float alpha;       // 1.0 for opaque objects, < 1.0 for glass/dome
uniform float nightFactor; // 0.0 = morning, 1.0 = night
uniform vec3 emissiveColor;
uniform float emissiveStrength;
uniform vec3 krustyLightPos;
uniform vec3 chumLightPos;
uniform vec3 gloveLightPos;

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

float hash21(vec2 p) {
    p = fract(p * vec2(123.34, 456.21));
    p += dot(p, p + 45.32);
    return fract(p.x * p.y);
}

vec3 goldfishScales(vec2 p) {
    vec2 uv = p * vec2(4.2, 5.2);
    float row = floor(uv.y);
    uv.x += mod(row, 2.0) * 0.5;
    float col = floor(uv.x);
    vec2 f = fract(uv) - vec2(0.5, 0.25);

    float r = length(vec2(f.x * 1.05, f.y * 0.92));
    float scaleFill = 1.0 - smoothstep(0.46, 0.62, r);
    float overlapShadow = smoothstep(0.05, 0.55, f.y + 0.35) * 0.38;
    float lip = smoothstep(0.50, 0.56, r) * (1.0 - smoothstep(0.56, 0.64, r));

    float patchNoise = sin(p.x * 1.8 + p.y * 1.2) * 0.5 + 0.5;
    float cellJitter = (hash21(vec2(col, row)) - 0.5) * 0.26;
    float gradT = clamp(0.65 * (1.0 - fract(p.y * 0.22)) + 0.35 * patchNoise + cellJitter, 0.0, 1.0);

    vec3 deepAmber  = vec3(0.74, 0.31, 0.04);
    vec3 richGold   = vec3(0.97, 0.66, 0.08);
    vec3 brightGold = vec3(1.00, 0.89, 0.34);

    vec3 baseScale = mix(deepAmber, richGold, smoothstep(0.0, 0.62, gradT));
    baseScale = mix(baseScale, brightGold, smoothstep(0.55, 1.0, gradT) * 0.75);

    float dome = clamp(1.0 - r * 1.35, 0.0, 1.0);
    vec3 result = baseScale * (0.82 + 0.28 * dome);
    result *= (1.0 - overlapShadow);
    result = mix(result, brightGold, lip * 0.45);
    return mix(result, baseScale * 0.65, (1.0 - scaleFill) * 0.55);
}

vec3 pointLight(vec3 pos, vec3 color, float radius, vec3 N) {
    vec3 toL = pos - vWorldPos;
    float d = length(toL);
    if (d < 0.0001) return vec3(0.0);
    float att = clamp(1.0 - d / radius, 0.0, 1.0);
    float ndl = 0.35 + 0.65 * max(dot(N, toL / d), 0.0);
    return color * (att * att * ndl * 1.15);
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
    } else if (patternMode == 4) {
        vec2 scaleCoord = vec2(length(vWorldPos.xz) * 1.25 + vWorldPos.x * 0.35, vWorldPos.y * 1.15);
        vec3 scCol = goldfishScales(scaleCoord);
        baseColor = mix(baseColor * 0.55, scCol, 0.92);
    }

    float amb = mix(0.62, 0.20, nightFactor);
    float dif = mix(0.40, 0.16, nightFactor);
    vec3 lit = baseColor * (amb + dif * smoothstep(0.45, 0.50, diff));

    // إضاءة خارجية خفيفة جداً على الواجهات (لا تطغى على ألوان الأثاث الداخلي)
    if (nightFactor > 0.01 && patternMode != 3) {
        vec3 extLights = (pointLight(krustyLightPos, vec3(1.0, 0.80, 0.45), 26.0, N) * 0.35
                        + pointLight(chumLightPos,   vec3(0.35, 0.90, 0.78), 20.0, N) * 0.25
                        + pointLight(gloveLightPos,  vec3(1.0, 0.48, 0.82), 38.0, N) * 0.75);
        lit += extLights * nightFactor;
    }

    float finalAlpha = (alpha <= 0.0001) ? 1.0 : alpha;
    if (patternMode == 3) {
        vec3 V = normalize(cameraPos - vWorldPos);
        vec3 H = normalize(lightDir + V);
        float ndotv = clamp(abs(dot(N, V)), 0.0, 1.0);

        float fresnel = pow(1.0 - ndotv, 2.8);
        float spec = pow(max(dot(N, H), 0.0), 64.0) * 0.9;
        float rimTop = smoothstep(0.2, 0.9, N.y) * fresnel * 0.5;

        vec3 glassBase = mix(vec3(0.22, 0.62, 0.94), vec3(0.36, 0.58, 0.72), nightFactor * 0.5);
        vec3 glassEdge = mix(vec3(0.82, 0.95, 1.0),  vec3(1.00, 0.88, 0.62), nightFactor * 0.45);
        lit = mix(glassBase, glassEdge, clamp(fresnel * 0.85 + rimTop, 0.0, 1.0)) + vec3(1.0) * spec;

        vec3 leakTint = vec3(1.0, 0.84, 0.52);
        lit += leakTint * nightFactor * 0.18;
        finalAlpha = clamp(finalAlpha * 0.75 + fresnel * 0.55 + spec * 0.40, 0.14, 0.86);
    }

    lit += emissiveColor * emissiveStrength;

    vec3 fogDay   = vec3(0.16, 0.66, 0.72);
    vec3 fogNight = vec3(0.03, 0.07, 0.16);
    float fog = smoothstep(45.0, 170.0, length(vWorldPos - cameraPos));
    FragColor = vec4(mix(lit, mix(fogDay, fogNight, nightFactor), fog), finalAlpha);
}