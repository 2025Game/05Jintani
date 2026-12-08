#ifndef CCOLLISIONMANAGER_H
#define CCOLLISIONMANAGER_H

//#include "CTaskManager.h"
#include "CTreeManager.h"
#include "CCollider.h"

//衝突処理範囲より離れているコライダは衝突処理しない
#define COLLISIONRANGE 3.0f

class CCollisionManager : public CTreeManager
{
public:
	//衝突処理
	void Collision(CCollider* m, CCollider* o, int low, int high);
	void Collision(CCollider* c);
//	void Collision();

	//インスタンスの取得
	static CCollisionManager* Instance();
	void Collision(CCollider* c, int range);
	//描画
	void Render();
	void Render(CTree* task);

private:
	//マネージャのインスタンス
	static CCollisionManager* mpInstance;
};

#endif

