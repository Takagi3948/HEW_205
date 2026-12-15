#pragma once
//ーーーーーーーーーー
// 　タイトル画面
//ーーーーーーーーーー

#ifndef __SCENE_TITLE_H__
#define __SCENE_TITLE_H__

#include "Scene.h"
#include "Camera.h"
#include "Model.h"
#include "SceneManager.h"
#include "Texture.h"//画像を読み込む用

class SceneTitle : public Scene
{
public:
	SceneTitle();
	~SceneTitle();
	void Update() final;
	void Draw() final;

private:
	Camera* m_pCamera; //継承元のカメラクラスのみ
	Model* m_pModel;

	Texture* m_TitleTexture;//仮画像を表示する用
};

#endif // __SCENE_TITLE_H__