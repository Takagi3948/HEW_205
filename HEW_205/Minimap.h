#pragma once

#include<DirectXMath.h>
#include"Texture.h"
#include "PlayerManager.h"
#include"Goal.h"
class Minimap
{
private:
	Texture* m_pBarTex;//ステージみたいなバー
	Texture* m_pPlayerTex;//プレイヤー
	Texture* m_pGoalTex;//ゴール

	float m_rate; //進捗率0.0~1.0
	CPlayerManager* m_pPlayerManager;
	Goal* m_pGoal;
public:

	Minimap(CPlayerManager* playerManager, Goal* goal);
	~Minimap();

	void Update();
	void Draw();
private:

};


