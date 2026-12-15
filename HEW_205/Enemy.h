#pragma once
#include <DirectXMath.h>
#include "Shader.h"
#include "MeshBuffer.h"
#include "Collision.h"
#include "ShaderList.h"
#include "Model.h"
#include "Camera.h"
#include "Speed.h"

class CEnemy {
private:
	Camera* m_pCamera;

protected:
	float m_pos[3];		//座標
	float m_scale[3];	//拡大率
	Model* m_pModel;			//モデル
	DirectX::XMFLOAT3 m_modelOffset;	// モデルの位置補正
	Collision::Info m_collision;		//当たり判定の情報
	Speed* m_pSpeed;

public:
	CEnemy(float posx, float posy, float posz, float sizex, float sizey, float sizez);
	virtual ~CEnemy();

	//更新処理 
	virtual void Update();

	//描画処理
	void Draw();


	//座標の設定
	void SetPos(float x, float y, float z);

	//拡大率の設定
	void SetScale(float x, float y, float z);

	//カメラの設定
	void SetCamera(Camera* pCamera)
	{
		m_pCamera = pCamera;
	}

	void SetSpeed(Speed* pSpeed)
	{
		m_pSpeed = pSpeed;
	}

	Collision::Info GetCollision() {
		return m_collision;
	}
};