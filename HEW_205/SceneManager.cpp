#include "SceneManager.h"

SCENE_LIST g_sceneState; //現在のシーン

Scene* pScene;

void InitSceneManager()
{
	g_sceneState = SCENE_NONE;
	//初めに実行されるシーン
    ChangeScene(SCENE_TITLE);
}

void UninitSceneManager()
{
	if (pScene)
	{
		delete pScene;
		pScene = nullptr;
	}
}

void UpdateSceneManager()
{
    if (pScene)
    {
        pScene->Update();
    }
}

void DrawSceneManager()
{
    if (pScene)
    {
        pScene->Draw();
    }
}

void ChangeScene(SCENE_LIST nextscene)
{
    // 現在のシーンを破棄
    if (pScene)
    {
        delete pScene;
        pScene = nullptr;
    }

    // 切り替え先のシーンを設定
    g_sceneState = nextscene;

    // 新しいシーンを生成
    switch (g_sceneState)
    {
    case SCENE_TITLE:
        pScene = new SceneTitle();
        break;

    case SCENE_SELECT:
        pScene = new SceneSelect();
        break;

    case SCENE_GAME:
        pScene = new SceneGame();
        break;

    case SCENE_RESULT:
        pScene = new SceneResult();
        break;

    case SCENE_GAMEOVER:
        pScene = new SceneGameover();
        break;

    default:
        pScene = nullptr;
        break;
    }
}