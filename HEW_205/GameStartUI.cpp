#include "GameStartUI.h"
#include "Sprite.h"
#include "Input.h"
#include "Defines.h"

#include <DirectXMath.h>
#include <cmath>

GameStartUI::GameStartUI(
    CFruit* fruit,
    CPlayerManager* playerManager,
    Camera* camera)
    : m_state(WAIT)
    , m_pTexture(nullptr)
    , m_pFruit(fruit)
    , m_pPlayerManager(playerManager)
    , m_pCamera(camera)
    , m_pos(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f)
    , m_velocity(0.0f, 0.0f)
    , m_flyDistance(0.0f)
{
    m_pTexture = new Texture();

    if (FAILED(m_pTexture->Create("Assets/Model/Start.png")))
    {
        MessageBox(NULL,"START画像の読み込み失敗","Error",MB_OK);
    }
}

GameStartUI::~GameStartUI()
{
    if (m_pTexture)
    {
        delete m_pTexture;
        m_pTexture = nullptr;
    }
}

bool GameStartUI::IsWaiting()
{
    return m_state == WAIT;
}

void GameStartUI::Update()
{
    if (m_state == FINISH)
    {
        return;
    }

    // Enterキー待ち
    if (m_state == WAIT)
    {
        if (IsKeyTrigger(VK_RETURN))
        {
            m_state = FALL;
        }

        return;
    }

    // フルーツと一緒に落下
    if (m_state == FALL)
    {
        // フルーツまたはカメラが存在しなければ処理しない
        if (!m_pFruit || !m_pCamera)return;

        // フルーツの3D座標
        DirectX::XMFLOAT3 fruitPos = m_pFruit->GetPos();

        // カメラのビュー行列
        DirectX::XMFLOAT4X4 fView = m_pCamera->GetViewMatrix(false);

        // カメラの投影行列
        DirectX::XMFLOAT4X4 fProj = m_pCamera->GetProjectionMatrix(false);
        DirectX::XMMATRIX view = DirectX::XMLoadFloat4x4(&fView);
        DirectX::XMMATRIX proj = DirectX::XMLoadFloat4x4(&fProj);
        // フルーツの座標をXMVECTORへ変換
        DirectX::XMVECTOR worldPos =DirectX::XMLoadFloat3(&fruitPos);
        // 3D座標を2D画面座標へ変換
        DirectX::XMVECTOR screenPos =
            DirectX::XMVector3Project(
                worldPos,
                0.0f,
                0.0f,
                SCREEN_WIDTH,
                SCREEN_HEIGHT,
                0.0f,
                1.0f,
                proj,
                view,
                DirectX::XMMatrixIdentity());
        // 計算した画面座標をXMFLOAT3に保存
        DirectX::XMFLOAT3 screen;
        DirectX::XMStoreFloat3(&screen,screenPos);

        // STARTをフルーツの画面座標へ移動
        m_pos.x = screen.x;
        m_pos.y = screen.y;

        // 台への反射を確認
        DirectX::XMFLOAT3 bounceVelocity;

        if (m_pFruit->ConsumeStandBounce(bounceVelocity))
        {
            // 反射方向を画面上の方向へ変換
            DirectX::XMFLOAT3 nextPos =
            {
                fruitPos.x + bounceVelocity.x,
                fruitPos.y + bounceVelocity.y,
                fruitPos.z + bounceVelocity.z
            };
            // 反射方向の3D座標を計算用ベクトルに変換
            DirectX::XMVECTOR nextWorld = DirectX::XMLoadFloat3(&nextPos);
            // 反射方向の3D座標を2D画面座標へ変換
            DirectX::XMVECTOR nextScreen =
                DirectX::XMVector3Project(
                   nextWorld,
                    0.0f,
                    0.0f,
                    SCREEN_WIDTH,
                    SCREEN_HEIGHT,
                    0.0f,
                    1.0f,
                    proj,
                    view,
                    DirectX::XMMatrixIdentity());
            // 変換した反射方向の画面座標を保存
            DirectX::XMFLOAT3 projectedNext;
            DirectX::XMStoreFloat3(&projectedNext,nextScreen);

            // 画面上の反射方向
            float dirX = projectedNext.x - m_pos.x;
            float dirY = projectedNext.y - m_pos.y;

            float length = std::sqrt(dirX * dirX + dirY * dirY);

            if (length > 0.0001f)
            {
                // STARTが直進する速度
                const float flySpeed = 4.0f;//ここで速度調整
                m_velocity.x = dirX / length * flySpeed;
                m_velocity.y = dirY / length * flySpeed;

                // フルーツから分離
                m_state = FLY;
            }
        }
    }
    else if (m_state == FLY)
    {
        // 一定速度で直進
        m_pos.x += m_velocity.x;
        m_pos.y += m_velocity.y;

        // 移動距離を加算
        m_flyDistance += std::sqrt(
            m_velocity.x * m_velocity.x +
            m_velocity.y * m_velocity.y);

        // 300ピクセル移動したら消す
        if (m_flyDistance >= 500.0f)
        {
            m_state = FINISH;
        }
    }
}

void GameStartUI::Draw()
{
    if (m_state == FINISH || !m_pTexture)return;

    // 2D描画用ビュー行列
    DirectX::XMMATRIX V =
        DirectX::XMMatrixIdentity();

    // 2D描画用投影行列
    DirectX::XMMATRIX P =
        DirectX::XMMatrixOrthographicOffCenterLH(0.0f, SCREEN_WIDTH, SCREEN_HEIGHT,0.0f,0.0f,1.0f);

    // ワールド行列
    DirectX::XMMATRIX T =
        DirectX::XMMatrixTranslation(m_pos.x, m_pos.y, 0.0f);

    DirectX::XMMATRIX S =
        DirectX::XMMatrixScaling(1.0f,-1.0f,1.0f);

    DirectX::XMMATRIX world = S * T;

    DirectX::XMFLOAT4X4 fV;
    DirectX::XMFLOAT4X4 fP;
    DirectX::XMFLOAT4X4 fMat;

    DirectX::XMStoreFloat4x4(&fV,DirectX::XMMatrixTranspose(V));
    DirectX::XMStoreFloat4x4(&fP,DirectX::XMMatrixTranspose(P));
    DirectX::XMStoreFloat4x4(&fMat,DirectX::XMMatrixTranspose(world));

    // Sprite設定
    Sprite::SetView(fV);
    Sprite::SetProjection(fP);
    Sprite::SetWorld(fMat);
    Sprite::SetSize({ 300.0f, 150.0f });
    Sprite::SetOffset({ 0.0f, 0.0f });
    Sprite::SetUVPos({ 0.0f, 0.0f });
    Sprite::SetUVScale({ 1.0f, 1.0f });
    Sprite::SetColor({1.0f,1.0f,1.0f,1.0f});
    Sprite::SetTexture(m_pTexture);
    Sprite::Draw();
}