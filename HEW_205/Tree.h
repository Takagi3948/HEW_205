#pragma once
#include <DirectXMath.h>
#include "Shader.h"
#include "MeshBuffer.h"
#include "ShaderList.h"
#include "Model.h"
#include "Camera.h"
#include "StageObject.h"

class CTree : public CStageObject
{
private:
	float m_time;

public:
	CTree(float posx, float posy, float posz, float sizex, float sizey, float sizez ,float angleY, bool IsFOG = false);
	~CTree();

	void Update() override;

};