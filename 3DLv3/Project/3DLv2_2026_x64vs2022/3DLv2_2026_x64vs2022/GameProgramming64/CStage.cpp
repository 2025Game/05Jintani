#include "CStage.h"

//モデルデータの指定
#define MODEL_STAGE "res\\school1F\\school1F.obj", "res\\school1F\\school1F.mtl"

//静的メンバ変数の定義
CModel CStage::msModel;

CStage::CStage()
{
	//モデルデータがなければ読み込み
	if (msModel.Triangles().empty())
	{
		msModel.Load(MODEL_STAGE);
	}
	//モデルポインタの設定
	mpModel = &msModel;

}

void CStage::Update()
{
	CTransform::Update();
}
