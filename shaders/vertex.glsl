#version 120

attribute vec3 aPos;
attribute vec3 aNormal;
attribute vec2 aTexCoord;

varying vec3 FragPos;
varying vec3 Normal;
varying vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    vec4 worldPos = model * vec4(aPos, 1.0);
    FragPos = worldPos.xyz;
    
    // Manual inverse-transpose matrix calculation for GLSL 1.20 if needed, 
    // but here we just use the model matrix. 
    // Note: GLSL 1.20 doesn't have transpose() or inverse()
    Normal = mat3(model) * aNormal; 
    
    TexCoord = aTexCoord;
    gl_Position = projection * view * worldPos;
}
