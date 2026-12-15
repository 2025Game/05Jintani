#include "CTestScene.h"
#include "CCharacter3.h"
#include "CTaskManager.h"
#include "CCube.h"
#include "CXPlayer.h"
#include "CCamera.h"
#include "CStage.h"


CTestScene::CTestScene() : CSceneBase(EScene::eTest)
{

}

void CTestScene::Load()
{

	//床
	//CCharacter3* floor = new CCube();
	//floor->Position(CVector(0.0f, -1.0f, 0.0f));
	//floor->Scale(CVector(40.0f, 0.5f, 50.0f));//80.0f, 0.5f, 50.0f
	
	//1階ステージ
	CCharacter3* stage1 = new CStage();
	stage1->Position(CVector(0.0f, 0.0f, 0.0f));
	stage1->Scale(CVector(1.0f, 1.0f, 1.0f));
	

	mPlayer.Load(MODEL_FILE);
	CXCharacter* xchar = new CXPlayer();
	xchar->Init(&mPlayer);
	
	//カメラ位置の設定
	CCamera::Instance()->Scale(CVector(0.0f, 1.0f, -7.0f));
}

void CTestScene::Update()
{
	//カメラの設定
	/*gluLookAt(1.0f, 25.0f, 80.0f,
		0.0f, 2.0f, 0.0f,
		0.0f, 1.0f, 0.0f);*/

	//全キャラクタの更新
	CTaskManager::Instance()->Update();
	//カメラの更新
	CCamera::Instance()->Update();
	//衝突処理の呼び出し
	CTaskManager::Instance()->Collision();
	//全キャラクタの描画
	CTaskManager::Instance()->Render();

}
