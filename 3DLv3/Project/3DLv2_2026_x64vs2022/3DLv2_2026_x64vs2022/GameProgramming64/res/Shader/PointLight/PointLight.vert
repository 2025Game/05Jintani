#version 330 core

layout (location = 0) in vec3 aPos;        // 頂点位置
layout (location = 1) in vec3 aNormal;     // 法線ベクトル
layout (location = 2) in vec2 aTexCoords;  // テクスチャ座標 (UV)

out vec3 FragPos;      // ワールド空間での座標
out vec3 Normal;       // ワールド空間での法線
out vec2 TexCoord0;    // テクスチャ座標

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    FragPos = vec3(model * vec4(aPos, 1.0));
    
    // 非等方スケーリングに対応した法線変換
    Normal = mat3(transpose(inverse(model))) * aNormal;
    
    TexCoord0 = aTexCoords;
    
    gl_Position = projection * view * vec4(FragPos, 1.0);
}