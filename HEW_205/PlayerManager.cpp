
#include "PlayerManager.h"
#include "Geometory.h"
#include <DirectXMath.h>
#include "Defines.h"
#include "Input.h"

CPlayerManager::CPlayerManager(Camera* camera)
    :m_pLeftPlayer(new CPlayer())
    , m_pRightPlayer(new CPlayer())
    , Position{ 0.0f,0.0f,0.0f,0.0f }
    , R_Pos{ 1.0f,0.6f,0.0f }
    , L_Pos{ -1.0f,0.6f,0.0f }
    , rightVelocityY(0.0f)
    , leftVelocityY(0.0f)
    , rightJump(false)
    , leftJump(false)
    , L_isGround(false)
    , R_isGround(false)
    , R_IsSideGround(false)
    , L_IsSideGround(false)
    , RedType(PLAYER_IDLE)
    , BlueType(PLAYER_IDLE)
    , LeftPlayer_AngleFlag(false)       //AngleFlag…false 右向き　true 左向き
    , RightPlayer_AngleFlag(false)       //AngleFlag…false 右向き　true 左向き
    , Player_Angle{ 145.0f,-145.0f }//           0 = 145.0f    1 = -145.0f 
    , m_pSE{ nullptr, nullptr }
    , m_pSEVoice{ nullptr, nullptr }
    , m_isMoving(false)
    , m_pSpeed(nullptr)
    , m_pEffect(nullptr)
{
    m_pEffect = new CEffect();
    m_pEffect->SetCamera(camera);
    m_pEffect->LoadEffect(u"Assets/Effect/Laser01.efkefc");

    m_pLeftPlayer->SetPos(L_Pos.x, L_Pos.y, L_Pos.z);
    m_pRightPlayer->SetPos(R_Pos.x, R_Pos.y, R_Pos.z);

    m_pSE[0] = LoadSound("Sound/SE/run.mp3", true);
    m_pSE[1] = LoadSound("Sound/SE/jump.mp3", false);
}

CPlayerManager::~CPlayerManager()
{
    for (int i = 0; i < 2; i++)
    {
        if (m_pSEVoice[i] != nullptr)
        {
            m_pSEVoice[i]->Stop();
            m_pSEVoice[i]->DestroyVoice();
            m_pSEVoice[i] = nullptr;
        }
    }


    if (m_pLeftPlayer)
    {
        delete m_pLeftPlayer;
        m_pLeftPlayer = nullptr;
    }

	if (m_pRightPlayer)
	{
		delete m_pRightPlayer;
		m_pRightPlayer = nullptr;
	}

    m_pSpeed = nullptr;
}

