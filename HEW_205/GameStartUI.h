#pragma once

#include <DirectXMath.h>
#include "Texture.h"
#include "Fruit.h"
#include "PlayerManager.h"
#include "Camera.h"

class GameStartUI
{
private:
    enum State
    {
        WAIT,       // Enter待ち
        FALL,       // フルーツと一緒に落下
        FLY,        // 反射方向へ直進
        FINISH      // 演出終了
    };
    
    State m_state;

    Texture* m_pStartTex;
    Texture* m_pPressTex;

    CFruit* m_pFruit;
    CPlayerManager* m_pPlayerManager;
    Camera* m_pCamera;

    DirectX::XMFLOAT2 m_pos;
    DirectX::XMFLOAT2 m_velocity;
    float m_flyDistance; // STARTが飛んだ距離
public:
    GameStartUI(CFruit* fruit,CPlayerManager* playerManager,Camera* camera);

    ~GameStartUI();

    void Update();
    void Draw();

    bool IsWaiting();
};


