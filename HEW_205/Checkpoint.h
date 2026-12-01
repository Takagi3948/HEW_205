#pragma once

class Checkpoint
{
public:
	float m_pos[3];		//座標
	float m_time;//中間地点のアニメーション

	Checkpoint();
	~Checkpoint();



public:


	//更新処理
	void Update();

	//描画処理
	void Draw();


	//座標の設定
	void SetPos(float x, float y, float z);
	float GetCheckpoint();
};


