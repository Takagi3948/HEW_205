#pragma once
#include <DirectXMath.h>
#include "Sprite.h"

class Fade {
private:
	bool m_isFadeIn;
	float m_time;
	float m_maxTime;

public:
	Fade();
	virtual ~Fade();

	void Update();
	void Draw();
	void SetFade(float time, bool isIn);
	void Start(bool isIn);
	bool IsFinish();
	bool IsFadeIn();
	bool IsFadeOut();
	float GetRate();
	float GetAlpha();

protected:
	virtual void DrawFadeIn(float alpha) {}
	virtual void DrawFadeOut(float alpha) {}


};
