#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoords;

out vec2 TexCoords;

uniform mat4 view;
uniform mat4 projection;
uniform vec3 lightPos;
uniform float haloSize;

void main() {
    TexCoords = aTexCoords;

    vec3 cameraRight = vec3(view[0][0], view[1][0], view[2][0]);
    vec3 cameraUp    = vec3(view[0][1], view[1][1], view[2][1]);

    vec3 worldPos = lightPos
                  + cameraRight * aPos.x * haloSize
                  + cameraUp    * aPos.y * haloSize;

    gl_Position = projection * view * vec4(worldPos, 1.0);
}