#include "Beetle.h"

CBeetle::CBeetle(float posx, float posy, float posz, float sizex, float sizey, float sizez)
	:CEnemy(posx, posy, posz, sizex, sizey, sizez)
{
	m_pModel = new Model();
	if (!m_pModel->Load("Assets/Model/Enemy/kabutomusi.fbx", 0.5f))
	{
		MessageBox(NULL, "カブトムシモデル読み込み失敗", "Load Error", MB_OK);
	}
	m_pModel->AddAnimation("Assets/Model/Enemy/kabutomusi.fbx"); // モーションのデータだけ追加
	m_pModel->PlayAnime(0, true);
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
	m_pModel->Step(1.0f / 60.0f);
}

