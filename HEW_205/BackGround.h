#pragma once
#include"Scene.h"
#include "Geometory.h"
#include "CameraDebug.h"
#include "ShaderList.h"
#include "Defines.h"
#include "Sprite.h"
#include"Texture.h"

class BackGround {
private:
	Texture* m_pBack; // タイトル画面に表示する画像 

public:
	// コンストラクタ 
	BackGround();
	~BackGround();
	void Update();
	void Draw();

};