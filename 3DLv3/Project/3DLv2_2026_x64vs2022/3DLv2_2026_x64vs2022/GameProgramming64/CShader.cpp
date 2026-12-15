#include <stdio.h>
#include <stdlib.h>

#include "glew.h"
#include "CShader.h"
#include "CMaterial.h"
#include "CVertex.h"
#include "CShaderMesh.h"
#include "CMatrix.h"
#include "CActionCamera.h"

CShader::CShader()
	: mProgram(0)
	, compiled(0)
	, linked(0)
{
}
CShader::CShader(const char* vertexPath, const char* pixelPath){
	Load(vertexPath, pixelPath);
}
bool CShader::readFile(GLuint program, GLuint shader, const char *file) {
	FILE *fp;
	if (!(fp = fopen(file, "rb"))) {
		printf("ファイルが開けません[%s]\n", file);
		return false;
	}
	fseek(fp, 0, SEEK_END);
	int size = ftell(fp);
	fseek(fp, 0, SEEK_SET);
	GLchar *code = new char[size];
	fread(code, size, 1, fp);
	fclose(fp);

	glShaderSource(shader, 1, (const GLchar **)&code, &size);
	glCompileShader(shader);
	glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);

	if (compiled == GL_FALSE) {
		GLint length;
		GLchar *log;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
		log = (GLchar*)malloc(length);
		glGetShaderInfoLog(shader, length, &length, log);
		fprintf(stderr, "compile log='%s'\n", log);
		free(log);
	}
	delete[] code;

	glAttachShader(program, shader);
	glLinkProgram(program);

	glGetProgramiv(program, GL_LINK_STATUS, &linked);

	if (linked == GL_TRUE) {
		//glUseProgram(program);
	}
	else {
		GLint length;
		GLchar *log;
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
		log = (GLchar*)malloc(length);
		glGetProgramInfoLog(program, length, &length, log);
		fprintf(stderr, "link log='%s'\n", log);
		free(log);
	}


	glDeleteShader(shader);
	//glDeleteShader(flagShader);

	return true;

}
bool CShader::Load(const char* vertexPath, const char* flagPath){
	mProgram = glCreateProgram();
	if (vertexPath) {

		bool ret = readFile(mProgram, glCreateShader(GL_VERTEX_SHADER), vertexPath);
		if (!ret) return false;
	}
	if (flagPath) {

		bool ret = readFile(mProgram, glCreateShader(GL_FRAGMENT_SHADER), flagPath);
		if (!ret) return false;
	}


	return true;

}
CShader::~CShader(){
	glDeleteProgram(mProgram);

}
void CShader::Enable(){
	glUseProgram(mProgram);
}
void CShader::Disable(){
	glUseProgram(0);
}

/*
マテリアルの値をシェーダーに設定する
*/
void CShader::Material(CMaterial* material) {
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


#define LIGHT_POS -15.0f, 1.15f, 15.0f
#define LIGHT_COLOR 1.0f, 0.75f, 0.45f	//1.0f, 0.75f, 0.45f 1.5f, 1.1f, 0.7f

void CShader::Render(CShaderMesh* shaderMesh, CMatrix* combined)
{
	//シェーダーを有効にする
	Enable();

	//スキンメッシュの行列配列を設定する
	for (size_t i = 0; i < shaderMesh->FrameSize(); i++) {
		shaderMesh->Transform()[i] = shaderMesh->SkinOffset()[i] * combined[i];
	}

	//ライト設定
	CVector vec(LIGHT_POS), diffuse(LIGHT_COLOR);
	glUniform3fv(glGetUniformLocation(GetProgram(), "lightPos"), 1, (float*)&vec);
	glUniform3fv(glGetUniformLocation(GetProgram(), "lightColor"), 1, (float*)&diffuse);

	//カメラの位置を設定
	glUniform3fv(glGetUniformLocation(GetProgram(), "viewPos"), 1, (float*)&CActionCamera::Instance()->Position());

	//スキンメッシュ行列設定
	int MatrixLocation = glGetUniformLocation(GetProgram(), "Transforms");
	glUniformMatrix4fv(MatrixLocation, shaderMesh->FrameSize(), GL_FALSE, shaderMesh->Transform().get()->M());

	//現在の透視変換行列を保存しておく
	CMatrix modelview, projection;
	glGetFloatv(GL_MODELVIEW_MATRIX, modelview.M());
	glGetFloatv(GL_PROJECTION_MATRIX, projection.M());
	glUniformMatrix4fv(glGetUniformLocation(GetProgram(), "ModelView"), 1, GL_FALSE, modelview.M());
	glUniformMatrix4fv(glGetUniformLocation(GetProgram(), "Projection"), 1, GL_FALSE, projection.M());

	//頂点バッファをバインドする
	glBindBuffer(GL_ARRAY_BUFFER, shaderMesh->VertexBufferId());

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
	for (size_t i = 0; i < shaderMesh->Material().size(); i++) {
		//マテリアルの値をシェーダーに設定
		Material(shaderMesh->Material()[i]);
		//三角形描画、開始頂点番号、描画に使用する頂点数
		glDrawArrays(GL_TRIANGLES, k, shaderMesh->MaterialVertexCount()[i]);	//DrawArrays:VertexIndexなし
		//開始位置計算
		k += shaderMesh->MaterialVertexCount()[i];
		//マテリアルの解除
		shaderMesh->Material()[i]->Disabled();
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
