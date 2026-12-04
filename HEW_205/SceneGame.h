�ｿ#ifndef __SCENE_GAME_H__
#define __SCENE_GAME_H__

//ーーーーーーーーーー
// 　　ゲーム画面
//ーーーーーーーーーー

#include "Goal.h"
#include "Scene.h"
#include "Camera.h"
#include "Model.h"
#include "PlayerManager.h"
#include "Stand.h"
#include "Fruit.h"
#include "StageManager.h"
#include "Breeze.h"
#include"Checkpoint.h"
#include "SceneManager.h"


class SceneGame : public Scene
{
public:
	SceneGame();
	~SceneGame();
	void Update() final;
	void Draw() final;
	void ModelDraw(Model* model,float posX, float posY, float posZ, float sizeX, float sizeY, float sizeZ);
	void R_IsHitGround();
	void L_IsHitGround();
	void R_IsHitSideGround();
	void L_IsHitSideGround();
	void FruitIsHitGround();
	void FruitIsHitEnemy();


private:
	Goal* m_pGoal; //繧ｴ繝ｼ繝ｫ繧ｪ繝悶ず繧ｧ繧ｯ繝
	Camera* m_pCamera; //邯呎価蜈��繧ｫ繝｡繝ｩ繧ｯ繝ｩ繧ｹ縺ｮ縺ｿ
	Model* m_pModel;
	CPlayerManager* m_pPlayerManager;
	CStand* m_pStand;
	CFruit* m_pFruit;
	CStageManager* m_pStageManager;
	Breeze* m_pBreeze;
	Checkpoint* m_pCheckpoint;


};

#endif // __SCENE_GAME_H__