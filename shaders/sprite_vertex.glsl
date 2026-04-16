#version 333 core
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoords;
layout (location = 2) in vec4 aColor;

out vec2 TexCoords;
out vec4 Color;

uniform mat4 projection;
uniform mat4 view;

void main() {
    TexCoords = aTexCoords;
    Color = aColor;
    gl_Position = projection * view * vec4(aPos, 0.0, 1.0);
}
