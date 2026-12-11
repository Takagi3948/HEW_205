#pragma once
#include "Fruit.h"

#include <DirectXMath.h>

class Breeze
{
private:
	CFruit* m_pFruit;
	//下二つは経過時間計算用で仮で作成したもの。もっといい方法があればそちらに変更。
	int Count60;//多分つかう。秒数処理用
	int Seconds;//何秒経過したかカウント用

public:
	Breeze();
	~Breeze();

	void SetFruit(CFruit* pFruit) { m_pFruit = pFruit; };
	void MoveBreeze(DirectX::XMFLOAT3 movePower);//こちらで風の処理をする。(movePowerが強さ)
	void ResetBeeze();//リセットしたいタイミングでこちらを呼び出す。
	void Update();
};