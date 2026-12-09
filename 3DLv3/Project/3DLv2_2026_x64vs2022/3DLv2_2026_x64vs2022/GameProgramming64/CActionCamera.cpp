#include "CActionCamera.h"
#include "glut.h"

#define TURN_V 1.0f	//回転速度

CActionCamera* CActionCamera::spInstance = nullptr;

CVector CActionCamera::ScreenToWorld(const CVector& screen, CVector* world)
{
	//スクリーン→NDC
	float x = (2.0f * screen.X()) / mScreenWidth - 1.0f;
	float y = 1.0f - (2.0f * screen.Y()) / mScreenHeight;
	float z = -1.0f; // カメラから前方向のレイ

	//マウス座標をワールド座標に変換
	// NDC → 目空間 → ワールド空間
	//(x,y,-1,1)がマウス座標のWorld座標になる
	CVector4 w4 = CVector4(x, y, z, 1.0f) * ProjectionInverse;
	w4 = w4 * ModelViewInverse;
	world->X(w4.X()); world->Y(w4.Y()); world->Z(w4.Z());

	//マウス座標から画面奥へ向けての方向ベクトル
	// NDC → 目空間 → ワールド空間
	CVector4 d4 = CVector4(x, y, z, 1.0f) * ProjectionInverse;
	d4.mW = 0.0f;
	d4 = d4 * ModelViewInverse;
	CVector dir;
	dir.X(d4.X()); dir.Y(d4.Y()); dir.Z(d4.Z());

	return dir.Normalize();
}

bool CActionCamera::WorldToScreen(CVector* screen, const CVector& world)
{
	//座標変換
	CVector modelview_pos = world * mModelView;
	//画面外なのでリターン
	if (modelview_pos.Z() >= 0.0f) {
		return false;
	}

	//座標調整
	CVector screen_pos = modelview_pos * mProjection;
	screen_pos = screen_pos * (1.0f / -modelview_pos.Z());

	//スクリーン変換
	screen->X((1.0f + screen_pos.X()) * mScreenWidth * 0.5f);
	screen->Y((1.0f + screen_pos.Y()) * mScreenHeight * 0.5f);
	screen->Z(screen_pos.Z());

	return true;
}

CVector CActionCamera::VectorX()
{
	return CVector(-mModelView.M(0, 0), -mModelView.M(1, 0), -mModelView.M(2, 0));
}

CVector CActionCamera::VectorZ()
{
	return CVector(-mModelView.M(0, 2), -mModelView.M(1, 2), -mModelView.M(2, 2));
}

CActionCamera::CActionCamera()
{
	spInstance = this;
}

CActionCamera* CActionCamera::Instance()
{
	if (spInstance == nullptr)
	{
		spInstance = new CActionCamera();
	}
	return spInstance;
}

void CActionCamera::Set(float distance, float xaxis, float yaxis)
{
	Rotation(CVector(xaxis, yaxis, 0.0f)); //回転の設定
	Scale(CVector(0.0f, 0.0f, distance)); //視点-注視点距離の設定
	mUp = CVector(0.0f, 1.0f, 0.0f); //上方向の設定
	spInstance = this;
	int viewport[4];
	/* 現在のビューポートを保存しておく */
	glGetIntegerv(GL_VIEWPORT, viewport);
	mScreenWidth = viewport[2]; //幅を取得
	mScreenHeight = viewport[3]; //高さを取得
	//プロジェクション行列の取得
	glGetFloatv(GL_PROJECTION_MATRIX, mProjection.M());

	//プロジェクション行列の逆行列設定
	ProjectionInverse = mProjection.Inverse();
}

void CActionCamera::Update()
{
	if (mInput.Key('J'))
	{
		mRotation = mRotation + CVector(0.0f, TURN_V, 0.0f);
	}
	//Lキー入力の時
	if (mInput.Key('L'))
	{
		mRotation = mRotation - CVector(0.0f, TURN_V, 0.0f);
	}

	if (mInput.Key('I'))
	{
		mRotation = mRotation - CVector(TURN_V, 0.0f, 0.0f);
		if (mRotation.X() < -80.0f)
		{
			mRotation.X(-80.0f);
		}
	}
	//Kキー入力の時
	if (mInput.Key('K'))
	{
		mRotation = mRotation + CVector(TURN_V, 0.0f, 0.0f);
		if (mRotation.X() > 80.0f)
		{
			mRotation.X(80.0f);
		}
	}

	CTransform::Update();
	mCenter = mPosition;
	mEye = mPosition + mMatrixRotate.VectorZ() * mScale.Z();
}

void CActionCamera::Render()
{
	gluLookAt(mEye.X(), mEye.Y(), mEye.Z(),
		mCenter.X(), mCenter.Y(), mCenter.Z(),
		mUp.X(), mUp.Y(), mUp.Z());
	//モデルビュー行列の取得
	glGetFloatv(GL_MODELVIEW_MATRIX, mModelView.M());
	//モデルビュー行列の逆行列設定
	ModelViewInverse = mModelView.Inverse();
}
