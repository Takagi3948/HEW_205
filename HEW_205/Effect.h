#pragma once
#include "Effekseer/Effekseer.h"
#include "Effekseer/Effekseer.Modules.h"
#include "Effekseer/Effekseer.SIMD.h"
#include "Effekseer/EffekseerRendererDX11.h"
#include "Camera.h"

class CEffect
{
private:
	//エフェクシア関連
	Effekseer::ManagerRef m_efkMng;
	//エフェクトレンダラー
	EffekseerRendererDX11::RendererRef m_efkRenderer;
	//読み込むEffect
	Effekseer::EffectRef m_effect;

	Camera* m_pCamera;

public:
	CEffect();
	~CEffect();

	void LoadEffect(const char16_t* LoadPath, float size = 1.0f);
	void PlayEffect(float x, float y, float z);
	void Draw();
	void SetCamera(Camera* camera);


};
