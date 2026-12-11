#pragma once
#include <DirectXMath.h>
#include "Shader.h"
#include "MeshBuffer.h"
#include "Shader.h"
#include "MeshBuffer.h"
#include "ShaderList.h"
#include "Model.h"
#include "Collision.h"
#include "Camera.h"

#include "Sound.h"

class CFruit;

class Goal {
private:
	float m_pos[3];		//座標
	DirectX::XMFLOAT3 TexOffset; //モデル表示の位置をずらす
	float m_time;	//アニメーション経過時間
	Model* m_pModel;
	Collision::Box m_box;
	Camera* m_pCamera;

	Collision::Box m_box;

	XAUDIO2_BUFFER* m_pSE;
	IXAudio2SourceVoice* m_pSEVoice;
public:
	Goal();
	~Goal();

	//更新処理
	void Update(CFruit* fruit);

	//描画処理
	void Draw();


	//座標の設定
	void SetPos(float x, float y, float z);
	// ゴールのX座標を取得
	float* GetPos();

	//カメラのセット
	void SetCamera(Camera* pCamera)
	{
		m_pCamera = pCamera;
	}

};