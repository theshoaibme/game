#version 120

varying vec3 FragPos;
varying vec3 Normal;
varying vec2 TexCoord;

uniform sampler2D texture_diffuse1;
uniform vec3 lightPos;
uniform vec3 viewPos;

void main() {
    vec3 color = texture2D(texture_diffuse1, TexCoord).rgb;
    
    // Ambient
    vec3 ambient = 0.2 * color;
    
    // Diffuse
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * color;
    
    // Specular
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    vec3 specular = vec3(0.5) * spec;
    
    gl_FragColor = vec4(ambient + diffuse + specular, 1.0);
}
