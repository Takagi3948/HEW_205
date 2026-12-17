#pragma once

#include <DirectXMath.h>
#include "Texture.h"
#include "Fruit.h"
#include "PlayerManager.h"
#include "Camera.h"
#include "Speed.h"

class ResultUI
{
private:
    Texture* m_pResultTex;
    Speed* m_pSpeed;
    CFruit* m_pFruit;
    CPlayerManager* m_pPlayerManager;
    Camera* m_pCamera;
    bool m_IsResultFade; //リザルト後のフェードの開始

public:
    ResultUI(CFruit* fruit, CPlayerManager* playerManager, Camera* camera, Speed* speed);

    ~ResultUI();

    void Update();
    void Draw();

    bool IsResultFadeStart();
};


