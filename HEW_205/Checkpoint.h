#pragma once
#include"Collision.h"
#include "Sound.h"
#include "Shader.h"
#include "MeshBuffer.h"
#include "ShaderList.h"
#include "Model.h"
#include "Camera.h"
#include "Speed.h"

class Checkpoint
{
public:
private:
    float m_pos[3];   // 座標
    float m_time;     // 中間地点のアニメーション
    Model* m_pModel;
    Camera* m_pCamera;
    bool m_isActive;              // 有効になったか
    Collision::Box m_collision;   // 四角の当たり判定
    Speed* m_pSpeed;

    XAUDIO2_BUFFER* m_pSE;
    IXAudio2SourceVoice* m_pSEVoice;

public:
    Checkpoint();
    ~Checkpoint();

    // 更新処理
    void Update();
    // 描画処理
    void Draw();
    // 座標の設定
    void SetPos(float x, float y, float z);
    // 座標の取得
    float* GetCheckpoint();

    void CheckPlayerCollision(DirectX::XMFLOAT4 playerPos);
    // 有効か
    bool IsActive();

    //カメラのセット
    void SetCamera(Camera* pCamera)
    {
        m_pCamera = pCamera;
    }

    void SetSpeed(Speed* pSpeed)
    {
        m_pSpeed = pSpeed;
    }
};


