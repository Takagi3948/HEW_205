#include "SceneTitle.h"
#include "Input.h"


SceneTitle::SceneTitle()
	:m_pCamera(nullptr)
	,m_pModel(nullptr)
{
}

SceneTitle::~SceneTitle()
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

void SceneTitle::Update()
{

}

void SceneTitle::Draw()
{

}
