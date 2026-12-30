#pragma once
#include <DirectXMath.h>
#include "Shader.h"
#include "MeshBuffer.h"
#include "Player.h"
#include "Sound.h"
#include "Speed.h"
#include "Effect.h"

class CPlayerManager {
private:
	CPlayer* m_pLeftPlayer;
	CPlayer* m_pRightPlayer;
	DirectX::XMFLOAT4 Position;
	DirectX::XMFLOAT3 R_Pos;
	DirectX::XMFLOAT3 L_Pos;
	float leftVelocityY;		//ジャンプ用
	float rightVelocityY;		//ジャンプ用
	bool leftJump;
	bool rightJump;
	bool L_isGround;
	bool R_isGround;
	bool L_IsSideGround;
	bool R_IsSideGround;
	PLAYER_MOVE RedType;
	PLAYER_MOVE BlueType;
	XAUDIO2_BUFFER* m_pSE[2];
	IXAudio2SourceVoice* m_pSEVoice[2];
	bool m_isMoving;

	bool LeftPlayer_AngleFlag;
	bool RightPlayer_AngleFlag;
	float Player_Angle[2];
	Speed* m_pSpeed;
	CEffect* m_pEffect;
	
public:
	CPlayerManager(Camera* camera);
	~CPlayerManager();

	//更新処理
	void Update();

	//描画処理
	void Draw();

	DirectX::XMFLOAT4 GetPos();

	Collision::Info RightGetCollision();
	Collision::Info RightGetSideCollision();
	Collision::Info LeftGetCollision();
	Collision::Info LeftGetSideCollision();

	void RightOnCollision(Collision::Result collision);
	void LeftOnCollision(Collision::Result collision);

	void RightOnSideCollision(Collision::Result collision,int side);
	void LeftOnSideCollision(Collision::Result collision, int side);

	void Reset();

	// チェックポイントへ移動
	void CheckpointRespawn(float x, float y, float z);

	//速度の設定
	void SetSpeed(Speed* pSpeed);


	// ジャンプ状態を取得
	bool GetRightJump();
	bool GetLeftJump();


	//SEのオフ
	void StopSE();
};