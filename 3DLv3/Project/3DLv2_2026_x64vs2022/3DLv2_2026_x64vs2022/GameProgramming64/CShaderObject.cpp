#include "glew.h"
#include "CShaderObject.h"
#include "CShaderMesh.h"
#include "CModelX.h"
#include "CVertex.h"
#include "CActionCamera.h"
#include "CMaterial.h"

void CShaderObject::Init(CShader* shader, CModel* model, CMatrix* combined, size_t frameSize)
{
	ShaderMesh().push_back(std::make_unique<CShaderMesh*>(new CShaderMesh(shader)));
	(*(ShaderMesh().back()))->CreateVertexBuffer(model);
	(*(ShaderMesh().back()))->FrameSize(frameSize);
}

void CShaderObject::Init(CShader* shader, CModelX* model)
{
	for(auto frame : model->Frames())
	{
		if(frame->Mesh() != nullptr)
		{
			ShaderMesh().push_back(std::make_unique<CShaderMesh*>(new CShaderMesh(shader)));
			(*(ShaderMesh().back()))->CreateVertexBuffer(frame->Mesh());
			(*(ShaderMesh().back()))->FrameSize(model->Frames().size());
		}
	}
}

#define LIGHT_POS -15.0f, 1.15f, 15.0f
#define LIGHT_COLOR 1.0f, 0.75f, 0.45f	//1.0f, 0.75f, 0.45f 1.5f, 1.1f, 0.7f

void CShaderObject::Render()
{

	for(auto shaderMesh : ShaderMesh())
	{
		(*shaderMesh)->Shader()->Render((*shaderMesh), Combined());
		
		continue;

		CShader* sd = (*shaderMesh)->Shader();
		//シェーダーを有効にする
		sd->Enable();

		//スキンメッシュの行列配列を設定する
		for (size_t i = 0; i < (*shaderMesh)->FrameSize(); i++) {
			(*shaderMesh)->Transform()[i] = (*shaderMesh)->SkinOffset()[i] * Combined()[i];
		}

		//ライト設定
		CVector vec(LIGHT_POS), diffuse(LIGHT_COLOR);
		glUniform3fv(glGetUniformLocation(sd->GetProgram(), "lightPos"), 1, (float*)&vec);
		glUniform3fv(glGetUniformLocation(sd->GetProgram(), "lightColor"), 1, (float*)&diffuse);

		//カメラの位置を設定
		glUniform3fv(glGetUniformLocation(sd->GetProgram(), "viewPos"), 1, (float*)&CActionCamera::Instance()->Position());

		//スキンメッシュ行列設定
		int MatrixLocation = glGetUniformLocation(sd->GetProgram(), "Transforms");
		glUniformMatrix4fv(MatrixLocation, (*shaderMesh)->FrameSize(), GL_FALSE, (*shaderMesh)->Transform().get()->M());

		//現在の透視変換行列を保存しておく
		CMatrix modelview, projection;
		glGetFloatv(GL_MODELVIEW_MATRIX, modelview.M());
		glGetFloatv(GL_PROJECTION_MATRIX, projection.M());
		glUniformMatrix4fv(glGetUniformLocation(sd->GetProgram(), "ModelView"), 1, GL_FALSE, modelview.M());
		glUniformMatrix4fv(glGetUniformLocation(sd->GetProgram(), "Projection"), 1, GL_FALSE, projection.M());

		//頂点バッファをバインドする
		glBindBuffer(GL_ARRAY_BUFFER, (*shaderMesh)->VertexBufferId());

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
		for (size_t i = 0; i < (*shaderMesh)->Material().size(); i++) {
			//マテリアルの値をシェーダーに設定
//			Material((*shaderMesh)->Material()[i]);
			//三角形描画、開始頂点番号、描画に使用する頂点数
			glDrawArrays(GL_TRIANGLES, k, (*shaderMesh)->MaterialVertexCount()[i]);	//DrawArrays:VertexIndexなし
			//開始位置計算
			k += (*shaderMesh)->MaterialVertexCount()[i];
			//マテリアルの解除
			(*shaderMesh)->Material()[i]->Disabled();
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
		sd->Disable();
	}

}



