#include "CShaderMesh.h"
#include "CModel.h"
#include "CModelX.h"
#include "glew.h"

void CShaderMesh::CreateVertexBuffer(CModel* model)
{
	//メッシュ毎に一回作成すればよい
	if (mVertexBufferId > 0)
		return;
	CVertex* mpVertexes = new CVertex[model->Triangles().size() * 3];
	int idx = 0;
	for (int i = 0; i < model->Material().size(); i++)
	{
		int w = idx;
		for (int j = 0; j < model->Triangles().size(); j++)
		{
			if (i == model->Triangles()[j].MaterialIdx())
			{
				model->Material()[i]->VertexNum(model->Material()[i]->VertexNum() + 3);
				mpVertexes[idx].mPosition = model->Triangles()[j].V0();
				mpVertexes[idx].mNormal = model->Triangles()[j].N0();
				mpVertexes[idx++].mTextureCoords = model->Triangles()[j].U0();
				mpVertexes[idx].mPosition = model->Triangles()[j].V1();
				mpVertexes[idx].mNormal = model->Triangles()[j].N1();
				mpVertexes[idx++].mTextureCoords = model->Triangles()[j].U1();
				mpVertexes[idx].mPosition = model->Triangles()[j].V2();
				mpVertexes[idx].mNormal = model->Triangles()[j].N2();
				mpVertexes[idx++].mTextureCoords = model->Triangles()[j].U2();
			}
		}
		//マテリアル毎の頂点数を追加する
		mMaterialVertexCount.push_back(idx - w);
		//マテリアルを追加する
		mvpMaterial.push_back(model->Material()[i]);
	}
	//頂点バッファの作成
	glGenBuffers(1, &mVertexBufferId);
	//頂点バッファをバインド
	glBindBuffer(GL_ARRAY_BUFFER, mVertexBufferId);
	//バインドしたバッファにデータを転送
	glBufferData(GL_ARRAY_BUFFER
		, sizeof(CVertex) * model->Triangles().size() * 3
		, mpVertexes, GL_STATIC_DRAW);
	//バインド解除
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void CShaderMesh::CreateVertexBuffer(CMesh* model)
{
	//メッシュ毎に一回作成すればよい
	if (mVertexBufferId > 0)
		return;
	model->CreateVertexBuffer();
	mVertexBufferId = model->VertexBufferId();
	for(auto mat : model->Material())
	{
		mvpMaterial.push_back(mat);
		mMaterialVertexCount.push_back(mat->VertexNum());
	}
	return;
}
