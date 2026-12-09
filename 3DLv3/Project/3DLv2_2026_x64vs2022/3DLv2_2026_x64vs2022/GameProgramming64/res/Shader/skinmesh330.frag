#version 330 core

//uniform vec3 lightVec;
//uniform vec3 lightAmbientColor;
//uniform vec3 lightDiffuseColor;
vec3 lightVec = vec3(0.0, -1.0, 0.0);
vec3 lightAmbientColor = vec3(0.8, 0.8, 0.8);
vec3 lightDiffuseColor = vec3(1.0,1.0,0.8);
//uniform vec3 eyeVec;
// カメラ（視点）位置
uniform vec3 viewPos;

uniform vec4 Ambient;
uniform vec4 Diffuse;
uniform vec3 Specular;
uniform vec3 Emissive;
uniform float Pow;
uniform float cnt;
uniform sampler2D Sampler;
uniform int TextureFlg;

// 頂点シェーダーから受け取る変数
in vec3 FragPos;        // フラグメントのワールド座標
in vec3 Normal;         // 法線ベクトル
in vec2 TexCoord0;  // テクスチャ座標（gl_TexCoord[0]の代わり）

// フラグメント出力（gl_FragColorの代わり）
out vec4 FragColor;

void main(void)
{
    vec3 eyeVec = normalize(FragPos - viewPos); // 視点ベクトルを計算
    vec3 normal = normalize(Normal); // 補間された法線を正規化しておくと安全です
    float NL = dot(normal, lightVec); 
    vec3 Reflect = normalize(2.0 * NL * normal - lightVec);
    float specular = pow(clamp(dot(Reflect, eyeVec), 0.0, 1.0), max(Pow, 0.0001));

    vec4 texColor;
    if (TextureFlg == -1)
    {
        texColor = vec4(1.0, 1.0, 1.0, 1.0);
    }
    else
    {
        texColor = texture(Sampler, TexCoord0);
    }

    vec3 diffuseTerm  = Diffuse.rgb * clamp(NL, 0.0, 1.0) * lightDiffuseColor;
    vec3 ambientTerm  = Ambient.rgb * lightAmbientColor;
    vec3 specularTerm = specular * Specular; // 必要なら * lightDiffuseColor を掛ける

    // DiffuseとAmbientにのみテクスチャを適用し、ハイライトと発光を後から加算
    vec3 finalColor = texColor.rgb * (diffuseTerm + ambientTerm) + specularTerm;// + Emissive;

    // アルファ値はテクスチャとDiffuseの掛け算にする
    float finalAlpha = texColor.a * Diffuse.a;

    //FragColor = vec4(finalColor, finalAlpha);

	FragColor= texColor * (Diffuse * clamp(NL,0,1.0)* vec4(lightDiffuseColor,1.0)+ Ambient * vec4(lightAmbientColor,1.0) + vec4(specular*Specular + Emissive,1.0));

}