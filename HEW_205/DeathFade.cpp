#include "DeathFade.h"



void DeathFade::DrawFade(float alpha)
{
	SetDepthTest(DEPTH_DISABLE);

	DirectX::XMMATRIX T =
		DirectX::XMMatrixScaling(1.0f, -1.0f, 1.0f) *
		DirectX::XMMatrixTranslation(0.5f, 0.5f, 0.0f);

	DirectX::XMMATRIX V = DirectX::XMMatrixLookAtLH(
		DirectX::XMVectorSet(0.0f, 0.0f, -2.0f, 0.0f),
		DirectX::XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f),
		DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f)
	);

	DirectX::XMMATRIX P =
		DirectX::XMMatrixOrthographicOffCenterLH(
			0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 10.0f
		);

	DirectX::XMFLOAT4X4 world, view, proj;
	//ごり押しだけど配列にすれば楽ではある
	DirectX::XMStoreFloat4x4(&world,
		DirectX::XMMatrixTranspose(T));
	DirectX::XMStoreFloat4x4(&view,
		DirectX::XMMatrixTranspose(V));
	DirectX::XMStoreFloat4x4(&proj,
		DirectX::XMMatrixTranspose(P));

	Sprite::SetWorld(world);
	Sprite::SetView(view);
	Sprite::SetProjection(proj);
	Sprite::SetSize({ 1.0f,1.0f });//画面全体
	Sprite::SetTexture(nullptr);//黒の背景を表示したいだけなのでテクスチャは不要
	Sprite::SetColor({ 0.0f,0.0f,0.0f,alpha });

	Sprite::Draw();
	Sprite::SetColor({ 1.0f,1.0f,1.0f,1.0f });

}
