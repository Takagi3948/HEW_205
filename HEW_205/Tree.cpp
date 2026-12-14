#include "Tree.h"

CTree::CTree(float posx, float posy, float posz, float sizex, float sizey, float sizez, float angleY)
	:CStageObject(posx, posy, posz, sizex, sizey, sizez, angleY)
	,m_time(0)
{
	m_pModel = new Model();
	if (!m_pModel->Load("Assets/Model/BackGround/ki.fbx", 0.7f))
	{
		MessageBox(NULL, "木モデル読み込み失敗", "Load Error", MB_OK);
	}
	m_pModel->AddAnimation("Assets/Model/BackGround/ki.fbx"); // モーションのデータだけ追加
	m_pModel->PlayAnime(0, true);
	m_modelOffset.y = sizey * 3;
}

CTree::~CTree()
{
	if (m_pModel)
	{
		delete m_pModel;
		m_pModel = nullptr;
	}
}

void CTree::Update()
{
	//動きを付けたいなら
}
