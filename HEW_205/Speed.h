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
	bool m_IsHitStop;	//ヒットストップ開始
	int m_StopTime;		//停止時間

public:
	void Update();
	//Drawはいらない

	float SetSpeed(); //速度の変更（使うのかこれ）
	float GetSpeed(); //速度を取得
	void StartHitStop(); //ヒットストップの開始
	bool IsHitStop(); //ヒットストップしてるかどうか

};