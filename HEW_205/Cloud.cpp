#include "Cloud.h"

CCloud::CCloud(float posx, float posy, float posz, float sizex, float sizey, float sizez, float angleY, bool IsFOG)
	:CStageObject(posx, posy, posz, sizex, sizey, sizez, angleY,IsFOG)
	, m_time(0)
{
	m_pModel = new Model();
	if (!m_pModel->Load("Assets/Model/BackGround/kumo.fbx", 1.0f))
	{
		MessageBox(NULL, "Ç®â‘ÉÇÉfÉãì«Ç›çûÇ›é∏îs", "Load Error", MB_OK);
	}
	m_modelOffset.y = 0.0f;
}

CCloud::~CCloud()
{
	if (m_pModel)
	{
		delete m_pModel;
		m_pModel = nullptr;
	}
}

void CCloud::Update()
{
}
