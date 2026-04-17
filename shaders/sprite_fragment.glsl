#version 120

varying vec2 TexCoords;
varying vec4 Color;

uniform sampler2D sprite;
uniform int uMode; 
uniform float uTime;

void main() {
    vec4 fragOut;

    if (uMode == 3) {
        // Mode 3: Direct background texture with NO chroma-key
        vec4 texColor = texture2D(sprite, TexCoords);
        fragOut = texColor * Color;
    } else if (uMode == 0 || uMode == 2) {
        vec2 uv = TexCoords;
        
        // Mode 2: Animated Cloud "Wispiness"
        if (uMode == 2) {
            float noise = sin(uv.x * 10.0 + uTime * 2.0) * 0.02 + sin(uv.y * 15.0 - uTime * 1.5) * 0.02;
            uv += vec2(noise, noise);
        }

        vec4 texColor = texture2D(sprite, uv);
        
        // Chroma-Key for Magenta (#FF00FF and variations used in sheets)
        float magentaDist = length(texColor.rgb - vec3(1.0, 0.0, 1.0));
        if (magentaDist < 0.75) {
            discard;
        }
        if (texColor.r > 0.8 && texColor.b > 0.8 && texColor.g < 0.2) {
            discard;
        }

        // Mode 2: Subtle alpha fade
        if (uMode == 2) {
            float drift = sin(uTime * 0.5 + uv.x * 5.0) * 0.15 + 0.85;
            texColor.a *= drift;
        }

        fragOut = texColor * Color;
    } else if (uMode == 4) {
        // Mode 4: Solid Color (No texture)
        fragOut = Color;
    } else {
        // Mode 1: Fallback banded sunset gradient
        vec3 colorTop    = vec3(0.49, 0.11, 0.17); 
        vec3 colorMiddle = vec3(1.00, 0.38, 0.13); 
        vec3 colorBottom = vec3(1.00, 0.70, 0.20); 
        
        float t = TexCoords.y;
        vec3 finalColor;
        if (t > 0.5) {
            finalColor = mix(colorMiddle, colorTop, (t - 0.5) * 2.0);
        } else {
            finalColor = mix(colorBottom, colorMiddle, t * 2.0);
        }
        
        fragOut = vec4(finalColor, 1.0);
    }
    
    if (fragOut.a < 0.01)
        discard;

    gl_FragColor = fragOut;
}
