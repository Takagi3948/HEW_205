#include "SceneLoading.h"
#include "SceneManager.h"
#include "Sprite.h"
#include "DirectX.h"
#include "SceneGame.h"
#include <DirectXMath.h>
#include <chrono>

namespace
{
    // ロード画面の設定

    // 最低表示時間（秒）
    constexpr float MIN_LOADING_TIME = 1.5f;
    // LOADING文字の表示位置
    constexpr float LOADING_X = 640.0f;
    constexpr float LOADING_Y = 625.0f;
    // LOADING文字の表示サイズ
    constexpr float LOADING_WIDTH = 600.0f;
    constexpr float LOADING_HEIGHT = 250.0f;

    // 点々アニメーションの設定

    // 点が増える間隔（秒）
    constexpr float DOT_INTERVAL = 0.3f;
    // 点の大きさ
    constexpr float DOT_SIZE = 10.0f;
    // 点と点の間隔
    constexpr float DOT_SPACING = 25.0f;
    // LOADING文字の右端からの距離
    constexpr float DOT_OFFSET_X = 10.0f;
    // LOADING文字の中心からの上下位置
    constexpr float DOT_OFFSET_Y = 20.0f;
    // 最大の点の数
    constexpr int MAX_DOTS = 3;

    // 画像描画用の共通処理
    void DrawLoadingImage(Texture* texture,float x,float y,float width,float height, DirectX::XMFLOAT4 color = { 1.0f, 1.0f, 1.0f, 1.0f })
    {
        DirectX::XMMATRIX world =DirectX::XMMatrixTranslation(x,y,0.0f);
        DirectX::XMMATRIX view = DirectX::XMMatrixIdentity();
        DirectX::XMMATRIX projection = DirectX::XMMatrixOrthographicOffCenterLH(
                0.0f,
                SCREEN_WIDTH,
                SCREEN_HEIGHT,
                0.0f,
                0.0f,
                1.0f);

        DirectX::XMFLOAT4X4 fWorld;
        DirectX::XMFLOAT4X4 fView;
        DirectX::XMFLOAT4X4 fProjection;

        DirectX::XMStoreFloat4x4(&fWorld,DirectX::XMMatrixTranspose(world));
        DirectX::XMStoreFloat4x4(&fView,DirectX::XMMatrixTranspose(view));

        DirectX::XMStoreFloat4x4(&fProjection,DirectX::XMMatrixTranspose(projection));

        // Spriteの標準シェーダー
        Sprite::SetVertexShader(nullptr);
        Sprite::SetPixelShader(nullptr);

        // 描画行列
        Sprite::SetWorld(fWorld);
        Sprite::SetView(fView);
        Sprite::SetProjection(fProjection);

        // テクスチャ
        // nullptrの場合はSpriteの標準白テクスチャを使用
        Sprite::SetTexture(texture);
        // 画像の中心を基準に配置
        Sprite::SetOffset({ 0.0f, 0.0f });
        // 表示サイズ
        Sprite::SetSize({ width, height });
        // UV設定（上下反転済み）
        Sprite::SetUVPos({ 0.0f, 1.0f });
        Sprite::SetUVScale({ 1.0f, -1.0f });
        // 白色・不透明
        Sprite::SetColor(color);
        Sprite::Draw();
    }



    // 点々の描画処理
    void DrawLoadingDots(float elapsed)
    {
        // 経過時間から表示する点の数を計算
        // 0 → 1 → 2 → 3 → 0 と繰り返す
        const int dotCount = static_cast<int>(elapsed / DOT_INTERVAL)% (MAX_DOTS + 1);
        // LOADING文字の右端を基準にする
        const float startX = LOADING_X +LOADING_WIDTH * 0.5f +DOT_OFFSET_X;
        // 点の縦位置
        const float dotY = LOADING_Y + DOT_OFFSET_Y;
        // 点を順番に描画
        for (int i = 0; i < dotCount; ++i)
        {
            // 各点のX座標
            const float dotX = startX + i * DOT_SPACING;
            // 白い点を描画
            DrawLoadingImage(nullptr,dotX,dotY,DOT_SIZE,DOT_SIZE, { 1.0f, 0.91f, 0.73f, 1.0f });
        }
    }
}

