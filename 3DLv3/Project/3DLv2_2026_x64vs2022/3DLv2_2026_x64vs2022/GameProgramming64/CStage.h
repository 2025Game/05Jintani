#pragma once
#include "CCharacter3.h"
#include "CColliderTriangle.h"

class CStage : public CCharacter3 
{
public:
	CStage();
	void Update();
private:
	//モデルデータのインスタンス
	static CModel msModel;
};