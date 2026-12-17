#pragma once
//スピード
// ゲームの速度をいじる
// 0にすればヒットストップになれるぞ
//
#include "Defines.h"
#include <DirectXMath.h>


class Speed {

private:
	float m_Speed;		//再生速度
	float m_ChangeSpeed;  //変更する速度
	bool m_IsHitStop;	//ヒットストップ開始
	bool m_IsDeathStop;  //死亡ストップ
	float m_StopTime;		//停止時間

public:
	Speed();
	~Speed();

	void Update();
	//Drawはいらない

	void SetSpeed(float speed); //速度の変更（使うのかこれ）
	float GetSpeed(); //速度を取得
	void StartHitStop(float speed); //ヒットストップの開始
	bool IsHitStop(); //ヒットストップしてるかどうか

	//デスストップの開始
	void StartDeathStop(float speed, float time);
	bool IsDeathStop(); //デスストップしてるかどうか

	float GetStopTime();
	void AllStop(); //「世界」


};