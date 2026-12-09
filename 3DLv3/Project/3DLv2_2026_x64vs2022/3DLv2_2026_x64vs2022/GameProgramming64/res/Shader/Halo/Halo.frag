#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform vec3 lightColor;
uniform float intensity;

void main() {
    float dist = length(TexCoords - vec2(0.5)) * 2.0;

    if (dist > 1.0) discard;

    float glow = exp(-dist * dist * 5.0) * smoothstep(1.0, 0.1, dist);

    vec3 col = mix(lightColor, vec3(1.0, 0.95, 0.85), pow(glow, 2.5));

    FragColor = vec4(col * glow * intensity, 1.0);
}