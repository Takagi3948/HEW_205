#include "StageObjectManager.h"
#include "Tree.h"
#include "Flower.h"

const float OBJECT_START = 3.0f; // 背景物の最初の表示ランダムで多少上下する)
const float OBJECT_INTERVAL = 9.0f; // 背景物の表示間隔(ランダムで多少上下する)
const int DISPLAY_NUM[3][3] = // オブジェクトの最大数(ランダムで数も変わる)
{ 
	{4,10,10}, //1面
	{10,10,10}, //2面
	{10,10,10}  //3面
}; 


CStageObjectManager::CStageObjectManager(int World, int Stage)
	:DisplayPos(OBJECT_START)
{
	//OBJECT_NUMの数分のオブジェクトの生成
	//木
	for (int i = 0; i < DISPLAY_NUM[World-1][Stage-1]; i++)
	{
		float PosZ = (rand() % 6 + 30) / 10.0f; //3.0~3.5f
		float Size = (rand() % 6 + 10) / 10.0f;//1.0~2.0f
		float AngleY = 90.0f + (rand() % 801 - 400) / 10.0f; //-40度～40度

		v_Tree.emplace_back(new CTree(
			DisplayPos,0.0f,PosZ,
			Size,Size,Size,AngleY
		));
		//次に表示する場所を変更(多少ランダム(-2.5～2.5ずれる))
		DisplayPos += OBJECT_INTERVAL + (rand() % 51 - 25) / 10.0f;
	}

	//花
	DisplayPos = OBJECT_START + rand() % 3;
	for (int i = 0; i < DISPLAY_NUM[World - 1][Stage - 1] + 1; i++)
	{
		float PosZ = (rand() % 6 + 10) / 10.0f; //1.0~1.5f
		float Size = (rand() % 4 + 5) / 10.0f;//0.5~0.8f
		float AngleY = 180.0f + (rand() % 401 - 200) / 10.0f; //-20度～20度

		v_Flower.emplace_back(new CFlower(
			DisplayPos, 0.0f, PosZ,
			Size, Size, Size, AngleY
		));
		//次に表示する場所を変更(多少ランダム(-1.0～1.0ずれる))
		DisplayPos += OBJECT_INTERVAL + (rand() % 21 - 10) / 10.0f;
	}

}

CStageObjectManager::~CStageObjectManager()
{
	for (CStageObject*& tree : v_Tree)
	{
		delete tree;
		tree = nullptr;
	}
	for (CStageObject*& flower : v_Flower)
	{
		delete flower;
		flower = nullptr;
	}
	/*
	for (CStageObject*& ground : v_Grass)
	{
		delete ground;
		ground = nullptr;
	}
	for (CStageObject*& ground : v_Clouds)
	{
		delete ground;
		ground = nullptr;
	}
	*/
}

void CStageObjectManager::Update()
{
	for (CStageObject*& tree : v_Tree)
	{
		tree->Update();
	}
	for (CStageObject*& flower : v_Flower)
	{
		flower->Update();
	}
}

void CStageObjectManager::Draw()
{
	for (CStageObject*& tree : v_Tree)
	{
		tree->Draw();
	}
	for (CStageObject*& flower : v_Flower)
	{
		flower->Draw();
	}
}

void CStageObjectManager::SetCamera(Camera* camera)
{
	for (CStageObject*& tree : v_Tree)
	{
		tree->SetCamera(camera);
	}
	for (CStageObject*& flower : v_Flower)
	{
		flower->SetCamera(camera);
	}
}
