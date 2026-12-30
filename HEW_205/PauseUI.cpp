#include "PauseUI.h"
#include "Sprite.h"
#include "Input.h"
#include "Defines.h"
#include <DirectXMath.h>
#include <cmath>

const float MAX_SIZE(0.6f);

PauseUI::PauseUI(
	Camera* camera,
	Speed* speed)
	: m_pPauseTex(nullptr)
	, m_pSpeed(speed)
	, m_pCamera(camera)
	, m_IsPause(false)
	, m_size(0.0f)
	, m_PauseState(PauseState::START)
{
	m_pPauseTex = new Texture();

	if (FAILED(m_pPauseTex->Create("Assets/texture/pause.png")))
	{
		MessageBox(NULL, "pause画像の読み込み失敗", "Error", MB_OK);
	}


}

PauseUI::~PauseUI()
{
	m_pCamera = nullptr;
	m_pSpeed = nullptr;
	if (m_pPauseTex)
	{
		delete m_pPauseTex;
		m_pPauseTex = nullptr;
	}
}


void PauseUI::Update()
{
	//速度を0に固定
	m_pSpeed->AllStop();

	switch (m_PauseState)
	{
	case PauseState::START:
		m_size += MAX_SIZE / 10.0f;

		if (m_size >= MAX_SIZE)
		{
			m_size = MAX_SIZE;
			m_PauseState = PauseState::IDLE;
		}

		break;

	case PauseState::IDLE:
		//Enterしたらpause解除
		if (IsKeyTrigger(VK_RETURN))
		{
			m_PauseState = PauseState::FINISH;
		}
		break;

	case PauseState::FINISH:
		m_size -= MAX_SIZE / 10.0f;

		if (m_size <= 0.0f)
		{
			m_size = 0.0f;
			m_IsPause = false;
			m_PauseState = PauseState::START;
		}
		break;
	}
}

void PauseUI::Draw()
{
	// 2D描画用ビュー行列
	DirectX::XMMATRIX V =
		DirectX::XMMatrixIdentity();

	// 2D描画用投影行列
	DirectX::XMMATRIX P =
		DirectX::XMMatrixOrthographicOffCenterLH(0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, 0.0f, 0.0f, 1.0f);

	// ワールド行列
	DirectX::XMMATRIX T;
	DirectX::XMMATRIX S;

	T = DirectX::XMMatrixTranslation(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f, 0.0f);

	S = DirectX::XMMatrixScaling(m_size, -(m_size), m_size);
	DirectX::XMMATRIX world = S * T;

	DirectX::XMFLOAT4X4 fV;
	DirectX::XMFLOAT4X4 fP;
	DirectX::XMFLOAT4X4 fMat;

	DirectX::XMStoreFloat4x4(&fV, DirectX::XMMatrixTranspose(V));
	DirectX::XMStoreFloat4x4(&fP, DirectX::XMMatrixTranspose(P));
	DirectX::XMStoreFloat4x4(&fMat, DirectX::XMMatrixTranspose(world));

	// Sprite設定
	Sprite::SetView(fV);
	Sprite::SetProjection(fP);
	Sprite::SetWorld(fMat);
	Sprite::SetSize({ 1920.0f, 1068.0f });
	Sprite::SetOffset({ 0.0f, 0.0f });
	Sprite::SetUVPos({ 0.0f, 0.0f });
	Sprite::SetUVScale({ 1.0f, 1.0f });
	Sprite::SetColor({ 1.0f,1.0f,1.0f,1.0f });

	Sprite::SetTexture(m_pPauseTex);
	Sprite::Draw();


}

void PauseUI::StartPause()
{
	m_IsPause = true;
}

bool PauseUI::IsPause()
{
	return m_IsPause;
}
