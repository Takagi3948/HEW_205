#pragma once
#include <DirectXMath.h>
#include "Shader.h"
#include "MeshBuffer.h"
#include "ShaderList.h"
#include "Model.h"
#include "Camera.h"
#include "StageObject.h"

class CCloud : public CStageObject
{
private:
	float m_time;

public:
	CCloud(float posx, float posy, float posz, float sizex, float sizey, float sizez, float angleY, bool IsFOG = false);
	~CCloud();

	void Update() override;

};