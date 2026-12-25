#include "Effect.h"

CEffect::CEffect()
	:m_effect()
	, m_efkMng()
	, m_efkRenderer()
	, m_pCamera(nullptr)
{
	// エフェクシア関連
	m_efkMng = Effekseer::Manager::Create(8000);

	::Effekseer::Backend::GraphicsDeviceRef graphicsDevice;
	graphicsDevice = EffekseerRendererDX11::CreateGraphicsDevice(GetDevice(), GetContext());

	// Create a renderer of effects
	// エフェクトのレンダラーの作成

	m_efkRenderer = ::EffekseerRendererDX11::Renderer::Create(graphicsDevice, 8000);
	if (m_efkRenderer == nullptr)
	{
		return;
	}

	// Sprcify rendering modules
	// 描画モジュールの設定
	m_efkMng->SetSpriteRenderer(m_efkRenderer->CreateSpriteRenderer());
	m_efkMng->SetRibbonRenderer(m_efkRenderer->CreateRibbonRenderer());
	m_efkMng->SetRingRenderer(m_efkRenderer->CreateRingRenderer());
	m_efkMng->SetTrackRenderer(m_efkRenderer->CreateTrackRenderer());
	m_efkMng->SetModelRenderer(m_efkRenderer->CreateModelRenderer());

	// Specify a texture, model, curve and material loader
	// It can be extended by yourself. It is loaded from a file on now.
	// テクスチャ、モデル、カーブ、マテリアルローダーの設定する。
	// ユーザーが独自で拡張できる。現在はファイルから読み込んでいる。
	m_efkMng->SetTextureLoader(m_efkRenderer->CreateTextureLoader());
	m_efkMng->SetModelLoader(m_efkRenderer->CreateModelLoader());
	m_efkMng->SetMaterialLoader(m_efkRenderer->CreateMaterialLoader());
	m_efkMng->SetCurveLoader(Effekseer::MakeRefPtr<Effekseer::CurveLoader>());

	// Setup the coordinate system. This must be matched with your application.
	// 座標系を設定する。アプリケーションと一致させる必要がある。
	m_efkMng->SetCoordinateSystem(Effekseer::CoordinateSystem::LH);

}

CEffect::~CEffect()
{
	m_pCamera = nullptr;
}

void CEffect::LoadEffect(const char16_t* LoadPath, float size)
{
	m_effect = Effekseer::Effect::Create(m_efkMng, LoadPath, size);
	if (!m_effect)
	{
		MessageBox(NULL, "エフェクト読み込み失敗", "Load Error", MB_OK);
	}
}

void CEffect::PlayEffect(float x, float y, float z)
{
	if (!m_effect)
	{
		MessageBox(NULL, "エフェクトが読み込めていません", "Load Error", MB_OK);
		return;
	}
	// Play an effect
		// エフェクトの再生
	m_efkMng->Play(m_effect, x, y, z);
}

void CEffect::SetCamera(Camera* camera)
{
	m_pCamera = camera;
}

void CEffect::Draw()
{
	// Specify a position of view
	// 視点位置を確定
	DirectX::XMFLOAT3 camPos = m_pCamera->GetPos();
	DirectX::XMFLOAT3 camLook = m_pCamera->GetLook();
	::Effekseer::Vector3D viewerPosition =
		::Effekseer::Vector3D(camPos.x, camPos.y, camPos.z);
	::Effekseer::Vector3D lookPosition =
		::Effekseer::Vector3D(camLook.x, camLook.y, camLook.z);

	// Specify a projection matrix
	// 投影行列を設定
	::Effekseer::Matrix44 projectionMatrix;
	projectionMatrix.PerspectiveFovLH(
		m_pCamera->GetFovy(), m_pCamera->GetAspect(), m_pCamera->GetNear(), m_pCamera->GetFar());

	// Specify a m_pCamera matrix
	// カメラ行列を設定
	::Effekseer::Matrix44 m_pCameraMatrix;
	m_pCameraMatrix.LookAtLH(viewerPosition, lookPosition, ::Effekseer::Vector3D(0.0f, 1.0f, 0.0f));

	// Set layer parameters
	// レイヤーパラメータの設定
	Effekseer::Manager::LayerParameter layerParameter;
	layerParameter.ViewerPosition = viewerPosition;
	m_efkMng->SetLayerParameter(0, layerParameter);

	// Update the manager
	// マネージャーの更新
	Effekseer::Manager::UpdateParameter updateParameter;
	m_efkMng->Update(updateParameter);

	// Update a time
	// 時間を更新する
	static int time = 0;
	m_efkRenderer->SetTime(time / 60.0f);
	time++;

	// Specify a projection matrix
	// 投影行列を設定
	m_efkRenderer->SetProjectionMatrix(projectionMatrix);

	// Specify a m_pCamera matrix
	// カメラ行列を設定
	m_efkRenderer->SetCameraMatrix(m_pCameraMatrix);

	// Begin to rendering effects
	// エフェクトの描画開始処理を行う。
	m_efkRenderer->BeginRendering();

	// Render effects
	// エフェクトの描画を行う。
	Effekseer::Manager::DrawParameter drawParameter;
	drawParameter.ZNear = 0.0f;
	drawParameter.ZFar = 1.0f;
	drawParameter.ViewProjectionMatrix = m_efkRenderer->GetCameraProjectionMatrix();
	m_efkMng->Draw(drawParameter);

	// Finish to rendering effects
	// エフェクトの描画終了処理を行う。
	m_efkRenderer->EndRendering();

}
