#include"Checkpoint.h"
#include "Geometory.h"
#include <DirectXMath.h>
#include"Defines.h"
#include "PlayerManager.h"
#include "Fruit.h"

Checkpoint::Checkpoint()
	: m_pos{ 0.0f, 0.0f, 0.0f }
	, m_time(0.0f)
	, m_isActive(false)
	, m_collision{ {0.0f,0.0f,0.0f},{1.0f,1.0f,1.0f} }
	, m_pSE(nullptr)
	, m_pSEVoice(nullptr)
{
	m_pSE = LoadSound("Sound/SE/checkpoint.mp3", false);
}

Checkpoint::~Checkpoint()
{
	if (m_pSEVoice != nullptr)
	{
		m_pSEVoice->Stop();
		m_pSEVoice->DestroyVoice();
		m_pSEVoice = nullptr;
	}
}

void Checkpoint::Update()
{
	m_time += 1.0f / FPS;
	
}

void Checkpoint::Draw()
{
	//変換行列の計算
	DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(m_pos[0], m_pos[1], m_pos[2]);
	DirectX::XMMATRIX Rx = DirectX::XMMatrixRotationX(m_time);
	DirectX::XMMATRIX Ry = DirectX::XMMatrixRotationY(m_time);
	DirectX::XMMATRIX Rz = DirectX::XMMatrixRotationZ(m_time);
	DirectX::XMMATRIX R = Rx * Ry * Rz;
	DirectX::XMMATRIX S = DirectX::XMMatrixScaling(0.5f, 0.5f, 0.5f);
	DirectX::XMMATRIX mat = S * R * T;

	//変換行列をGPUに渡すための前処理
	mat = DirectX::XMMatrixTranspose(mat);
	DirectX::XMFLOAT4X4 fMat;
	//matをfMatに格納
	DirectX::XMStoreFloat4x4(&fMat, mat);


	//描画処理
	Geometory::SetWorld(fMat);
	Geometory::DrawBox();

}



void Checkpoint::SetPos(float x, float y, float z)
{
	m_pos[0] = x;
	m_pos[1] = y;
	m_pos[2] = z;
	m_collision.center.x = x;
	m_collision.center.y = y;
	m_collision.center.z = z;
}

float* Checkpoint::GetCheckpoint()
{
	return m_pos;
}

void Checkpoint::CheckPlayerCollision(DirectX::XMFLOAT4 playerPos)
{
    // すでに有効なら判定しない
    if (m_isActive)return;

    // 左プレイヤーのBox
    Collision::Box leftBox;

    leftBox.center.x = playerPos.x;
    leftBox.center.y = playerPos.y;
    leftBox.center.z = 0.0f;
    leftBox.size.x = 0.5f;
    leftBox.size.y = 1.0f;
    leftBox.size.z = 0.5f;



    // 右プレイヤーのBox
    Collision::Box rightBox;

    rightBox.center.x = playerPos.z;
    rightBox.center.y = playerPos.w;
    rightBox.center.z = 0.0f;
    rightBox.size.x = 0.5f;
    rightBox.size.y = 1.0f;
    rightBox.size.z = 0.5f;



    // 左右プレイヤーとの当たり判定
    Collision::Result leftResult = Collision::Hit(leftBox, m_collision);
    Collision::Result rightResult = Collision::Hit(rightBox, m_collision);

    // どちらかが接触したら有効にする
    if (leftResult.isHit || rightResult.isHit)
    {
        m_isActive = true;
		m_pos[1] += 0.5f;

		m_pSEVoice = PlaySound(m_pSE);
		m_pSEVoice->SetVolume(1.0f);
    }
}



bool Checkpoint::IsActive()
{
	return m_isActive;
}


