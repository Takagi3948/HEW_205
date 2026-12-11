#include "BackGround.h"

BackGround::BackGround()
	:m_pBack(nullptr)
{
	m_pBack = new Texture();
	if (FAILED(m_pBack->Create("Assets/Texture/Game_Back.png")))
	{
		MessageBox(NULL, "îwåiâÊëúì«Ç›çûÇ›é∏îs", "Load Error", MB_OK);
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
	//îzóÒÇ…Ç∑ÇÍÇŒäy
	for (int i = 0; i < 3; ++i)
		DirectX::XMStoreFloat4x4(&fMat[i],
			DirectX::XMMatrixTranspose(mat[i]));

	Sprite::SetWorld(fMat[0]);
	Sprite::SetView(fMat[1]);
	Sprite::SetProjection(fMat[2]);
	Sprite::SetSize(
		{ SCREEN_WIDTH,SCREEN_HEIGHT });//âÊñ ëSëÃ

	Sprite::SetTexture(m_pBack);

	Sprite::Draw();
}
