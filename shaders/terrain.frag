#version 330 core
in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;
uniform sampler2D diffuseMap;
uniform vec3 cameraPos;
uniform float time;
uniform float nightFactor;
uniform vec3 krustyLightPos;
uniform vec3 chumLightPos;
uniform vec3 gloveLightPos;
out vec4 FragColor;

float flowerShape(vec2 p) {
    float d = length(p) - 0.22;
    for (int k = 0; k < 5; ++k) {
        float a = 1.5708 + float(k) * 1.2566;
        vec2 dir = vec2(cos(a), sin(a));
        float h = clamp((dot(p, dir) - 0.15) / 0.55, 0.0, 1.0);
        float petal = length(p - dir * (0.15 + 0.55 * h)) - mix(0.07, 0.27, h);
        float m = clamp(0.5 + 0.5 * (petal - d) / 0.08, 0.0, 1.0);
        d = mix(petal, d, m) - 0.08 * m * (1.0 - m);
    }
    return d;
}

float flowerShadow(vec2 pos) {
    vec2 g = (pos + vec2(time * 0.4, 0.0)) / 16.0;
    vec2 cell = floor(g);
    float r = fract(sin(dot(cell, vec2(12.9898, 78.233))) * 43758.5453);
    vec2 q = (fract(g) - 0.5) * 16.0 / (2.5 + 1.5 * r);
    float a = r * 6.2832;
    q = mat2(cos(a), sin(a), -sin(a), cos(a)) * q;
    return 1.0 - smoothstep(-0.18, 0.18, flowerShape(q));
}

vec3 sandDetail(vec2 uv) {
    vec3 average = textureLod(diffuseMap, vec2(0.5), 12.0).rgb;
    vec2 cell = floor(uv), f = fract(uv);
    vec2 dx = dFdx(uv) * 0.4, dy = dFdy(uv) * 0.4;
    vec3 sum = vec3(0.0);
    float squares = 0.0;
    for (int j = 0; j < 2; ++j)
        for (int i = 0; i < 2; ++i) {
            vec2 corner = vec2(i, j);
            vec2 id = cell + corner;
            vec2 random = fract(sin(vec2(dot(id, vec2(127.1, 311.7)),
                                         dot(id, vec2(269.5, 183.3)))) * 43758.5453);
            vec2 sampleUV = 0.4 + 0.2 * random + (f - corner) * 0.4;
            vec2 w2 = mix(1.0 - f, f, corner);
            w2 = w2 * w2 * (3.0 - 2.0 * w2);
            float w = w2.x * w2.y;
            sum += w * (textureGrad(diffuseMap, sampleUV, dx, dy).rgb - average);
            squares += w * w;
        }
    return sum / sqrt(squares);
}

float noise(vec2 p) {
    vec2 i = floor(p), f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    vec4 h = fract(sin(vec4(dot(i, vec2(127.1, 311.7)), dot(i + vec2(1, 0), vec2(127.1, 311.7)),
                            dot(i + vec2(0, 1), vec2(127.1, 311.7)), dot(i + vec2(1, 1), vec2(127.1, 311.7)))) * 43758.5453);
    return mix(mix(h.x, h.y, f.x), mix(h.z, h.w, f.x), f.y);
}

vec3 pointLight(vec3 pos, vec3 color, float radius) {
    float d = length(pos - vWorldPos);
    float att = clamp(1.0 - d / radius, 0.0, 1.0);
    return color * (att * att * 1.4);
}

void main() {
    vec3 n = normalize(vNormal);
    float diff = max(dot(n, normalize(vec3(0.5, 0.8, 0.3))), 0.0);

    vec3 base = vec3(0.93, 0.82, 0.53) + sandDetail(vUV * 1.5) * 1.6;
    vec2 w = vWorldPos.xz;
    float near = 1.0 - smoothstep(20.0, 70.0, length(cameraPos - vWorldPos));
    float grain = noise(w * 7.0) - 0.5;
    float ripple = sin(w.y * 3.0 + noise(w * 0.3) * 9.0);
    base *= 1.0 + near * (0.10 * grain + 0.08 * ripple) + 0.18 * (noise(w * 0.6) - 0.5);
    base = mix(vec3(0.50, 0.38, 0.52), base, smoothstep(0.68, 0.74, n.y));

    float ambient = mix(0.82, 0.16, nightFactor);
    float diffMul = mix(0.20, 0.10, nightFactor);
    vec3 lit = base * (ambient + diffMul * diff);
    lit = mix(lit, lit * vec3(0.35, 0.50, 0.85), smoothstep(-1.0, -10.0, vWorldPos.y));
    lit *= 1.0 - mix(0.18, 0.04, nightFactor) * flowerShadow(vWorldPos.xz) * step(0.75, n.y);

    if (nightFactor > 0.01) {
        vec3 lights = pointLight(krustyLightPos, vec3(1.0, 0.76, 0.35), 34.0)
                    + pointLight(chumLightPos,   vec3(0.22, 0.95, 0.68), 26.0)
                    + pointLight(gloveLightPos,  vec3(1.0, 0.38, 0.78), 42.0);
        lit += lights * nightFactor;
    }

    vec3 fogDay   = vec3(0.17, 0.62, 0.89);
    vec3 fogNight = vec3(0.03, 0.07, 0.16);
    float fog = smoothstep(45.0, 170.0, length(cameraPos - vWorldPos));
    FragColor = vec4(mix(lit, mix(fogDay, fogNight, nightFactor), fog), 1.0);
}