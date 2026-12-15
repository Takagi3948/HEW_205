#include "Speed.h"

const float HITSTOP_TIME (30.0f); //ヒットストップの時間

Speed::Speed()
	:m_Speed(1.0f)
	,m_IsHitStop(false)
	,m_StopTime(0.0f)
{
	m_StopTime = HITSTOP_TIME;
}

Speed::~Speed()
{

}

void Speed::Update()
{
	//ヒットストップを開始したなら数秒間全ての動きを止める
	if (m_IsHitStop)
	{
		m_StopTime--;
		if (m_StopTime < 0)
		{
			m_IsHitStop = false; //ヒットストップの解除
			m_StopTime = HITSTOP_TIME; //時間のリセット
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
