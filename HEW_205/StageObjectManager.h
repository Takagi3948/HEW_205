#pragma once
#include <vector>	// 1.準備
#include "Camera.h"
#include "StageObject.h"

using namespace std;


class CStageObjectManager {
private:
	vector<CStageObject*> v_Tree;	//ステージごとの木
	vector<CStageObject*> v_Flower;//ステージごとの花
	vector<CStageObject*> v_Grass;//ステージごとの草
	vector<CStageObject*> v_Clouds;//ステージごとの雲
	float DisplayPos; //背景オブジェクトを表示する場所決め

public:
	CStageObjectManager(int World = 1, int Stage = 1);
	~CStageObjectManager();

	void Update();

	void Draw();

	void SetCamera(Camera* camera);
};