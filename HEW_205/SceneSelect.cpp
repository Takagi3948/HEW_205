#include "SceneSelect.h"

SceneSelect::SceneSelect()
	:m_pCamera(nullptr)
	,m_pModel(nullptr)
{
}

SceneSelect::~SceneSelect()
{
	if (m_pCamera)
	{
		delete m_pCamera;
		m_pCamera = nullptr;
	}
	if (m_pModel)
	{
		delete m_pModel;
		m_pModel = nullptr;
	}
}

void SceneSelect::Update()
{

}

void SceneSelect::Draw()
{

}
