#include "Player.h"
#include "Geometory.h"
#include <DirectXMath.h>
#include "Defines.h"
#include "Input.h"

CPlayer::CPlayer()
    : m_pos{ 0.0f,0.0f,0.0f }
    , m_speedY(0.012f)
    , m_isGround(false)
    , m_collision()
    , m_sidecollision()
    , m_pModel(nullptr)
    , m_modelOffset{ 0.0f,-0.5f,0.0f }
{
    m_collision.type = Collision::eLine;
    m_sidecollision.type = Collision::eLine;

    m_pModel = new Model();
    m_pModel->Load("Assets/Model/Running.fbx", 0.008f); // モーション込みのファイルから見た目だけ読込
    m_pModel->AddAnimation("Assets/Model/Running.fbx"); // モーションのデータだけ追加
    m_pModel->PlayAnime(0, true);

}

CPlayer::~CPlayer()
{
    if (m_pModel)
    {
        delete m_pModel;
        m_pModel = nullptr;
    }

}

void CPlayer::Update()
{
    /*
    // 移動速度
    const float MOVE_SPEED = 0.05f;
    const float JUMP_MOVE_SPEED = 0.02f;

    // ジャンプ中かどうかで移動速度を変更
    float moveSpeed = MOVE_SPEED;

    if (!m_isGround)
    {
        moveSpeed = JUMP_MOVE_SPEED;
    }

    // 移動処理
    if (IsKeyPress('A') && IsKeyPress(VK_LEFT))
    {
        m_pos[0] -= moveSpeed;
    }

    if (IsKeyPress('D') && IsKeyPress(VK_RIGHT))
    {
        m_pos[0] += moveSpeed;
    }
    */

    m_pModel->Step(1.0f / 60.0f);

    // 当たり判定の更新
    m_collision.line.start = {
        m_pos[0],
        m_pos[1],
        m_pos[2]
    };

    m_collision.line.end = {
        m_pos[0],
        m_pos[1] - 0.55f,
        m_pos[2]
    };

    //横方向
    m_sidecollision.line.start = {
        m_pos[0] - 0.25f,
        m_pos[1],
        m_pos[2]
    };

    //移動方向に線分を
    m_sidecollision.line.end = {
       m_pos[0] + 0.25f ,
       m_pos[1],
       m_pos[2]
    };

}

void CPlayer::Draw()
{
    // 変換行列の計算
    DirectX::XMMATRIX T =
        DirectX::XMMatrixTranslation(
            m_pos[0] + m_modelOffset.x,
            m_pos[1] + m_modelOffset.y,
            m_pos[2] + m_modelOffset.z
        );

    DirectX::XMMATRIX Rx =
        DirectX::XMMatrixRotationX(0);

    DirectX::XMMATRIX Ry =
        DirectX::XMMatrixRotationY(DirectX::XMConvertToRadians(45.0f));

    DirectX::XMMATRIX Rz =
        DirectX::XMMatrixRotationZ(0);

    DirectX::XMMATRIX R = Rx * Ry * Rz;

    DirectX::XMMATRIX S =
        DirectX::XMMatrixScaling(1.5f, 1.0f, 0.5f);

    DirectX::XMMATRIX mat = S * R * T;

    // GPUに渡すための前処理
    mat = DirectX::XMMatrixTranspose(mat);

    DirectX::XMFLOAT4X4 fMat;
    DirectX::XMStoreFloat4x4(&fMat, mat);

    // 描画処理
    Geometory::SetWorld(fMat);

    if (m_pModel != nullptr)
    {
        //モデル
        //シェーダーに必要なデータを設定
        ShaderList::SetWorld(fMat);

        // モデルに使用する各種シェーダーを設定 
        m_pModel->SetVertexShader(ShaderList::GetVS(ShaderList::VS_WORLD));
        m_pModel->SetPixelShader(ShaderList::GetPS(ShaderList::PS_LAMBERT));

        // メッシュ別にモデルを表示 
        for (int i = 0; i < m_pModel->GetMeshNum(); ++i) {

            // モデルのメッシュを取得 
            const Model::Mesh* mesh = m_pModel->GetMesh(i);

            // メッシュに割り当てられているマテリアルを取得 
            Model::Material material = *m_pModel->GetMaterial(mesh->materialID);

            material.ambient.x = 1.0f; // xは赤(r)を示す 
            material.ambient.y = 1.0f; // yは緑(g)を示す 
            material.ambient.z = 1.0f; // zは青(b)を示す

            // シェーダーへマテリアルを設定 
            ShaderList::SetMaterial(material);

            m_pModel->SetVertexShader(ShaderList::GetVS(ShaderList::VS_ANIME));
            DirectX::XMFLOAT4X4 bones[200];
            for (int boneIdx = 0; boneIdx < mesh->bones.size(); ++boneIdx)
            {
                const Model::Bone& bone = mesh->bones[boneIdx];
                DirectX::XMStoreFloat4x4(
                    &bones[boneIdx],
                    DirectX::XMMatrixTranspose(bone.invOffset * m_pModel->GetBoneMatrix(bone.nodeIndex))
                );
            }
            ShaderList::SetBones(bones);

            // モデルの描画(内部的に一括で行っていた描画処理を、メッシュごとの描画処理に変更) 
            m_pModel->Draw(i);
        }


       

    }
    else
    {
        //モデルなし
        Geometory::DrawBox();
    }
    


}

void CPlayer::SetPos(float x, float y, float z)
{
    m_pos[0] = x;
    m_pos[1] = y;
    m_pos[2] = z;
}

DirectX::XMFLOAT2 CPlayer::GetPos()
{
    DirectX::XMFLOAT2 Pos = {
        m_pos[0],
        m_pos[1]
    };

    return Pos;
}

void CPlayer::SetLineStart(DirectX::XMFLOAT3 Pos)
{
    m_collision.line.start = Pos;
}