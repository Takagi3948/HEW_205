#pragma once
#include "Fade.h"
#include "Defines.h"

//死んだときに入る短いフェード

class DeathFade : public Fade {
public:
    // 基本処理 
    DeathFade() {}
    ~DeathFade() final {}

protected:
    // 今回はフェードイン・フェードアウト共に同じ処理で実装 
    void DrawFadeIn(float alpha) final { DrawFade(alpha); }
    void DrawFadeOut(float alpha) final { DrawFade(alpha); }

    // 共通フェード処理 
    void DrawFade(float alpha);
};