void CPlayerManager::Update()
{
    m_isMoving = false;

    // 移動速度
    const float MOVE_SPEED = 0.03f;
    const float JUMP_MOVE_SPEED = MOVE_SPEED * 0.7f;

    // 重力
    const float PLAYERGRAVITY = 0.012f;
    const float JUMPGRAVITY = 0.015f;

    // ジャンプ力
    const float JUMP_POWER = 0.15f;

    // 左右それぞれの移動速度
    float leftMoveSpeed = MOVE_SPEED;
    float rightMoveSpeed = MOVE_SPEED;

    // どっちかのプレイヤーがジャンプ中なら速度を半分にする
    if (leftJump || rightJump)
    {
        rightMoveSpeed = JUMP_MOVE_SPEED;
        leftMoveSpeed = JUMP_MOVE_SPEED;
    }


    // 左移動
    if (IsKeyPress('A') && !L_IsSideGround)
    {
        L_Pos.x -= leftMoveSpeed * m_pSpeed->GetSpeed();
        R_Pos.x -= rightMoveSpeed * m_pSpeed->GetSpeed();

        m_isMoving = true;
        LeftPlayer_AngleFlag = true;//プレイヤーを左向きに
    }

    if (IsKeyPress(VK_LEFT) && !L_IsSideGround)
    {
        L_Pos.x -= leftMoveSpeed * m_pSpeed->GetSpeed();
        R_Pos.x -= rightMoveSpeed * m_pSpeed->GetSpeed();
        RightPlayer_AngleFlag = true;//プレイヤーを左向きに

        m_isMoving = true;
    }

    // 右移動
    if (IsKeyPress('D') && !R_IsSideGround)
    {
        L_Pos.x += leftMoveSpeed * m_pSpeed->GetSpeed();
        R_Pos.x += rightMoveSpeed * m_pSpeed->GetSpeed();

        m_isMoving = true;
        LeftPlayer_AngleFlag = false; //プレイヤーを右向きに
    }

    if (IsKeyPress(VK_RIGHT) && !R_IsSideGround)
    {
        L_Pos.x += leftMoveSpeed * m_pSpeed->GetSpeed();
        R_Pos.x += rightMoveSpeed * m_pSpeed->GetSpeed();
        RightPlayer_AngleFlag = false; //プレイヤーを右向きに

        m_isMoving = true;
    }

    if (m_isMoving)
    {
        if (m_pSEVoice[0] == nullptr)
        {
            m_pSEVoice[0] = PlaySound(m_pSE[0]);

            if (m_pSEVoice[0] != nullptr)
            {
                m_pSEVoice[0]->SetVolume(0.125f);
            }
        }
    }
    else
    {
        if (m_pSEVoice[0] != nullptr)
        {
            m_pSEVoice[0]->Stop();
            m_pSEVoice[0]->DestroyVoice();
            m_pSEVoice[0] = nullptr;
        }
    }

    // 地面にいるときだけジャンプ
    // 左プレイヤージャンプ
    if (IsKeyTrigger('W') && !leftJump && L_isGround)
    {
        leftVelocityY = JUMP_POWER;
        leftJump = true;
        L_isGround = false;

        m_pSEVoice[1] = PlaySound(m_pSE[1]);
        m_pSEVoice[1]->SetVolume(0.5f);
    }

    // 右プレイヤージャンプ
    if (IsKeyTrigger(VK_UP) && !rightJump && R_isGround)
    {
        rightVelocityY = JUMP_POWER;
        rightJump = true;
        R_isGround = false;

        m_pSEVoice[1] = PlaySound(m_pSE[1]);
        m_pSEVoice[1]->SetVolume(0.5f);
    }

    // 地面にいないかつジャンプしていなければ重力処理
    if (!L_isGround && !leftJump)
    {
        L_Pos.y -= leftVelocityY * m_pSpeed->GetSpeed();
        leftVelocityY += PLAYERGRAVITY * m_pSpeed->GetSpeed();
    }

    if (!R_isGround && !rightJump)
    {
        R_Pos.y -= rightVelocityY * m_pSpeed->GetSpeed();
        rightVelocityY += PLAYERGRAVITY * m_pSpeed->GetSpeed();
    }

    // 左ジャンプ更新
    if (leftJump)
    {
        L_Pos.y += leftVelocityY * m_pSpeed->GetSpeed();
        leftVelocityY -= JUMPGRAVITY * m_pSpeed->GetSpeed();
    }

	// 右ジャンプ更新
	if (rightJump)
	{
		R_Pos.y += rightVelocityY * m_pSpeed->GetSpeed();
		rightVelocityY -= JUMPGRAVITY * m_pSpeed->GetSpeed();
	}
	
	//仮置きのタイプ変更
	RedType = PLAYER_RUN;
	BlueType = PLAYER_RUN;

	// 座標を反映
	m_pLeftPlayer->SetPos(L_Pos.x, L_Pos.y, 0.0f);
	m_pRightPlayer->SetPos(R_Pos.x, R_Pos.y, 0.0f);

	m_pLeftPlayer->Update(0, RedType);
	m_pRightPlayer->Update(1, BlueType);

    //エンターキーでエフェクト発動
    if (IsKeyTrigger(VK_RETURN)) {
        m_pEffect->PlayEffect(0.0f,0.0f,0.0f);
    }

}

void CPlayerManager::Draw()
{
	m_pLeftPlayer->Draw(0 , RedType,Player_Angle[LeftPlayer_AngleFlag]);
	m_pRightPlayer->Draw(1 ,BlueType,Player_Angle[RightPlayer_AngleFlag]);
    m_pEffect->Draw();
}

DirectX::XMFLOAT4 CPlayerManager::GetPos()
{
    DirectX::XMFLOAT2 Left = m_pLeftPlayer->GetPos();
    DirectX::XMFLOAT2 Right = m_pRightPlayer->GetPos();

    Position = { Left.x,Left.y,Right.x,Right.y };

    return Position;
}

