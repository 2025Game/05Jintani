#version 330 core

uniform mat4 Transforms[128];	//スキニング行列
//uniform mat4 CombinedMat[64];	//スキニング行列
//uniform mat4 OffsetMat[64];	//スキニング行列
//uniform mat4 WorldMatrix;

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;
layout(location = 3) in vec4 weights;
layout(location = 4) in vec4 indices;

uniform mat4 ModelView; //モデルビュー行列
uniform mat4 Projection; //プロジェクション行列
uniform mat4 TextureMatrix1; // テクスチャ座標変換行列

// 出力
//フラグメントシェーダーに渡す変数
out vec3 FragPos; //モデルビュー座標
out vec3 Normal;//法線ベクトル
//フラグメントシェーダに渡すテクスチャ座標
out vec2 TexCoord0;	//テクスチャ
out vec4 TexCoord1;	//デプステクスチャ

void main(void)
{
    mat4 comb = mat4(0);
	comb += Transforms[int(indices.x)] * weights.x;
	comb += Transforms[int(indices.y)] * weights.y;
	comb += Transforms[int(indices.z)] * weights.z;
	comb += Transforms[int(indices.w)] * weights.w;

/*
	int idx0 = int(indices.x);
    int idx1 = int(indices.y);
    int idx2 = int(indices.z);
    int idx3 = int(indices.w);

    // CombinedMat * OffsetMat でスキニング行列を計算し、ウェイトを掛けて合成
    mat4 comb = mat4(0.0);
    
    comb += (CombinedMat[idx0] * OffsetMat[idx0]) * weights.x;
    comb += (CombinedMat[idx1] * OffsetMat[idx1]) * weights.y;
    comb += (CombinedMat[idx2] * OffsetMat[idx2]) * weights.z;
    comb += (CombinedMat[idx3] * OffsetMat[idx3]) * weights.w;
*/
    /*
    comb += (OffsetMat[idx0] * CombinedMat[idx0]) * weights.x;
    comb += (OffsetMat[idx1] * CombinedMat[idx1]) * weights.y;
    comb += (OffsetMat[idx2] * CombinedMat[idx2]) * weights.z;
    comb += (OffsetMat[idx3] * CombinedMat[idx3]) * weights.w;
    */

	//座標、法線、テクスチャ座標を求める
	FragPos = vec3(comb * vec4(aPosition,1));
    Normal = normalize(mat3(comb) * aNormal);
	TexCoord0 = aTexCoord;
	//デプステクスチャのテクスチャ座標を求める
	TexCoord1 = TextureMatrix1 * comb * vec4(aPosition,1);

	gl_Position = Projection * ModelView * vec4(FragPos,1);
}