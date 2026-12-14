#include "Flower.h"

CFlower::CFlower(float posx, float posy, float posz, float sizex, float sizey, float sizez, float angleY)
	:CStageObject(posx, posy, posz, sizex, sizey, sizez, angleY)
	, m_time(0)
{
	m_pModel = new Model();
	if (!m_pModel->Load("Assets/Model/BackGround/ohana.fbx", 0.3f))
	{
		MessageBox(NULL, "お花モデル読み込み失敗", "Load Error", MB_OK);
	}
	m_pModel->AddAnimation("Assets/Model/BackGround/ohana.fbx"); // モーションのデータだけ追加
	m_pModel->PlayAnime(0, true);
	m_modelOffset.y = 0.0f;
}

CFlower::~CFlower()
{
	if (m_pModel)
	{
		delete m_pModel;
		m_pModel = nullptr;
	}
}

void CFlower::Update()
{
}
