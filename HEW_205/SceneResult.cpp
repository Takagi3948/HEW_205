#include "SceneResult.h"

SceneResult::SceneResult()
	:m_pCamera(nullptr)
	,m_pModel(nullptr)
{
}

SceneResult::~SceneResult()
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

void SceneResult::Update()
{

}

void SceneResult::Draw()
{
}
