#version 333 core
in vec2 TexCoords;
in vec4 Color;

out vec4 FragColor;

uniform sampler2D sprite;

void main() {
    FragColor = texture(sprite, TexCoords) * Color;
    if (FragColor.a < 0.1)
        discard;
}
