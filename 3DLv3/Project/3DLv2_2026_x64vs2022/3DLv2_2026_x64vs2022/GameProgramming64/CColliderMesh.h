#ifndef CCOLLIDERMESH_H
#define CCOLLIDERMESH_H
#include "CModel.h"
#include "CColliderTriangle.h"
#include "CModelX.h"

/*
モデルデータから三角コライダの生成
*/
class CColliderMesh
{
public:
	CColliderMesh();
	~CColliderMesh();
	//Set(親, 親行列, モデル)
	//モデルから三角コライダの生成
	void Set(CCharacter3* parent, CMatrix* matrix, CModel* model);
	void Set(CCharacter3* parent, CMatrix* matrix, CMesh* model);
private:
	//三角コライダの配列作成
	CColliderTriangle* mpColliderTriangles;
};

class CColliderModelX
{
public:
	void Set(CCharacter3* parent, CMatrix* matrix, CModelX* model)
	{
		for (auto frame : model->Frames())
		{
			if (frame->mpMesh)
			{
				mpColliderMeshes.push_back(
					std::make_unique<CColliderMesh>());
				mpColliderMeshes.back()->Set(parent, matrix, frame->mpMesh);
			}
		}
	}

private:
	std::vector<std::unique_ptr<CColliderMesh>> mpColliderMeshes;
};

#endif
