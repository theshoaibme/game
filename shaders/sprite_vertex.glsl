#version 120

attribute vec2 aPos;
attribute vec2 aTexCoords;

varying vec2 TexCoords;
varying vec4 Color;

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
    // For Mode 3 (backgrounds), flip Y to match image orientation
    float texY = aTexCoords.y;
    if (uMode == 3) {
        texY = 1.0 - aTexCoords.y;
    }
    
    TexCoords = vec2(
        uUVRect.x + aTexCoords.x * uUVRect.z,
        uUVRect.y + texY * uUVRect.w
    );
    
    Color = uColor;
    gl_Position = uMVP * vec4(pos, 0.0, 1.0);
}
