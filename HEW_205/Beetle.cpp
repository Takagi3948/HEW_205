#include "Beetle.h"

CBeetle::CBeetle(float posx, float posy, float posz, float sizex, float sizey, float sizez)
	:CEnemy(posx, posy, posz, sizex, sizey, sizez)
	,m_time(0)
{
	m_pModel = new Model();
	if (!m_pModel->Load("Assets/Model/Enemy/kabutomusi.fbx", 0.6f))
	{
		MessageBox(NULL, "カブトムシモデル読み込み失敗", "Load Error", MB_OK);
	}
	m_pModel->AddAnimation("Assets/Model/Enemy/kabutomusi.fbx"); // モーションのデータだけ追加
	m_pModel->PlayAnime(0, true);

	m_modelOffset = {-0.5f,-0.5f,0.0f};
}

CBeetle::~CBeetle()
{
	if (m_pModel)
	{
		delete m_pModel;
		m_pModel = nullptr;
	}
}

void CBeetle::Update()
{
	m_pModel->Step((1.0f / 60.0f) * m_pSpeed->GetSpeed());
	m_time+=0.1f;
	if (m_time >= 60.0f)
		m_time = 0.0f;

	//sinを利用した上下に動くやつ　細かいことはDX21のpdf_09をチェック
	float offsetY = sin(m_time * 360 / 3.0f * DirectX::XM_PI / 180) * 0.01f;
	m_pos[1] += offsetY * m_pSpeed->GetSpeed();

	//座標の設定
	m_collision.box.center.x = m_pos[0];
	m_collision.box.center.y = m_pos[1];
	m_collision.box.center.z = m_pos[2];

	//サイズの設定
	m_collision.box.size.x = m_scale[0];
	m_collision.box.size.y = m_scale[1];
	m_collision.box.size.z = m_scale[2];
}

