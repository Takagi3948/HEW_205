#pragma once
#include <DirectXMath.h>
#include "Shader.h"
#include "MeshBuffer.h"
#include "Collision.h"
#include "ShaderList.h"
#include "Model.h"
#include "Camera.h"
#include "Enemy.h"

class CBeetle : public CEnemy
{

private:
	CBeetle(float posx, float posy, float posz, float sizex, float sizey, float sizez);
	~CBeetle();

	void Update() override;

};