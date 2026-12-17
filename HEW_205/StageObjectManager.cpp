#include "StageObjectManager.h"
#include "Tree.h"
#include "Flower.h"
#include "Grass.h"
#include "Cloud.h"

const float OBJECT_START = 3.0f; // 背景物の最初の表示ランダムで多少上下する)
const float OBJECT_INTERVAL = 9.0f; // 背景物の表示間隔(ランダムで多少上下する)
const int DISPLAY_NUM[3][3] = // オブジェクトの最大数(ランダムで数も変わる)
{ 
	{4,10,10}, //1面
	{15,10,10}, //2面
	{10,10,10}  //3面
}; 


CStageObjectManager::CStageObjectManager(int World, int Stage)
	:DisplayPos(OBJECT_START)
	, v_Cloud()
	, v_Grass()
	, v_Tree()
	, v_Flower()
{
	//OBJECT_NUMの数分のオブジェクトの生成
	
	//スタート用の木
	v_Tree.emplace_back(new CTree(
		-5.5f, 0.0f, 3.0f,
		3.5f, 3.5f, 3.5f,90.0f
	));

	//木
	for (int i = 0; i < DISPLAY_NUM[World-1][Stage-1]; i++)
	{
		float PosZ = (rand() % 6 + 30) / 10.0f; //3.0~3.5f
		float Size = (rand() % 6 + 10) / 10.0f;//1.0~2.0f
		float AngleY = 90.0f + (rand() % 801 - 400) / 10.0f; //-40度～40度

		v_Tree.emplace_back(new CTree(
			DisplayPos,0.0f,PosZ,
			Size,Size,Size,AngleY,true     //FOGの影響を受ける
		));
		//次に表示する場所を変更(多少ランダム(-2.5～2.5ずれる))
		DisplayPos += OBJECT_INTERVAL + (rand() % 51 - 25) / 10.0f;
	}

	//花
	DisplayPos = OBJECT_START - 3;
	for (int i = 0; i < DISPLAY_NUM[World - 1][Stage - 1] + 6; i++)
	{
		float PosZ = (rand() % 6 + 10) / 10.0f; //1.0~1.5f
		float Size = (rand() % 3 + 2) / 10.0f;//0.2~0.4f
		float AngleY = 180.0f + (rand() % 401 - 200) / 10.0f; //-20度～20度

		v_Flower.emplace_back(new CFlower(
			DisplayPos, 0.0f, PosZ,
			Size, Size, Size, AngleY
		));
		//次に表示する場所を変更(多少ランダム(0.5～1.0ずれる))
		DisplayPos += OBJECT_INTERVAL + (rand() % 6 - 5) / 10.0f;
	}

	//草
	DisplayPos = OBJECT_START - 5;
	for (int i = 0; i < DISPLAY_NUM[World - 1][Stage - 1] + 4; i++)
	{
		float PosZ = (rand() % 3 + 13) / 10.0f; //1.3~1.5f
		float Size = (rand() % 6 + 15) / 10.0f;//1.5~2.0f
		float AngleY =180.0f + (rand() % 401 - 200) / 10.0f; //-20度～20度

		v_Grass.emplace_back(new CGrass(
			DisplayPos, 0.0f, PosZ,
			Size, Size, Size, AngleY
		));
		//次に表示する場所を変更(多少ランダム(-0.5～2.0ずれる))
		DisplayPos += OBJECT_INTERVAL + (rand() % 41 - 5) / 10.0f;
	}

	//雲
	DisplayPos = OBJECT_START - 7;
	for (int i = 0; i < DISPLAY_NUM[World - 1][Stage - 1] + 10; i++)
	{
		float PosZ = (rand() % 51 + 100) / 10.0f; //10.0~15.0f
		float PosY = (rand() % 101 + 80) / 10.0f; //8.0~18.0f
		float Size = (rand() % 4 + 5) / 10.0f;//0.5~0.8f
		float AngleY = 90.0f + (rand() % 801 - 400) / 10.0f; //-40度～40度

		v_Cloud.emplace_back(new CCloud(
			DisplayPos, PosY, PosZ,
			Size, Size, Size, AngleY,true
		));
		//次に表示する場所を変更(多少ランダム(-0.5～1.0ずれる))
		DisplayPos += OBJECT_INTERVAL + (rand() % 6 - 5) / 10.0f;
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
	for (CStageObject*& grass : v_Grass)
	{
		delete grass;
		grass = nullptr;
	}
	for (CStageObject*& cloud : v_Cloud)
	{
		delete cloud;
		cloud = nullptr;
	}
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
	for (CStageObject*& grass : v_Grass)
	{
		grass->Update();
	}
	for (CStageObject*& cloud : v_Cloud)
	{
		cloud->Update();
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
	for (CStageObject*& grass : v_Grass)
	{
		grass->Draw();
	}
	for (CStageObject*& cloud : v_Cloud)
	{
		cloud->Draw();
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
	for (CStageObject*& grass : v_Grass)
	{
		grass->SetCamera(camera);
	}
	for (CStageObject*& cloud : v_Cloud)
	{
		cloud->SetCamera(camera);
	}
}
