#pragma once
//ーーーーーーーーーー
// 　　リザルト
//ーーーーーーーーーー

#ifndef __SCENE_RESULT_H__
#define __SCENE_RESULT_H__

#include "Scene.h"
#include "Camera.h"
#include "Model.h"
#include "SceneManager.h"


class SceneResult : public Scene
{
public:
	SceneResult();
	~SceneResult();
	void Update() final;
	void Draw() final;

private:
	Camera* m_pCamera; //継承元のカメラクラスのみ
	Model* m_pModel;
};

#endif // __SCENE_RESULT_H__