#pragma once
#include <DirectXMath.h>
#include "Shader.h"
#include "MeshBuffer.h"
#include "ShaderList.h"
#include "Model.h"
#include "Camera.h"
#include "CameraDebug.h"
#include "Ground.h"
#include "Stand.h"
#include "Collision.h"
#include "Sound.h"
#include "Speed.h"

class CFruit {
private:
	DirectX::XMFLOAT3 m_pos;		//座標
	DirectX::XMFLOAT3 m_vel;
	DirectX::XMFLOAT3 m_rot;	// 回転速度
	bool m_isRotating;			// 回転中フラグ
	float radius;	//半径
	Model* m_pModel;
	Camera* m_pCamera;
	Ground* m_pGround;
	CStand* m_pStand;
	Collision::Info m_GroundCollision;	//対地面
	Collision::Info m_EnemyCollision;	//対エネミー
	bool m_isEnemyHit;
	int m_hitCount;  // 障害物に当たった残り回数
	bool b_CheckRespown;
	XAUDIO2_BUFFER* m_pSE[3];
	IXAudio2SourceVoice* m_pSEVoice;
	Speed* m_pSpeed;		//画面の速さ
	float m_HitTime;
	DirectX::XMFLOAT3 m_HitPos;	//ヒット時の振動の処理
	bool m_isStandBounce;// 台に反射した瞬間の情報
	DirectX::XMFLOAT3 m_standBounceVelocity;
	float m_scale; // フルーツの描画倍率
	DirectX::XMFLOAT3 m_Oldpos;		//1F前の座標
	int SE_cooltime;

public:

	CFruit();
	~CFruit();

	//更新処理
	void Update();

	//描画処理
	void Draw();

	//Enemy 死んだらtrue
	bool OnEnemyCollision(Collision::Result collision, Collision::Info enemybox);

	//Ground
	void OnGroundCollision(Collision::Result collision);

	Collision::Info GetEnemyCollision() { return m_EnemyCollision; }
	Collision::Info GetGroundCollision() { return m_GroundCollision; }


	//座標の設定
	void SetPos(float x, float y, float z);

	// 座標の取得
	DirectX::XMFLOAT3 GetPos();

	// 半径の取得
	float GetRadius();

	void SetCamera(Camera* pCamera)
	{
		m_pCamera = pCamera;
	}

	void SetStand(CStand* pStand)
	{
		m_pStand = pStand;
	}

	void SetGround(Ground* pGround)
	{
		m_pGround = pGround;
	}

	void SetSpeed(Speed* pSpeed)
	{
		m_pSpeed = pSpeed;
	}

	// チェックポイントへ移動
	void CheckpointRespawn(float x, float y, float z);

	//こちらで現在リスポーン状態を送り返す。
	bool CheckRespown();
	//SceneGame.cppにb_Checkrespownをfalseにしてもらうだけの関数。
	void ResetRespown()
	{
		b_CheckRespown = false;
	}
	//上2つの関数をわざわざ作らずにOnGroundCollisionでBreezeのReset関数呼び出せばいいって？？
	//Fruit.hとBreeze.hの無限ループ呼び出しでできなかったんだよ！！ちくしょう！！

	//障害物で反射したか取得
	bool ConsumeEnemyHit()
	{
		bool hit = m_isEnemyHit;
		m_isEnemyHit = false;
		return hit;
	}

	bool IsGameOver();

	// 台への反射情報を取得
	bool ConsumeStandBounce(DirectX::XMFLOAT3& velocity);
	//フルーツの描写倍率を設定
	void SetScale(float scale);
};
