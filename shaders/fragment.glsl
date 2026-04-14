#version 330 core

struct DirectionalLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
};

struct FlashLight {
    vec3 position;
    float intensity;
    float decay;
};

#define MAX_POINT_LIGHTS 4

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;
out vec4 FragColor;

uniform vec3 viewPos;
uniform sampler2D diffuseTex;
uniform vec3 objectColor;
uniform DirectionalLight dirLight;
uniform PointLight pointLights[MAX_POINT_LIGHTS];
uniform int numPointLights;
uniform FlashLight flashLight;

vec3 calcDirectionalLight(DirectionalLight light, vec3 normal, vec3 viewDir, vec3 albedo) {
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(normal, lightDir), 0.0);

    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);

    vec3 ambient = light.ambient * albedo;
    vec3 diffuse = light.diffuse * diff * albedo;
    vec3 specular = light.specular * spec;
    return ambient + diffuse + specular;
}

vec3 calcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 albedo) {
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(normal, lightDir), 0.0);

    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);

    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * distance * distance);

    vec3 ambient = light.ambient * albedo;
    vec3 diffuse = light.diffuse * diff * albedo;
    vec3 specular = light.specular * spec;
    return (ambient + diffuse + specular) * attenuation;
}

vec3 calcFlashLight(FlashLight light, vec3 fragPos) {
    float d = length(light.position - fragPos);
    float falloff = exp(-light.decay * d * 0.1);
    return vec3(1.0, 0.4, 0.1) * light.intensity * falloff;
}

void main() {
    vec3 albedo = texture(diffuseTex, TexCoord).rgb * objectColor;
    vec3 normal = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);

    vec3 result = calcDirectionalLight(dirLight, normal, viewDir, albedo);

    int clampedCount = clamp(numPointLights, 0, MAX_POINT_LIGHTS);
    for (int i = 0; i < clampedCount; ++i) {
        result += calcPointLight(pointLights[i], normal, FragPos, viewDir, albedo);
    }

    result += calcFlashLight(flashLight, FragPos);
    FragColor = vec4(result, 1.0);
}
