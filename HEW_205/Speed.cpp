#include "Speed.h"

const int HITSTOP_TIME (20); //ヒットストップの時間

Speed::Speed()
	:m_Speed(1.0f)
	,m_IsHitStop(false)
	,m_StopTime(0)
{

}

Speed::~Speed()
{

}

void Speed::Update()
{
	//ヒットストップを開始したなら数秒間全ての動きを止める
	if (m_IsHitStop)
	{
		m_StopTime++;
		if (m_StopTime >= HITSTOP_TIME)
		{
			m_IsHitStop = false; //ヒットストップの解除
			m_StopTime = 0; //時間のリセット
			m_Speed = 1.0f; //速度のリセット
		}
			
	}
}

void Speed::SetSpeed(float speed)
{
	m_Speed = speed;
}

float Speed::GetSpeed()
{
	return m_Speed;
}

void Speed::StartHitStop(float speed)
{
	m_IsHitStop = true;

	//スピードを変更
	m_Speed = speed;
}

bool Speed::IsHitStop()
{
	return m_IsHitStop;
}
