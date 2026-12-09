#version 330 core

out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord0;

// 2Dテクスチャサンプラー
//uniform sampler2D texture_diffuse;
uniform sampler2D Sampler;

// カメラ（視点）位置
uniform vec3 viewPos;

// 点光源のパラメータ
uniform vec3 lightPos;       // 光源の位置（例: 電球のフィラメント座標）
uniform vec3 lightColor;     // 光の色（暖かい電球色: vec3(1.0, 0.75, 0.45) など）

void main() {
    // テクスチャから基本色（アルベド）を取得
    //texture_diffuse = Sampler; // Samplerをtexture_diffuseに割り当てる
    vec3 texColor = texture(Sampler, TexCoord0).rgb;
    
    // 0. 環境光 (Ambient) - 暗闇でも薄っすらテクスチャが見える程度に極小化
    vec3 ambient = 0.03 * lightColor * texColor;
    
    // ベクトルの正規化
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos); // フラグメントから光源への方向
    
    // 1. 拡散光 (Diffuse) - 暖かく広がる光の計算
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor * texColor;
    
    // 2. 鏡面光 (Specular) - テクスチャ上のほのかなハイライト
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 16.0); // 16.0はハイライトの滑らかさ
    vec3 specular = spec * lightColor * 0.2; // テクスチャの質感を損なわない程度に抑える
    
    // 3. 距離減衰 (Attenuation)
    float distance = length(lightPos - FragPos);
    // 電球近くは明るく、離れるとなめらかに衰退する減衰係数
    float attenuation = 1.0 / (1.0 + 0.0714 * distance + 0.017 * distance * distance);
    
    // 減衰を適用して合成
    diffuse  *= attenuation;
    specular *= attenuation;
    
    vec3 finalColor = ambient + diffuse + specular;
    
    FragColor = vec4(finalColor, 1.0);
}