#include "Goal.h"
#include "Fruit.h"
#include "Geometory.h"
#include <DirectXMath.h>
#include"Defines.h"

#include "Input.h"

Goal::Goal()
	:m_pos{ 0.0f,0.0f,0.0f }
	, m_time(0)	
	, TexOffset{3.0f,-0.5f,0.0f}
	, m_pModel(nullptr)
	, m_pCamera(nullptr)
	, m_pSE(nullptr)
	, m_pSEVoice(nullptr)
	, m_isAbsorbing(false)
	, m_isFinished(false)
	, m_absorbTime(0.0f)
	, m_absorbDuration(3.0f)
	, m_startPos(0.0f, 0.0f, 0.0f)
	, m_targetPos(0.0f, 0.0f, 0.0f)
	, m_pSpeed(nullptr)
	, m_IsGoal(false)
{
	m_box.center = DirectX::XMFLOAT3(m_pos[0], m_pos[1], m_pos[2]);
	m_box.size = DirectX::XMFLOAT3(0.5f, 8.0f, 0.5f);

	m_pModel = new Model();

	if (!m_pModel->Load("Assets/Model/Rocket.fbx", 0.4f))
	{
		MessageBox(NULL, "ゴールモデル読み込み失敗", "Load Error", MB_OK);
	}

	m_pSE = LoadSound("Sound/SE/goal.mp3", false);

}

Goal::~Goal()
{
	m_pCamera = nullptr;
	m_pSpeed = nullptr;
	if (m_pModel)
	{
		delete m_pModel;
		m_pModel = nullptr;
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
	if (!fruit)return;//フルーツが存在しない場合
	if (m_isFinished)return;//吸収完了後はフルーツ処理を行わない

	// フルーツ吸収中
	if (m_isAbsorbing)
	{
		//zikanteisi
		m_pSpeed->SetSpeed(0.0f);

		//吸収の経過時間
		m_absorbTime += 1.0f / FPS;
		// ゴール接触後の停止時間
		const float stopTime = 0.5f;
		// 0.3秒間はフルーツを停止
		if (m_absorbTime < stopTime)return;
		// 停止時間を除いた吸収の進行割合
		float t = (m_absorbTime - stopTime) / m_absorbDuration;
		//0.0~1.0に制限
		if (t > 1.0f)t = 1.0f;
		if (t < 0.0f)t = 0.0f;
		// SmoothStep
		float smoothT = t * t * (3.0f - 2.0f * t);
		//吸収開始位置
		DirectX::XMVECTOR start = DirectX::XMLoadFloat3(&m_startPos);
		//吸収先の位置
		DirectX::XMVECTOR target = DirectX::XMLoadFloat3(&m_targetPos);
		//開始位置から吸収の先へ補間
		DirectX::XMVECTOR result = DirectX::XMVectorLerp(start,target,smoothT);
		//補間結果を保存
		DirectX::XMFLOAT3 pos;
		DirectX::XMStoreFloat3(&pos, result);
		//フルーツの座標を変更
		fruit->SetPos(pos.x,pos.y,pos.z);
		//移動しながら徐々に縮小
		float scale = 3.0f * (1.0f - smoothT);
		fruit->SetScale(scale);
		//吸収完了
		if (t >= 1.0f)
		{
			//吸収先に到達
			fruit->SetPos(m_targetPos.x,m_targetPos.y,m_targetPos.z);
			// フルーツを非表示
			fruit->SetScale(0.0f);

			m_isAbsorbing = false;
			m_isFinished = true;
		}
		return;
	}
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

		//m_pos[1] = 100.0f;
		//MessageBox(NULL, "ゴール！！！", "ゴール！！！", MB_OK);
		// ゴールフラグオン
		m_IsGoal = true;

		// 吸収開始
		m_isAbsorbing = true;

		// 経過時間をリセット
		m_absorbTime = 0.0f;

		// 接触した瞬間のフルーツ位置
		m_startPos = fruit->GetPos();

		// 青いガラス部分の相対座標（仮）
		m_targetPos = {
			m_pos[0] + TexOffset.x - 0.5f,
			m_pos[1] + TexOffset.y + 3.7f,
			m_pos[2] + TexOffset.z
		};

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
	DirectX::XMMATRIX Ry = DirectX::XMMatrixRotationY(-90);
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

		material.ambient.x = 2.0f;// xは赤(r)を示す
		material.ambient.y = 2.0f;// yは緑(g)を示す
		material.ambient.z = 2.0f;// zは青(b)を示す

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

void Goal::SetPos(DirectX::XMFLOAT3 pos)
{
	m_pos[0] = pos.x;
	m_pos[1] = pos.y;
	m_pos[2] = pos.z;

	m_box.center = DirectX::XMFLOAT3(pos.x, pos.y, pos.z);
}
float* Goal::GetPos()
{
	return m_pos;
}
