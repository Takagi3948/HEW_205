#ifndef __SCENE_GAME_H__
#define __SCENE_GAME_H__

#include "Scene.h"
#include "Camera.h"
#include "Model.h"
#include "SceneGame.h"
#include "Defines.h"

enum SCENE {
	SCENE_TITLE,
	SCENE_SELECT,
	SCENE_GAME,
	SCENE_RESULT,
};

class CSceneManager
{
public:
	CSceneManager();
	~CSceneManager();
	void Update();
	void Draw();

private:



};

#endif // __SCENE_GAME_H__