#include "Breeze.h"
#include "Defines.h"

Breeze::Breeze()
	:m_pFruit(nullptr)
	,Count60(0)
	,Seconds(0)
{
	m_pFruit = new CFruit();
}

Breeze::~Breeze()
{
	m_pFruit = nullptr;
}

void Breeze::MoveBreeze(DirectX::XMFLOAT3 MovePower)
{
	DirectX::XMFLOAT3 FruitPos = m_pFruit->GetPos();
	m_pFruit->SetPos((MovePower.x + FruitPos.x), (MovePower.y + FruitPos.y), (MovePower.z + FruitPos.z));
}

void Breeze::ResetBeeze()
{
	Count60 = 0;
	Seconds = 0;
}

void Breeze::Update()
{
	Count60++;
	if (Count60 >= 60)//FPSが60なので60カウント後1秒経過として処理
	{
		Seconds++;
		Count60 = 0;
	}

	//今後ステージとして実装するならここから下をいじってください。
	//(上のは時間用です。60FPS = 1s計算用)

	if (m_pFruit->CheckRespown())//こちらで現在の値を確認する。
	{
		ResetBeeze();
	}

	if(Seconds >= 10)//30秒なら風を開始->10秒に(発生しやすく)
	{
		MoveBreeze(DirectX::XMFLOAT3(0.01f,0.0f,0.0f));//思ったより吹っ飛ぶので値は小さく！
	}
	if (Seconds >= 15)//35秒なら秒数リセット(0に)->5秒風が出るよう調整。
	{
		Seconds = 0;
	}
}
