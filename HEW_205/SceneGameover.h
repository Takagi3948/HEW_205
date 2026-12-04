#pragma once
//ーーーーーーーーーー
// ゲームオーバー画面
//ーーーーーーーーーー

#ifndef __SCENE_GAMEOVER_H__
#define __SCENE_GAMEOVER_H__

#include "Scene.h"
#include "Camera.h"
#include "Model.h"
#include "SceneManager.h"


class SceneGameover : public Scene
{
public:
	SceneGameover();
	~SceneGameover();
	void Update() final;
	void Draw() final;

private:
	Camera* m_pCamera; //継承元のカメラクラスのみ
	Model* m_pModel;
};

#endif // __SCENE_GAMEOVER_H__