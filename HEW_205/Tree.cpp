#include "Tree.h"

CTree::CTree(float posx, float posy, float posz, float sizex, float sizey, float sizez, float angleY, bool IsFOG)
	:CStageObject(posx, posy, posz, sizex, sizey, sizez, angleY,IsFOG)
	,m_time(0)
{
	m_pModel = new Model();
	if (!m_pModel->Load("Assets/Model/BackGround/ki.fbx", 0.7f))
	{
		MessageBox(NULL, "–Øƒ‚ƒfƒ‹“Ç‚İ‚İ¸”s", "Load Error", MB_OK);
	}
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
	//“®‚«‚ğ•t‚¯‚½‚¢‚È‚ç
}
