#pragma once
#include <DirectXMath.h>
#include "Shader.h"
#include "MeshBuffer.h"
#include "ShaderList.h"
#include "Model.h"
#include "Collision.h"
#include "Camera.h"
#include "Sound.h"
#include "Fruit.h"
#include "Speed.h"

class Goal {
private:
	float m_pos[3];		//座標
	DirectX::XMFLOAT3 TexOffset; //モデル表示の位置をずらす
	float m_time;	//アニメーション経過時間
	Model* m_pModel;
	Collision::Box m_box;
	Camera* m_pCamera;
	XAUDIO2_BUFFER* m_pSE;
	IXAudio2SourceVoice* m_pSEVoice;
	bool m_isAbsorbing;// フルーツの吸収状態
	bool m_isFinished;// 吸収が完了したか
	float m_absorbTime;// 吸収開始からの経過時間
	float m_absorbDuration;// 吸収完了までの時間
	DirectX::XMFLOAT3 m_startPos;// 吸収開始時のフルーツ座標
	DirectX::XMFLOAT3 m_targetPos;// 吸収先の座標
	bool m_IsGoal;
	Speed* m_pSpeed;

public:
	Goal();
	~Goal();

	//更新処理
	void Update(CFruit* fruit);

	//描画処理
	void Draw();


	//座標の設定
	void SetPos(DirectX::XMFLOAT3 pos);
	// ゴールのX座標を取得
	float* GetPos();

	//カメラのセット
	void SetCamera(Camera* pCamera)
	{
		m_pCamera = pCamera;
	}
	void SetSpeed(Speed* pSpeed)
	{
		m_pSpeed = pSpeed;
	}
	//吸収中か
	bool IsAbsorbing()
	{
		return m_isAbsorbing;
	}
	//吸収完了したか
	bool IsFinished()
	{
		return m_isFinished;
	}
	//ゴールに触れたか
	bool IsGoal() {
		return m_IsGoal;
	}

};