#version 330 core
in vec2 TexCoords;
in vec4 Color;

out vec4 FragColor;

uniform sampler2D sprite;
uniform int uMode; // 0: Texture, 1: Gradient (unused), 2: Animated Cloud Overlay, 3: Background Texture (no chroma-key)
uniform float uTime;

void main() {
    if (uMode == 3) {
        // Mode 3: Direct background texture with NO chroma-key (clean full-screen quad)
        vec4 texColor = texture(sprite, TexCoords);
        FragColor = texColor * Color;
        return;
    }

    if (uMode == 0 || uMode == 2) {
        vec2 uv = TexCoords;
        
        // Mode 2: Animated Cloud "Wispiness" - shifts UVs slightly for organic movement
        if (uMode == 2) {
            float noise = sin(uv.x * 10.0 + uTime * 2.0) * 0.02 + sin(uv.y * 15.0 - uTime * 1.5) * 0.02;
            uv += vec2(noise, noise);
        }

        vec4 texColor = texture(sprite, uv);
        
        // Chroma-Key for Magenta (#FF00FF) - removes background from sprite sheets
        float magentaDist = length(texColor.rgb - vec3(1.0, 0.0, 1.0));
        if (magentaDist < 0.75) {
            discard;
        }
        if (texColor.r > 0.8 && texColor.b > 0.8 && texColor.g < 0.2) {
            discard;
        }

        // Mode 2: Subtle alpha fade for drifting look
        if (uMode == 2) {
            float drift = sin(uTime * 0.5 + uv.x * 5.0) * 0.15 + 0.85;
            texColor.a *= drift;
        }

        FragColor = texColor * Color;
    } else {
        // Mode 1: Fallback banded sunset gradient
        vec3 colorTop    = vec3(0.49, 0.11, 0.17); // Maroon
        vec3 colorMiddle = vec3(1.00, 0.38, 0.13); // Orange
        vec3 colorBottom = vec3(1.00, 0.70, 0.20); // Yellow-Orange
        
        vec3 finalColor = mix(
            mix(colorTop, colorMiddle, smoothstep(0.7, 0.35, TexCoords.y)),
            colorBottom,
            smoothstep(0.35, 0.0, TexCoords.y)
        );
        
        FragColor = vec4(finalColor, 1.0);
    }
    
    if (FragColor.a < 0.01)
        discard;
}
