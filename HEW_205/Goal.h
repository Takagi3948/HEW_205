#pragma once
#include <DirectXMath.h>
#include "Shader.h"
#include "MeshBuffer.h"

#include "Collision.h"
#include "Sound.h"

class CFruit;

class Goal {
private:
	float m_pos[3];		//座標
	float m_time;	//アニメーション経過時間

	Collision::Box m_box;

	XAUDIO2_BUFFER* m_pSE;				// SEデータ
	IXAudio2SourceVoice* m_pSEVoice;	// SE再生用ボイス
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

};