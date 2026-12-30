#pragma once
#include "Scene.h"
#include "Texture.h"
#include "Defines.h"

#include <chrono>
class SceneGame;
//ロード画面
class SceneLoading : public Scene
{
public:
    SceneLoading();
    ~SceneLoading() override;

    void Update() override;
    void Draw() override;
    
private:
    // ロード画面の背景
    Texture* m_pBackground;
    // LOADING文字
    Texture* m_pLoadingText;
    // ロード画面の開始時刻
    std::chrono::steady_clock::time_point m_startTime;
    // ゲームシーンの準備を開始したか
    bool m_isLoadStarted;
    // 背景画像などの読み込みに成功したか
    bool m_isReady;
    // 読み込み中のゲームシーン
    SceneGame* m_pLoadingGame;

};


