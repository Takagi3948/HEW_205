#include "SceneGameover.h"

SceneGameover::SceneGameover()
	:m_pCamera(nullptr)
	,m_pModel(nullptr)
{

}

SceneGameover::~SceneGameover()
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

void SceneGameover::Update()
{

}

void SceneGameover::Draw()
{

}
