#include "SceneTitle.h"
#include "Input.h"
#include "Defines.h"
#include "Sprite.h"
using namespace std;
using namespace DirectX;

//必要な処理は少ない気がしたので、全部ScemeTitleに書きました。大量に増える場合だったら分断する予定です。
//分断作業はSceneTitle制作者が責任をもってやらせていただきます。

SceneTitle::SceneTitle()
	:m_pCamera(nullptr)
	,m_pModel(nullptr)
	,m_TitleTexture(nullptr)
{
	//タイトルの画像の読み込み(分けるポイント1)
	m_TitleTexture = new Texture();
	if (FAILED(m_TitleTexture->Create("Assets\\Texture\\TitleSample.jpg")))//サンプル画像の読み込み(今後画像の差し替えを行う)
	{
		MessageBox(NULL,"SceneTitle.cpp/m_TitleTextureにて\n読み込みに失敗しました。", "SceneTitle.cpp/m_TitleTexture", MB_OK);
	}
}

SceneTitle::~SceneTitle()
{
	if (m_pCamera)
	{
		delete m_pCamera;
		m_pCamera = nullptr;
	}
	if (m_pModel)
	{
		delete m_pModel;
		m_pModel = nullptr;
	}
	if (m_TitleTexture)
	{
		delete m_TitleTexture;
		m_TitleTexture = nullptr;
	}
}

void SceneTitle::Update()
{
	//分けポイント2(今後ボタンとか動かす場合は下処理を別ファイルにまとめる必要あり)
	if (IsKeyPress(VK_SPACE))//SPACEを押すと、ゲーム開始
	{
		ChangeScene(SCENE_GAME);
		return;
	}

}

void SceneTitle::Draw()
{
	//分けポイント3(今後ボタンとか動かす場合は下処理を別ファイルにまとめる必要あり)

	XMFLOAT4X4 view, proj;
	XMMATRIX mView =XMMatrixLookAtLH(
		XMVectorSet(0.0f,0.0f,-2.0f,0.0f),
		XMVectorSet(0.0f,0.0f,0.0f,0.0f),
		XMVectorSet(0.0f,1.0f,0.0f,0.0f));

	XMMATRIX mProj = XMMatrixPerspectiveFovLH(XMConvertToRadians(45.0f), (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT, 0.1f, 100.0f);

	//仮画像を表示
	//座標、大きさを設定(Title用でTitle〇〇に設定)
	DirectX::XMFLOAT3 TitlePos = { 0,0,0 };//中央(0,0)
	DirectX::XMFLOAT3 TitleSize = { SCREEN_WIDTH,SCREEN_HEIGHT,0.0f };//サイズは画面MAXに

	DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(TitlePos.x, TitlePos.y, TitlePos.z);
	DirectX::XMMATRIX S = DirectX::XMMatrixScaling(TitleSize.x, TitleSize.y, TitleSize.z);
	DirectX::XMFLOAT4X4 fMat;
	XMStoreFloat4x4(&fMat, XMMatrixTranspose(S * T));

	//スプライト表示用
	Sprite::SetWorld(fMat);
	Sprite::SetSize({ TitlePos.x,TitlePos.y });
	Sprite::SetTexture(m_TitleTexture);
	Sprite::SetOffset({ 0.0f,0.0f });
	Sprite::Draw();

}