// 右当たり判定
Collision::Info CPlayerManager::RightGetCollision()
{
    return m_pRightPlayer->GetCollision();
}

// 右当たり判定（横）
Collision::Info CPlayerManager::RightGetSideCollision()
{
    return m_pRightPlayer->GetSideCollision();
}

// 左当たり判定
Collision::Info CPlayerManager::LeftGetCollision()
{
    return m_pLeftPlayer->GetCollision();
}

// 左当たり判定（横）
Collision::Info CPlayerManager::LeftGetSideCollision()
{
    return m_pLeftPlayer->GetSideCollision();
}

void CPlayerManager::RightOnCollision(Collision::Result collision)
{
    rightJump = false;
    rightVelocityY = 0.0f;

    R_Pos.y = collision.point.y + 0.5f;
    m_pRightPlayer->SetPos(R_Pos.x, R_Pos.y, 0.0f);

    R_isGround = true;
}

void CPlayerManager::LeftOnCollision(Collision::Result collision)
{
    leftJump = false;
    leftVelocityY = 0.0f;

    L_Pos.y = collision.point.y + 0.5f;
    m_pLeftPlayer->SetPos(L_Pos.x, L_Pos.y, 0.0f);

    L_isGround = true;
}

void CPlayerManager::RightOnSideCollision(Collision::Result collision, int side)
{
    R_IsSideGround = true;

    const float PLAYER_DISTANCE = 2.0f;

    switch (side)
    {
    case 0:
        R_Pos.x = collision.point.x - 0.25f;
        break;

    case 1:
        R_Pos.x = collision.point.x + 0.25f;
        break;
    }

    // 二人の距離を一定にする
    L_Pos.x = R_Pos.x - PLAYER_DISTANCE;

    m_pLeftPlayer->SetPos(L_Pos.x, L_Pos.y, 0.0f);
    m_pRightPlayer->SetPos(R_Pos.x, R_Pos.y, 0.0f);
}

void CPlayerManager::LeftOnSideCollision(Collision::Result collision, int side)
{
    L_IsSideGround = true;

    const float PLAYER_DISTANCE = 2.0f;

    switch (side)
    {
    case 0:
        L_Pos.x = collision.point.x - 0.25f;
        break;

    case 1:
        L_Pos.x = collision.point.x + 0.25f;
        break;
    }

    // 二人の距離を一定にする
    R_Pos.x = L_Pos.x + PLAYER_DISTANCE;

    m_pLeftPlayer->SetPos(L_Pos.x, L_Pos.y, 0.0f);
    m_pRightPlayer->SetPos(R_Pos.x, R_Pos.y, 0.0f);
}

void CPlayerManager::Reset()
{
    L_isGround = false;
    R_isGround = false;
    L_IsSideGround = false;
    R_IsSideGround = false;
}

//リスポーン
void CPlayerManager::CheckpointRespawn(float x, float y, float z)
{
    const float PLAYER_DISTANCE = 2.0f;

    L_Pos = { x - PLAYER_DISTANCE * 0.5f, y, z };
    R_Pos = { x + PLAYER_DISTANCE * 0.5f, y, z };

    // 落下・ジャンプ状態をリセット
    leftVelocityY = 0.0f;
    rightVelocityY = 0.0f;
    leftJump = false;
    rightJump = false;

    m_pLeftPlayer->SetPos(L_Pos.x, L_Pos.y, 0.0f);
    m_pRightPlayer->SetPos(R_Pos.x, R_Pos.y, 0.0f);
}

void CPlayerManager::SetSpeed(Speed* pSpeed)
{
    m_pSpeed = pSpeed;
    m_pLeftPlayer->SetSpeed(pSpeed);
    m_pRightPlayer->SetSpeed(pSpeed);
}

bool CPlayerManager::GetRightJump()
{
    return rightJump;
}

bool CPlayerManager::GetLeftJump()
{
    return leftJump;
}

void CPlayerManager::StopSE()
{
    for (int i = 0; i < 2; i++)
    {
        if (m_pSEVoice[i] != nullptr)
            m_pSEVoice[i]->SetVolume(0.0f);
    }
   
}
