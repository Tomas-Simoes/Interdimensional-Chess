#version 330 core

in vec3 TexCoords;
out vec4 FragColor;

uniform vec3 topColor;      // Cor do topo do céu
uniform vec3 horizonColor;  // Cor do horizonte
uniform vec3 bottomColor;   // Cor de baixo

void main() {
    float height = normalize(TexCoords).y;
    
    vec3 color;
    
    if (height > 0.0) {
        color = mix(horizonColor, topColor, height);
    } else {
        color = mix(bottomColor, horizonColor, height + 1.0);
    }
    
    FragColor = vec4(color, 1.0);
}