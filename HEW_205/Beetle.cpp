#include "Beetle.h"

CBeetle::CBeetle(float posx, float posy, float posz, float sizex, float sizey, float sizez)
	:CEnemy(posx, posy, posz, sizex, sizey, sizez)
{
	m_pModel = new Model();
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

}

