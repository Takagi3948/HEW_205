#pragma once
//ーーーーーーーーーー
// 　セレクト画面
//ーーーーーーーーーー

#ifndef __SCENE_SELECT_H__
#define __SCENE_SELECT_H__

#include "Scene.h"
#include "Camera.h"
#include "Model.h"
#include "SceneManager.h"


class SceneSelect : public Scene
{
public:
	SceneSelect();
	~SceneSelect();
	void Update() final;
	void Draw() final;

private:
	Camera* m_pCamera; //継承元のカメラクラスのみ
	Model* m_pModel;
};

#endif // __SCENE_SELECT_H__
