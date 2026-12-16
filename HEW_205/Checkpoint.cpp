#include"Checkpoint.h"
#include "Geometory.h"
#include <DirectXMath.h>
#include"Defines.h"
#include "PlayerManager.h"
#include "Fruit.h"

Checkpoint::Checkpoint()
	: m_pos{ 0.0f, 0.0f, 0.0f }
	, m_time(0.0f)
	, m_isActive(false)
	, m_collision{ {0.0f,0.0f,0.0f},{1.0f,1.0f,1.0f} }
	, m_pSE(nullptr)
	, m_pSEVoice(nullptr)
	, m_pModel(nullptr)
	, m_pCamera(nullptr)
	, m_pSpeed(nullptr)
{
	m_pModel = new Model();

	if (!m_pModel->Load("Assets/Model/CheckPoint/hatanobori.fbx", 1.0f))
	{
		MessageBox(NULL, "チェックポイントモデル読み込み失敗", "Load Error", MB_OK);
	}
	m_pModel->AddAnimation("Assets/Model/CheckPoint/hatanobori.fbx"); // モーションのデータだけ追加
	
	// アニメーションを一度初期化
	m_pModel->PlayAnime(0, false);

	// 再生時間を0秒に戻す
	m_pModel->SetAnimeTime(0, 0.0f);

	// 0秒地点のボーン行列を計算
	m_pModel->Step(0.0f);

	m_pSE = LoadSound("Sound/SE/checkpoint.mp3", false);
}

Checkpoint::~Checkpoint()
{
	if (m_pSEVoice != nullptr)
	{
		m_pSEVoice->Stop();
		m_pSEVoice->DestroyVoice();
		m_pSEVoice = nullptr;
	}
}

void Checkpoint::Update()
{
	if (m_isActive)
	{
		m_time += 1.0f / 60.0f;
		m_pModel->Step((1.0f / 60.0f) * m_pSpeed->GetSpeed());
	}

}

void Checkpoint::Draw()
{
	//変換行列の計算
	DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(m_pos[0], m_pos[1], m_pos[2]);
	DirectX::XMMATRIX Rx = DirectX::XMMatrixRotationX(0);
	DirectX::XMMATRIX Ry = DirectX::XMMatrixRotationY(90);
	DirectX::XMMATRIX Rz = DirectX::XMMatrixRotationZ(0);
	DirectX::XMMATRIX R = Rx * Ry * Rz;
	DirectX::XMMATRIX S = DirectX::XMMatrixScaling(0.1f, 0.1f, 0.1f);
	DirectX::XMMATRIX mat = S * R * T;

	//変換行列をGPUに渡すための前処理
	mat = DirectX::XMMatrixTranspose(mat);
	DirectX::XMFLOAT4X4 fMat;
	//matをfMatに格納
	DirectX::XMStoreFloat4x4(&fMat, mat);

	//シェーダーに必要なデータを設定
	ShaderList::SetWorld(fMat);

	// モデルに使用する各種シェーダーを設定 
	m_pModel->SetVertexShader(ShaderList::GetVS(ShaderList::VS_WORLD));
	m_pModel->SetPixelShader(ShaderList::GetPS(ShaderList::PS_LAMBERT));

	// メッシュ別にモデルを表示 
	for (int i = 0; i < m_pModel->GetMeshNum(); ++i) {

		// モデルのメッシュを取得 
		const Model::Mesh* mesh = m_pModel->GetMesh(i);

		// メッシュに割り当てられているマテリアルを取得 
		Model::Material material = *m_pModel->GetMaterial(mesh->materialID);

		material.ambient.x = 2.0f; // xは赤(r)を示す 
		material.ambient.y = 2.0f; // yは緑(g)を示す 
		material.ambient.z = 2.0f; // zは青(b)を示す

		// シェーダーへマテリアルを設定 
		ShaderList::SetMaterial(material);

		//アニメーション

		m_pModel->SetVertexShader(ShaderList::GetVS(ShaderList::VS_ANIME));
		DirectX::XMFLOAT4X4 bones[200];
		for (int boneIdx = 0; boneIdx < mesh->bones.size(); ++boneIdx)
		{
			const Model::Bone& bone = mesh->bones[boneIdx];
			DirectX::XMStoreFloat4x4(
				&bones[boneIdx],
				DirectX::XMMatrixTranspose(bone.invOffset * m_pModel->GetBoneMatrix(bone.nodeIndex))
			);
		}
		ShaderList::SetBones(bones);


		// モデルの描画(内部的に一括で行っていた描画処理を、メッシュごとの描画処理に変更) 
		m_pModel->Draw(i);
	}

	//描画処理
	//Geometory::SetWorld(fMat);
	//Geometory::DrawBox();

}



void Checkpoint::SetPos(DirectX::XMFLOAT3 pos)
{
	m_pos[0] = pos.x;
	m_pos[1] = pos.y;
	m_pos[2] = pos.z;
	m_collision.center.x = pos.x;
	m_collision.center.y = pos.y;
	m_collision.center.z = pos.z;
}

float* Checkpoint::GetCheckpoint()
{
	return m_pos;
}

void Checkpoint::CheckPlayerCollision(DirectX::XMFLOAT4 playerPos)
{
    // すでに有効なら判定しない
    if (m_isActive)return;

    // 左プレイヤーのBox
    Collision::Box leftBox;

    leftBox.center.x = playerPos.x;
    leftBox.center.y = playerPos.y;
    leftBox.center.z = 0.0f;
    leftBox.size.x = 0.5f;
    leftBox.size.y = 1.0f;
    leftBox.size.z = 0.5f;

    // 右プレイヤーのBox
    Collision::Box rightBox;

    rightBox.center.x = playerPos.z;
    rightBox.center.y = playerPos.w;
    rightBox.center.z = 0.0f;
    rightBox.size.x = 0.5f;
    rightBox.size.y = 1.0f;
    rightBox.size.z = 0.5f;

    // 左右プレイヤーとの当たり判定
    Collision::Result leftResult = Collision::Hit(leftBox, m_collision);
    Collision::Result rightResult = Collision::Hit(rightBox, m_collision);

    // どちらかが接触したら有効にする
    if (leftResult.isHit || rightResult.isHit)
    {
        m_isActive = true;
		m_pModel->PlayAnime(0, false);

		//m_pos[1] += 0.5f;
		m_pSEVoice = PlaySound(m_pSE);
		m_pSEVoice->SetVolume(1.0f);
    }
}



bool Checkpoint::IsActive()
{
	return m_isActive;
}