// コンストラクタ

SceneLoading::SceneLoading()
    : m_pBackground(nullptr)
    , m_pLoadingText(nullptr)
    , m_startTime(std::chrono::steady_clock::now())
    , m_isLoadStarted(false)
    , m_isReady(false)
    , m_pLoadingGame(nullptr)
{
    // 背景画像
    m_pBackground = new Texture();

    HRESULT backgroundResult =m_pBackground->Create("Assets/Texture/Load.png");

    // LOADING文字
    m_pLoadingText = new Texture();

    HRESULT textResult =m_pLoadingText->Create("Assets/Texture/LoadFont.png");

    // 背景画像の読み込み確認
    if (FAILED(backgroundResult))
    {
        MessageBoxA(nullptr,"Load.png の読み込みに失敗しました","Loading Error",MB_OK);
    }

    // LOADING文字の読み込み確認
    if (FAILED(textResult))
    {
        MessageBoxA(nullptr,"LoadFont.png の読み込みに失敗しました","Loading Error",MB_OK);
    }

    // 両方の画像を読み込めたか
    m_isReady = SUCCEEDED(backgroundResult) &&SUCCEEDED(textResult);
    // ゲームシーンの準備用オブジェクトを作成
    if (m_isReady)
        m_pLoadingGame = new SceneGame();
    // ロード開始時間
    m_startTime = std::chrono::steady_clock::now();
}

// デストラクタ
SceneLoading::~SceneLoading()
{
    if (m_pBackground)
    {
        delete m_pBackground;
        m_pBackground = nullptr;
    }

    if (m_pLoadingText)
    {
        delete m_pLoadingText;
        m_pLoadingText = nullptr;
    }

    if (m_pLoadingGame)
    {
        delete m_pLoadingGame;
        m_pLoadingGame = nullptr;
    }
}



// 更新処理
void SceneLoading::Update()
{
    // ロード画面の画像が読み込めていない場合
    if (!m_isReady)return;

    // ゲームシーンが存在しない場合
    if (!m_pLoadingGame)return;

    // ゲームの初期化を1段階進める
    if (!m_pLoadingGame->IsLoadFinished())
        m_pLoadingGame->LoadStep();


    // 現在時刻
    const auto now = std::chrono::steady_clock::now();

    // ロード画面の経過時間
    const float elapsed = std::chrono::duration<float>(now - m_startTime).count();

    // 最低表示時間が経過していない
    if (elapsed < MIN_LOADING_TIME)return;

    // ゲームの初期化が終わっていない
    if (!m_pLoadingGame->IsLoadFinished())return;

    // 二重実行防止
    if (m_isLoadStarted)return;

    m_isLoadStarted = true;

    // 準備済みのゲームシーンへ切り替える
    RequestPreparedSceneChange(m_pLoadingGame);

    // 所有権をSceneManagerへ渡す
    m_pLoadingGame = nullptr;
}



// 描画処理


void SceneLoading::Draw()
{
    // 深度テストを無効化
    SetDepthTest(DEPTH_DISABLE);

    // カリングを無効化
    SetCullingMode(D3D11_CULL_NONE);

    // アルファブレンド
    SetBlendMode(BLEND_ALPHA);

    // 背景画像
    DrawLoadingImage(
        m_pBackground,
        SCREEN_WIDTH * 0.5f,
        SCREEN_HEIGHT * 0.5f,
        SCREEN_WIDTH,
        SCREEN_HEIGHT);


    // LOADING文字
    DrawLoadingImage(
        m_pLoadingText,
        LOADING_X,
        LOADING_Y,
        LOADING_WIDTH,
        LOADING_HEIGHT);

    // 点々アニメーション

    // ロード開始からの経過時間
    const auto now =std::chrono::steady_clock::now();

    const float elapsed =std::chrono::duration<float>(now - m_startTime).count();

    // 点々を描画
    DrawLoadingDots(elapsed);

    // 描画設定を戻す
    SetCullingMode(D3D11_CULL_BACK);
    SetDepthTest(DEPTH_ENABLE);
}