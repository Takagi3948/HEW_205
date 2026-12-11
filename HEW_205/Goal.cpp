#include "Goal.h"
#include "Fruit.h"
#include "Geometory.h"
#include <DirectXMath.h>
#include"Defines.h"

#include "Input.h"

Goal::Goal()
	:m_pos{ 0.0f,0.0f,0.0f }
	, m_time(0)	
	, TexOffset{3.0f,0.0f,0.0f}
	, m_pModel(nullptr)
	, m_pCamera(nullptr)
	, m_pSE(nullptr)
	, m_pSEVoice(nullptr)
{
	m_box.center = DirectX::XMFLOAT3(m_pos[0], m_pos[1], m_pos[2]);
	m_box.size = DirectX::XMFLOAT3(0.5f, 8.0f, 0.5f);

	m_pModel = new Model();

	if (!m_pModel->Load("Assets/Model/BackGround/ohana 1.fbx", 0.5f))
	{
		MessageBox(NULL, "モデル読み込み失敗", "Load Error", MB_OK);
	}

	m_pSE = LoadSound("Sound/SE/goal.mp3", false);

}

Goal::~Goal()
{
	m_pCamera = nullptr;
	if (m_pModel)
	{
		delete m_pModel;
		m_pModel = nullptr;
	}
}
	if (m_pSEVoice != nullptr)
	{
		m_pSEVoice->Stop();
		m_pSEVoice->DestroyVoice();
		m_pSEVoice = nullptr;
	}
}

void Goal::Update(CFruit* fruit)
{
	

	m_time += 1.0f / FPS;

	// ゴールの当たり判定情報
	m_box.center = DirectX::XMFLOAT3(m_pos[0], m_pos[1] +2.0f, m_pos[2]);

	// フルーツの当たり判定情報
	Collision::Sphere sphere;

	sphere.center = fruit->GetPos();
	sphere.radius = fruit->GetRadius();

	// 球と四角の当たり判定
	Collision::Result result = Collision::Hit(sphere, m_box);

	if (result.isHit)
	{
		m_pSEVoice = PlaySound(m_pSE);
		m_pSEVoice->SetVolume(1.0f);

		m_pos[1] = 100.0f;
		MessageBox(NULL, "ゴール！！！", "ゴール！！！", MB_OK);
	}
}

void Goal::Draw()
{
	//変換行列の計算
	DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(
		m_pos[0] + TexOffset.x,
		m_pos[1] + TexOffset.y,
		m_pos[2] + TexOffset.z);

	DirectX::XMMATRIX Rx = DirectX::XMMatrixRotationX(0);
	DirectX::XMMATRIX Ry = DirectX::XMMatrixRotationY(0);
	DirectX::XMMATRIX Rz = DirectX::XMMatrixRotationZ(0);
	DirectX::XMMATRIX R = Rx * Ry * Rz;
	DirectX::XMMATRIX S = DirectX::XMMatrixScaling(1.0f,1.0f,1.0f);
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

		material.ambient.x = 1.0f;//-0.5f; // xは赤(r)を示す
		material.ambient.y = 1.0f;//-0.5f; // yは緑(g)を示す
		material.ambient.z = 1.0f;//-0.5f; // zは青(b)を示す

		// シェーダーへマテリアルを設定
		ShaderList::SetMaterial(material);

		// モデルの描画(内部的に一括で行っていた描画処理を、メッシュごとの描画処理に変更)
		m_pModel->Draw(i);
	}

	//デバッグ用四角の描画処理
	//Geometory::SetWorld(fMat);
	//Geometory::DrawBox();

	//デバッグ用当たり判定の表示
	//Collision::Draw(m_box);

}

void Goal::SetPos(float x, float y, float z)
{
	m_pos[0] = x;
	m_pos[1] = y;
	m_pos[2] = z;

	m_box.center = DirectX::XMFLOAT3(x, y, z);
}
float* Goal::GetPos()
{
	return m_pos;
}
