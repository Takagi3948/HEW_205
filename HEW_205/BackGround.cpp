#include "BackGround.h"
//背景
//タイトル画面とかセレクト画面にもswitchで活用できる（ようにしたい）

BackGround::BackGround()
	:m_pBack(nullptr)
{
	m_pBack = new Texture();
	if (FAILED(m_pBack->Create("Assets/Texture/Game_Back.png")))
	{
		MessageBox(NULL, "背景画像読み込み失敗", "Load Error", MB_OK);
	}
}

BackGround::~BackGround()
{
	if (m_pBack) {
		delete m_pBack;
		m_pBack = nullptr;
	}
}

void BackGround::Update()
{

}

void BackGround::Draw()
{
	DirectX::XMMATRIX mat[3];
	mat[0] =
		DirectX::XMMatrixScaling(1.0f, -1.0f, 1.0f) *
		DirectX::XMMatrixTranslation(
			SCREEN_WIDTH * 0.5f,
			SCREEN_HEIGHT * 0.5f, 0.0f);

	mat[1] = DirectX::XMMatrixLookAtLH(
		DirectX::XMVectorSet(0.0f, 0.0f, -2.0f, 0.0f),
		DirectX::XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f),
		DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f)
	);

	mat[2] = DirectX::XMMatrixOrthographicOffCenterLH(
		0.0f,
		static_cast<float> (SCREEN_WIDTH),
		static_cast<float> (SCREEN_HEIGHT),
		0.0f, 1.0f, 10.0f
	);

	DirectX::XMFLOAT4X4 fMat[3];
	//配列にすれば楽
	for (int i = 0; i < 3; ++i)
		DirectX::XMStoreFloat4x4(&fMat[i],
			DirectX::XMMatrixTranspose(mat[i]));

	Sprite::SetWorld(fMat[0]);
	Sprite::SetView(fMat[1]);
	Sprite::SetProjection(fMat[2]);
	Sprite::SetSize(
		{ SCREEN_WIDTH,SCREEN_HEIGHT });//画面全体

	Sprite::SetTexture(m_pBack);

	Sprite::Draw();
}
