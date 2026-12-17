#include "StageObject.h"
#include "Geometory.h"
#include <DirectXMath.h>

CStageObject::CStageObject(float posx, float posy, float posz, float sizex, float sizey, float sizez,float angleY)
    :m_pos{ posx,posy,posz }
    , m_AngleY(angleY)
    , m_scale{ sizex,sizey,sizez }
    , m_modelOffset{ 0.0f,0.0f,0.0f }
    , m_pModel(nullptr)
    , m_pCamera(nullptr)
{
    m_pModel = new Model();
}

CStageObject::~CStageObject()
{
    m_pCamera = nullptr;
    if (m_pModel)
    {
        delete m_pModel;
        m_pModel = nullptr;
    }
}

//更新処理
void CStageObject::Update()
{


}

//描画処理
void CStageObject::Draw()
{
    //変換行列の計算
    DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(
        m_pos[0] + m_modelOffset.x,
        m_pos[1] + m_modelOffset.y,
        m_pos[2] + m_modelOffset.z
    );
    DirectX::XMMATRIX Ry = DirectX::XMMatrixRotationY(DirectX::XMConvertToRadians(m_AngleY));
    DirectX::XMMATRIX S = DirectX::XMMatrixScaling(m_scale[0], m_scale[1], m_scale[2]);
    DirectX::XMMATRIX mat = S * Ry * T;

    //変換行列をGPUに渡すための前処理
    mat = DirectX::XMMatrixTranspose(mat);
    DirectX::XMFLOAT4X4 fMat;
    //matをfMatに格納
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

            //青みがかった背景にすれば奥行きが出ていい感じになるよ
            //dokowoizireto
            
            // 環境光
            material.ambient.x = 3.0f; // R
            material.ambient.y = 3.0f; // G
            material.ambient.z = 3.0f; // B

            /*
            // 拡散反射光
            material.diffuse.x = 0.6f; // R
            material.diffuse.y = 0.6f; // G
            material.diffuse.z = 0.6f; // B

            // 鏡面反射光
            
            material.specular.x = 0.1f;
            material.specular.y = 0.1f;
            material.specular.z = 0.15f;
            */

            // シェーダーへマテリアルを設定 
            ShaderList::SetMaterial(material);

            //アニメーション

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

            // Geometory::SetWorld(fMat);
            // Geometory::DrawBox();

        }

    }
    else
    {
        //モデルなし
        Geometory::DrawBox();
    }
}
