#include "Flower.h"

CFlower::CFlower(float posx, float posy, float posz, float sizex, float sizey, float sizez, float angleY, bool IsFOG)
	:CStageObject(posx, posy, posz, sizex, sizey, sizez, angleY,IsFOG)
	, m_time(0)
{
	m_pModel = new Model();
	if (!m_pModel->Load("Assets/Model/BackGround/ohana.fbx", 0.3f))
	{
		MessageBox(NULL, "Ç®â‘ÉÇÉfÉãì«Ç›çûÇ›é∏îs", "Load Error", MB_OK);
	}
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
