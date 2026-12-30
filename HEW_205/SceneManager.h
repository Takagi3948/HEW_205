
#pragma once
#include "Scene.h"
#include "Camera.h"
#include "Model.h"
#include "SceneGame.h"
#include "SceneLoading.h"
#include "SceneGameover.h"
#include "SceneResult.h"
#include "SceneSelect.h"
#include "SceneTitle.h"
#include "Defines.h"

//シーンまとめ
enum SCENE_LIST {
	SCENE_NONE, //何もない
	SCENE_TITLE,
	SCENE_SELECT,
	SCENE_GAME,
	SCENE_LOADING,
	SCENE_RESULT,
	SCENE_GAMEOVER,
	SCENE_MAX
};

//プロトタイプ宣言
//プロトタイプ宣言
void InitSceneManager();
void UninitSceneManager();
void UpdateSceneManager();
void DrawSceneManager();

//シーンの変更
void ChangeScene(SCENE_LIST nextscene);
void RequestSceneChange(SCENE_LIST nextScene);
void RequestPreparedSceneChange(Scene* nextScene);


