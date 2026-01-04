#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec3 Color;
in vec2 TexCoord;

out vec4 FragColor;

uniform vec3 lightDir;        // Direção da luz (sol)
uniform vec3 lightColor;      // Cor da luz
uniform float lightIntensity; // Intensidade da luz
uniform vec3 ambientColor;    // Cor ambiente (muda com dia/noite)
uniform vec3 viewPos;         // Posição da câmara

uniform sampler2D diffuseTex;
uniform int useTexture;

void main() {

    vec3 baseColor;
    if (useTexture == 1) {
        baseColor = texture(diffuseTex, TexCoord).rgb;
    } else {
        baseColor = Color;
    }
    

    vec3 ambient = ambientColor * baseColor;
    

    vec3 norm = normalize(Normal);
    vec3 lightDirection = normalize(-lightDir);
    

    float diff = max(dot(norm, lightDirection), 0.0);
    
    diff = pow(diff, 1.2); // Expoente > 1 = mais contraste
    
    vec3 diffuse = diff * lightColor * lightIntensity * baseColor;
    
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDirection, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 64.0); // Shininess aumentado
    
    vec3 specular = spec * lightColor * lightIntensity * 0.5 * diff; // Vinculado ao diff
    
    float shadowFactor = smoothstep(-0.2, 0.1, dot(norm, lightDirection));
    
    vec3 finalColor = ambient + (diffuse + specular) * shadowFactor;
    
    float luminance = dot(finalColor, vec3(0.299, 0.587, 0.114));
    finalColor = mix(finalColor, vec3(luminance), 0.05); // 5% dessaturação
    
    FragColor = vec4(finalColor, 1.0);
}
