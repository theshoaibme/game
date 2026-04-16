#version 330 core
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoords;

out vec2 TexCoords;
out vec4 Color;

uniform mat4 uMVP;
uniform vec4 uUVRect; // [x, y, w, h]
uniform vec4 uColor;
uniform float uTime;
uniform int uMode;

void main() {
    vec2 pos = aPos;
    
    // Wind Sway for clouds (Mode 2)
    if (uMode == 2) {
        pos.x += sin(uTime * 1.5 + pos.y) * 0.1;
    }

    // Transform coordinates based on uvRect
    // TexCoords mapping: [0, 1] -> [uUVRect.x, uUVRect.x + uUVRect.z]
    // For Mode 3 (backgrounds), flip Y to match image orientation
    float texY = aTexCoords.y;
    if (uMode == 3) {
        texY = 1.0 - aTexCoords.y;  // Flip for background textures
    }
    
    TexCoords = vec2(
        uUVRect.x + aTexCoords.x * uUVRect.z,
        uUVRect.y + texY * uUVRect.w
    );
    
    Color = uColor;
    gl_Position = uMVP * vec4(pos, 0.0, 1.0);
}
