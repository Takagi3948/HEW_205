#include "SceneManager.h"

SCENE_LIST g_sceneState; //現在のシーン

Scene* pScene;
// 次に切り替えるシーン
static SCENE_LIST g_nextScene = SCENE_NONE;
// 初期化済みの次シーン
static Scene* g_pPreparedScene = nullptr;
// シーン切り替えを予約
void RequestSceneChange(SCENE_LIST nextScene)
{
    g_nextScene = nextScene;
}



void InitSceneManager()
{
	g_sceneState = SCENE_NONE;
	//初めに実行されるシーン
    //※タイトル出来たら↓をタイトルに変える
    ChangeScene(SCENE_LOADING);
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
    // 現在のシーンを更新
    if (pScene)
        pScene->Update();
    // 初期化済みシーンへの切り替え
    if (g_pPreparedScene != nullptr)
    {
        Scene* nextScene = g_pPreparedScene;

        // 予約を解除
        g_pPreparedScene = nullptr;
        g_nextScene = SCENE_NONE;

        // 現在のロード画面を破棄
        delete pScene;

        // 準備済みのゲームシーンを使用
        pScene = nextScene;

        // 現在のシーン番号
        g_sceneState = SCENE_GAME;

        return;
    }
    // 通常のシーン切り替え
    if (g_nextScene != SCENE_NONE)
    {
        SCENE_LIST nextScene = g_nextScene;
        g_nextScene = SCENE_NONE;
        ChangeScene(nextScene);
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

    case SCENE_LOADING:
        pScene = new SceneLoading();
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
void RequestPreparedSceneChange(Scene* nextScene)
{
    // 既に予約がある場合は何もしない
    if (g_pPreparedScene != nullptr || nextScene == nullptr)return;

    g_pPreparedScene = nextScene;
}