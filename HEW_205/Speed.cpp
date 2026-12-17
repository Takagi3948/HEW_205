#include "Speed.h"

const float HITSTOP_TIME(30.0f); //ヒットストップの時間

Speed::Speed()
	:m_Speed(0.0f)
	, m_ChangeSpeed(1.0f)
	, m_IsHitStop(false)
	, m_StopTime(0.0f)
	, m_IsDeathStop(false)
{
	m_StopTime = HITSTOP_TIME;
}

Speed::~Speed()
{

}

void Speed::Update()
{
	//速度の更新
	m_Speed = m_ChangeSpeed;
	
	//ヒットストップかデスストップを開始したなら数秒間全ての動きを止める
	if (m_IsHitStop || m_IsDeathStop)
	{
		m_StopTime--;
		if (m_StopTime < 0)
		{
			m_IsHitStop = false; //ヒットストップの解除
			m_IsDeathStop = false; //デスストップの解除
			m_StopTime = HITSTOP_TIME; //時間のリセット
			m_ChangeSpeed = 1.0f; //速度のリセット
		}

	}
}

void Speed::SetSpeed(float speed)
{
	m_ChangeSpeed = speed;
}

float Speed::GetSpeed()
{
	return m_Speed;
}

void Speed::StartHitStop(float speed)
{
	m_IsHitStop = true;

	//スピードを変更
	m_ChangeSpeed = speed;

	//時間の変更
	m_StopTime = HITSTOP_TIME;
}

bool Speed::IsHitStop()
{
	return m_IsHitStop;
}

void Speed::StartDeathStop(float speed, float time)
{
	m_IsDeathStop = true;

	//スピードを変更
	m_ChangeSpeed = speed;

	//時間も変更
	m_StopTime = time;

}

bool Speed::IsDeathStop()
{
	return m_IsDeathStop;
}

float Speed::GetStopTime()
{
	return m_StopTime;
}

void Speed::AllStop()
{
	//速度を強制的に0に
	m_Speed = 0.0f;
}
