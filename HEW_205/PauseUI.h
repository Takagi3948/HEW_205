#pragma once
#pragma once

#include <DirectXMath.h>
#include "Texture.h"
#include "Fruit.h"
#include "PlayerManager.h"
#include "Camera.h"
#include "Speed.h"

enum PauseState {
    START,
    IDLE,
    FINISH,
};

class PauseUI
{
private:
    Texture* m_pPauseTex;
    Speed* m_pSpeed;
    Camera* m_pCamera;
    bool m_IsPause;
    float m_size;
    PauseState m_PauseState;

public:
    PauseUI(Camera* camera, Speed* speed);

    ~PauseUI();

    void Update();
    void Draw();

    bool IsPause();
    void StartPause();
};


