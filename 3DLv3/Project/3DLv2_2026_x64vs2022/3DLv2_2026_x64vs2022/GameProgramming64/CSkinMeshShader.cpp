#include "glew.h"
#include "CSkinMeshShader.h"
#include "CVertex.h"
#include "CShader.h"
#include "CActionCamera.h"
#include "CShadowMap.h"
#include "CMaterial.h"

#define LIGHT_POS 0.0f, 2.15f, 0.0f
#define LIGHT_COLOR 1.5f, 1.1f, 0.7f	//1.0f, 0.75f, 0.45f

//#define POINT_LIGHT_SHADER_VERTEX_PATH "res\\Shader\\PointLight\\PointLight.vert"
#define POINT_LIGHT_SHADER_VERTEX_PATH "res\\Shader\\shadow330_1.vert"
#define POINT_LIGHT_SHADER_PIXEL_PATH "res\\Shader\\PointLight\\PointLight.frag"

/*
void CSkinMeshShader::Render()
{
	//シェーダーを有効にする
	Enable();

	//
	//ライト設定
	//
	CVector vec(LIGHT_POS), ambient(0.9f, 0.9f, 0.9f), diffuse(LIGHT_COLOR);
	//vec = vec.Normalize();
	glUniform3fv(glGetUniformLocation(GetProgram(), "lightPos"), 1, (float*)&vec);
	glUniform3fv(glGetUniformLocation(GetProgram(), "lightColor"), 1, (float*)&diffuse);

	glUniform3fv(glGetUniformLocation(GetProgram(), "viewPos"), 1, (float*)&CActionCamera::Instance()->Position());

	//スキンメッシュ行列設定
	glUniformMatrix4fv(glGetUniformLocation(GetProgram(), "CombiledMat"), mFrameSize, GL_FALSE, mpCombined->M());
	glUniformMatrix4fv(glGetUniformLocation(GetProgram(), "OffsetMat"), mFrameSize, GL_FALSE, mpSkinOffset->M());

	CMatrix modelview, projection;
	glGetFloatv(GL_MODELVIEW_MATRIX, modelview.M());
	// 現在の透視変換行列を保存しておく
	glGetFloatv(GL_PROJECTION_MATRIX, projection.M());
	glUniformMatrix4fv(glGetUniformLocation(GetProgram(), "ModelView"), 1, GL_FALSE, modelview.M());
	glUniformMatrix4fv(glGetUniformLocation(GetProgram(), "Projection"), 1, GL_FALSE, projection.M());

	glUniformMatrix4fv(glGetUniformLocation(GetProgram(), "TextureMatrix1"), 1, GL_FALSE, CShadowMap::msDepthTextureMatrix.M());

	// テクスチャユニット1を指定する
	glUniform1i(glGetUniformLocation(GetProgram(), "DepthTexture"), 1);

	//頂点バッファをバインドする
	glBindBuffer(GL_ARRAY_BUFFER, mVertexBufferId);

	const int POSITION_LOC = 0;
	const int NORMAL_LOC = 1;
	const int TEXCOORD_LOC = 2;
	const int WEIGHT_LOC = 3;
	const int WINDEX_LOC = 4;

	//頂点座標の位置を設定
	int idx = 0;
	glEnableVertexAttribArray(POSITION_LOC);
	glVertexAttribPointer(POSITION_LOC, 3, GL_FLOAT, GL_TRUE, sizeof(CVertex), (void*)idx);

	//法線ベクトルの位置を設定
	idx += sizeof(CVector);
	glEnableVertexAttribArray(NORMAL_LOC);
	glVertexAttribPointer(NORMAL_LOC, 3, GL_FLOAT, GL_TRUE, sizeof(CVertex), (void*)idx);

	//テクスチャマッピングデータの位置を設定
	idx += sizeof(CVector);
	glEnableVertexAttribArray(TEXCOORD_LOC);
	glVertexAttribPointer(TEXCOORD_LOC, 2, GL_FLOAT, GL_TRUE, sizeof(CVertex), (void*)idx);

	//スキンウェイトデータの位置を設定
	idx += sizeof(CVector);
	glEnableVertexAttribArray(WEIGHT_LOC);
	glVertexAttribPointer(WEIGHT_LOC, 4, GL_FLOAT, GL_TRUE, sizeof(CVertex), (void*)idx);
	//スキンウェイトのインデックスデータの位置を設定
	idx += sizeof(float) * 4;
	glEnableVertexAttribArray(WINDEX_LOC);
	glVertexAttribPointer(WINDEX_LOC, 4, GL_FLOAT, GL_FALSE, sizeof(CVertex), (void*)idx);

	//マテリアル毎に頂点を描画します
	int k = 0;
	for (size_t i = 0; i < mvpMaterial->size(); i++) {
		//マテリアルの値をシェーダーに設定
		SetShader(mvpMaterial[i]);
		//三角形描画、開始頂点番号、描画に使用する頂点数
		glDrawArrays(GL_TRIANGLES, k, mvpMaterial[i]->VertexNum());	//DrawArrays:VertexIndexなし
		//開始位置計算
		k += mvpMaterial[i]->VertexNum();
		//マテリアルの解除
		mvpMaterial[i]->Disabled();
	}

	//無効にする
	glDisableVertexAttribArray(WINDEX_LOC);
	glDisableVertexAttribArray(WEIGHT_LOC);
	glDisableVertexAttribArray(TEXCOORD_LOC);
	glDisableVertexAttribArray(NORMAL_LOC);
	glDisableVertexAttribArray(POSITION_LOC);

	//頂点バッファのバインド解除
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	//シェーダーを無効にする
	Disable();
}

//
//マテリアルの値をシェーダーに設定する
//
void CSkinMeshShader::SetShader(CMaterial* material) {
	//	float mColorRGBA[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	int AmbientId = glGetUniformLocation(GetProgram(), "Ambient");  //カラー設定
	glUniform4fv(AmbientId, 1, (GLfloat*)material->Diffuse());

	int DiffuseId = glGetUniformLocation(GetProgram(), "Diffuse");  //カラー設定
	glUniform4fv(DiffuseId, 1, (GLfloat*)material->Diffuse());

	//int ColorRGAB_ID = glGetUniformLocation(getProgram(), "ColorRGBA");  //カラー設定　重ねてカラーの表示
	//glUniform4fv(ColorRGAB_ID, 1, (GLfloat*)mColorRGBA);

	int PowId = glGetUniformLocation(GetProgram(), "Pow");  //強さを設定
	glUniform1f(PowId, material->Power());

	int SpecularId = glGetUniformLocation(GetProgram(), "Specular");  //カラー設定
	glUniform3fv(SpecularId, 1, (GLfloat*)material->Specular());

	int EmissiveId = glGetUniformLocation(GetProgram(), "Emissive");  //カラー設定
	glUniform3fv(EmissiveId, 1, (GLfloat*)material->Emissive());
	GLint samplerId = glGetUniformLocation(GetProgram(), "Sampler");
	GLint textureFlg = glGetUniformLocation(GetProgram(), "TextureFlg");
	//if (material->mTextureId > 0) {
	if (material->Texture()->Id()) {
		//テクスチャあり
		material->Enabled();
		glUniform1i(samplerId, 0);//GL_TEXTURE0を適用
		glUniform1i(textureFlg, 0);//GL_TEXTURE0を適用
	}
	else
	{
		//テクスチャなし
		glUniform1i(textureFlg, -1);//GL_TEXTURE1を適用
	}
}
*/

void CSkinMeshShader::BindBuffer(const std::vector<CVertex>& vertex)
{
	glGenBuffers(1, &mVertexBufferId);
	//頂点バッファをバインド
	glBindBuffer(GL_ARRAY_BUFFER, mVertexBufferId);
	//バインドしたバッファにデータを転送
	glBufferData(GL_ARRAY_BUFFER
		, sizeof(CVertex) * vertex.size()
		, vertex.data(), GL_STATIC_DRAW);
	//バインド解除
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}
