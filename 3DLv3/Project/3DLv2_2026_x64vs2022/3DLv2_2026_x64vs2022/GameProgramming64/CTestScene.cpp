#include "CTestScene.h"
#include "CCharacter3.h"
#include "CTaskManager.h"
#include "CCube.h"
#include "CXPlayer.h"
#include "CCamera.h"


CTestScene::CTestScene() : CSceneBase(EScene::eTest)
{

}

//”wŒiƒ‚ƒfƒ‹ƒf[ƒ^‚Ìw’è
//#define MODEL_BACKGROUND  "res\\Classroom\\Classroom.obj", "res\\Classroom\\Classroom.mtl"
#define MODEL_BACKGROUND  "res\\Classroom\\model.obj", "res\\Classroom\\model.mtl"
//#define MODEL_BACKGROUND  "res\\Classroom\\Classroom.x"

//class CBackground : public CXCharacter
class CBackground : public CCharacter3
{
public:
	void Load() {
		mBackGround.Load(MODEL_BACKGROUND);
//		Init(&mBackGround);
		//mpModel = &mBackGround;
		Model(&mBackGround);
		float mult = 1.0f; //”wŒiƒ‚ƒfƒ‹‚Ì‘å‚«‚³‚ğ’²®‚·‚é”{—¦	
		Scale(CVector(3.0f, 3.0f, 3.0f));
		Position(CVector(-15.0f, -1.0f, 10.0f));
		CTransform::Update();
		mColliderMesh.Set(nullptr, &mMatrix, &mBackGround);
	}
private:
//	CModelX mBackGround;	//”wŒiƒ‚ƒfƒ‹
//	CColliderModelX mColliderMesh; //ƒƒbƒVƒ…ƒRƒ‰ƒCƒ_
	CModel mBackGround;	//”wŒiƒ‚ƒfƒ‹
	CColliderMesh mColliderMesh; //ƒƒbƒVƒ…ƒRƒ‰ƒCƒ_
};

CBackground sBackGround; //”wŒiƒ‚ƒfƒ‹‚ÌƒCƒ“ƒXƒ^ƒ“ƒX

void CTestScene::Load()
{

	/*
	//°
	CCharacter3* floor = new CCube();
	floor->Position(CVector(0.0f, -1.0f, 0.0f));
	floor->Scale(CVector(40.0f, 0.5f, 50.0f));//80.0f, 0.5f, 50.0f
	//•Ç
	CCharacter3* wall = new CCube();
	wall->Position(CVector(0.0f, 0.0f, 0.0f));
	wall->Scale(CVector(2.0f, 10.0f, 40.0f));
	//‚‘ä
	CCharacter3* box1 = new CCube();
	box1->Position(CVector(-7.0f, 0.0f, 0.0f));
	box1->Scale(CVector(5.0f, 5.0f, 5.0f));
	//áŠQ•¨‚P
	CCharacter3* box2 = new CCube();
	box2->Position(CVector(20.0f, 0.0f, 0.0f));
	box2->Scale(CVector(2.5f, 2.5f, 2.5f));
	//áŠQ•¨‚Q
	CCharacter3* box3 = new CCube();
	box3->Position(CVector(40.0f, 0.0f, 0.0f));
	box3->Scale(CVector(2.5f, 2.5f, 2.5f));
	//â“¹
	CCharacter3* slope = new CCube();
	slope->Position(CVector(15.0f, 5.0f, 30.0f));
	slope->Scale(CVector(20.0f, 2.0f, 7.0f));
	slope->Rotation(CVector(0.0f,0.0f,-36.0f));
	//ŠK’i1
	CCharacter3* stair1 = new CCube();
	stair1->Position(CVector(-15.0f, 5.0f, -30.0f));
	stair1->Scale(CVector(20.0f, 2.0f, 7.0f));
	stair1->Rotation(CVector(0.0f, 0.0f, 36.0f));
	//ŠK’i2
	CCharacter3* stair2 = new CCube();
	stair2->Position(CVector(15.0f, 5.0f, -30.0f));
	stair2->Scale(CVector(20.0f, 2.0f, 7.0f));
	stair2->Rotation(CVector(0.0f, 0.0f, -36.0f));
	*/

	sBackGround.Load();


	mPlayer.Load(MODEL_FILE);
	CXCharacter* xchar = new CXPlayer();
	xchar->Init(&mPlayer);
	
	//ƒJƒƒ‰ˆÊ’u‚Ìİ’è
	CCamera::Instance()->Scale(CVector(0.0f, 1.0f, -7.0f));
}

void CTestScene::Update()
{
	//ƒJƒƒ‰‚Ìİ’è
	/*gluLookAt(1.0f, 25.0f, 80.0f,
		0.0f, 2.0f, 0.0f,
		0.0f, 1.0f, 0.0f);*/

	//‘SƒLƒƒƒ‰ƒNƒ^‚ÌXV
	CTaskManager::Instance()->Update();
	//ƒJƒƒ‰‚ÌXV
	CCamera::Instance()->Update();
	//Õ“Ëˆ—‚ÌŒÄ‚Ño‚µ
	CTaskManager::Instance()->Collision();
	//‘SƒLƒƒƒ‰ƒNƒ^‚Ì•`‰æ
	CTaskManager::Instance()->Render();
}
