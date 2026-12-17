#include"Minimap.h"
#include "Sprite.h"
#include "DirectX.h"
#include <algorithm>
#include <DirectXMath.h>


 


Minimap::Minimap(CPlayerManager* playerManager, Goal* goal)
	: m_pBarTex(nullptr)
	, m_pPlayerTex{nullptr, nullptr}
	, m_pGoalTex(nullptr)
	, m_pPlayerManager(playerManager)
	, m_pGoal(goal)
	, m_rate(0.0f)
	, m_pRightJumpPower(0.0f)
	, m_pLeftJumpPower(0.0f)
{

	m_pBarTex = new Texture();
	m_pPlayerTex[0] = new Texture();
	m_pPlayerTex[1] = new Texture();
	m_pGoalTex = new Texture();

	//ミニマップ画像読み込み
	if (FAILED(m_pBarTex->Create("Assets/Texture/StageProgressBar.png")))
	{
		MessageBox(NULL, "ステージバーの読み込み失敗", "Error", MB_OK);
	}
	if (FAILED(m_pPlayerTex[0]->Create("Assets/Texture/RightPlayerIcon.png")))
	{
		MessageBox(NULL, "プレイヤーアイコンの読み込み失敗", "Error", MB_OK);
	}
	if (FAILED(m_pPlayerTex[1]->Create("Assets/Texture/LeftPlayerIcon.png")))
	{
		MessageBox(NULL, "プレイヤーアイコンの読み込み失敗", "Error", MB_OK);
	}
	if (FAILED(m_pGoalTex->Create("Assets/Texture/Goal.png")))
	{
		MessageBox(NULL, "ゴールアイコンの読み込み失敗", "Error", MB_OK);
	}
	
	

}

Minimap::~Minimap()
{
	if (m_pGoalTex)
	{
		delete m_pGoalTex;
		m_pGoalTex = nullptr;
	}
	for (int i = 0; i < 2; i++)
	{
		if (m_pPlayerTex[i])
		{
			delete m_pPlayerTex[i];
			m_pPlayerTex[i] = nullptr;
		}
	}
	if (m_pBarTex)
	{
		delete m_pBarTex;
		m_pBarTex = nullptr;
	}
	
}

void Minimap::Update()
{
	if (!m_pPlayerManager || !m_pGoal)return;
	
	// プレイヤーの現在位置を取得
	DirectX::XMFLOAT4 playerPos = m_pPlayerManager->GetPos();

	// 左右プレイヤーの中間X座標
	float playerX = (playerPos.x + playerPos.z) * 0.5f;

	// スタート地点
	float startX = 0.0f;

	// ゴールの座標を取得
	float* goalPos = m_pGoal->GetPos();

	// ゴールのX座標
	float goalX = goalPos[0];

	// ステージ全体の長さ
	float length = goalX - startX;

	if (length <= 0.0f)
	{
		m_rate = 0.0f;
		return;
	}

	// 進捗率を計算
	m_rate = (playerX - startX) / length;

	// 進捗率を0.0～1.0に制限
	if (m_rate < 0.0f)
	{
		m_rate = 0.0f;
	}
	else if (m_rate > 1.0f)
	{
		m_rate = 1.0f;
	}

	//ジャンプ時のプレイヤーアイコンの動き
	if (m_pPlayerManager->GetRightJump())
	{
		m_pRightJumpPower += 0.5f;
	}
	else if (m_pRightJumpPower <= 0.0f)
	{
		m_pRightJumpPower = 0.0f;
	}
	else
	{
		m_pRightJumpPower -= 3.0f;
	}
	if (m_pPlayerManager->GetLeftJump())
	{
		m_pLeftJumpPower += 0.5f;
	}
	else if (m_pLeftJumpPower <= 0.0f)
	{
		m_pLeftJumpPower = 0.0f;
	}
	else
	{
		m_pLeftJumpPower -= 3.0f;
	}
	
}
void Minimap::Draw()
{
	// ミニマップの表示位置
	DirectX::XMFLOAT2 pos[4] =
	{
	   {250.0f, 650.0f}, // 進捗バー
	   {0.0f, 620.0f},   // プレイヤー右
	   {0.0f, 620.0f},	 // プレイヤー左
	   {0.0f, 620.0f}    // ゴール
	};

	// 画像の表示サイズ
	DirectX::XMFLOAT2 size[4] =
	{
		{450.0f, 300.0f}, // 進捗バー
		{70.0f, 50.0f},  // プレイヤー右
		{70.0f, 50.0f},  // プレイヤー左
		{60.0f, 50.0f}   // ゴール
	};

	// 使用するテクスチャ
	Texture* texture[4] =
	{
		m_pBarTex,
		m_pPlayerTex[0],
		m_pPlayerTex[1],
		m_pGoalTex
	};

	// バーの左右端
	float leftX = pos[0].x - size[0].x * 0.45f;
	float rightX = pos[0].x + size[0].x * 0.45f;

	// プレイヤーアイコンの位置を進捗率から計算
	pos[1].x = leftX + (rightX - leftX) * m_rate + 25.0f;
	pos[2].x = leftX + (rightX - leftX) * m_rate;

	// ゴールの位置
	pos[3].x = rightX;

	// プレイヤーアイコンの位置を補正
	pos[1].y -= m_pRightJumpPower;
	if (pos[1].y < 610)
	{
		pos[1].y = 610;
	}
	if (pos[1].y > 620)
	{
		pos[1].y = 620;
	}
	pos[2].y -= m_pLeftJumpPower;
	if (pos[2].y < 610)
	{
		pos[2].y = 610;
	}
	if (pos[2].y > 620)
	{
		pos[2].y = 620;
	}

    // 2D描画用のビュー行列
    DirectX::XMMATRIX V =
        DirectX::XMMatrixIdentity();

    // 2D描画用の投影行列
    DirectX::XMMATRIX P =
        DirectX::XMMatrixOrthographicOffCenterLH(0.0f,1280.0f,720.0f,0.0f,0.0f,1.0f);

    DirectX::XMFLOAT4X4 fV;
    DirectX::XMFLOAT4X4 fP;

    DirectX::XMStoreFloat4x4(&fV,DirectX::XMMatrixTranspose(V));
    DirectX::XMStoreFloat4x4(&fP,DirectX::XMMatrixTranspose(P));

    Sprite::SetView(fV);
    Sprite::SetProjection(fP);

    Sprite::SetUVPos({ 0.0f, 0.0f });
    Sprite::SetUVScale({ 1.0f, 1.0f });
    Sprite::SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });

    // 画像の描画
    for (int i = 0; i < 4; i++)
    {
        // ワールド行列
        DirectX::XMMATRIX T =
            DirectX::XMMatrixTranslation(pos[i].x,pos[i].y, 0.0f);
        DirectX::XMMATRIX S =
			DirectX::XMMatrixScaling(1.0f, -1.0f,1.0f);
        DirectX::XMMATRIX W = S * T;
        DirectX::XMFLOAT4X4 fMat;
        DirectX::XMStoreFloat4x4(&fMat,DirectX::XMMatrixTranspose(W));

        // スプライトの設定
        Sprite::SetWorld(fMat);
        Sprite::SetSize(size[i]);
        Sprite::SetTexture(texture[i]);
        Sprite::SetOffset({ 0.0f, 0.0f });

        // 描画
        Sprite::Draw();
    }

}