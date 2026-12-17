#include "ResultUI.h"
#include "Sprite.h"
#include "Input.h"
#include "Defines.h"
#include <DirectXMath.h>
#include <cmath>

ResultUI::ResultUI(
	CFruit* fruit,
	CPlayerManager* playerManager,
	Camera* camera,
	Speed* speed)
	: m_pResultTex(nullptr)
	, m_pFruit(fruit)
	, m_pSpeed(speed)
	, m_pPlayerManager(playerManager)
	, m_pCamera(camera)
	, m_IsResultFade(false)
{
	m_pResultTex = new Texture();

	if (FAILED(m_pResultTex->Create("Assets/texture/Result.png")))
	{
		MessageBox(NULL, "リザルト画像の読み込み失敗", "Error", MB_OK);
	}


}

ResultUI::~ResultUI()
{
	m_pCamera = nullptr;
	m_pFruit = nullptr;
	m_pSpeed = nullptr;
	if (m_pResultTex)
	{
		delete m_pResultTex;
		m_pResultTex = nullptr;
	}
}


void ResultUI::Update()
{
	//速度を0に固定
	m_pSpeed->SetSpeed(0.0f);

	//Enterしたらフェード＋次のシーンへ
	if (IsKeyTrigger(VK_RETURN))
	{
		m_IsResultFade = true;
	}
}

void ResultUI::Draw()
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

	S = DirectX::XMMatrixScaling(1.0f, -1.0f, 1.0f);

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
	Sprite::SetSize({ 711.0f, 483.0f });
	Sprite::SetOffset({ 0.0f, 0.0f });
	Sprite::SetUVPos({ 0.0f, 0.0f });
	Sprite::SetUVScale({ 1.0f, 1.0f });
	Sprite::SetColor({ 1.0f,1.0f,1.0f,1.0f });

	Sprite::SetTexture(m_pResultTex);
	Sprite::Draw();


}

bool ResultUI::IsResultFadeStart()
{
	return m_IsResultFade;
}
