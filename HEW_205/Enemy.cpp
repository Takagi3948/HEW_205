#include "Enemy.h"
#include "Geometory.h"
#include <DirectXMath.h>

CEnemy::CEnemy(float posx, float posy, float posz, float sizex, float sizey, float sizez)
	:m_pos{ posx,posy,posz }
	,m_scale{ sizex,sizey,sizez }
    ,m_modelOffset{0.0f,0.0f,0.0f}
	,m_collision()
	,m_pModel(nullptr)
    ,m_pCamera(nullptr)
    ,m_pSpeed(nullptr)
{
	m_collision.type = Collision::eBox;
    m_pModel = new Model();
}

CEnemy::~CEnemy()
{
    m_pCamera = nullptr;
    m_pSpeed = nullptr;
	if (m_pModel)
	{
		delete m_pModel;
		m_pModel = nullptr;
	}
}

//更新処理
void CEnemy::Update()
{
	//座標の設定
	m_collision.box.center.x = m_pos[0];
	m_collision.box.center.y = m_pos[1];
	m_collision.box.center.z = m_pos[2];

	//サイズの設定
	m_collision.box.size.x = m_scale[0];
	m_collision.box.size.y = m_scale[1];
	m_collision.box.size.z = m_scale[2];

}

//描画処理
void CEnemy::Draw()
{
	//変換行列の計算
	DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(
        m_pos[0] + m_modelOffset.x, 
        m_pos[1] + m_modelOffset.y,
        m_pos[2] + m_modelOffset.z
    );
    DirectX::XMMATRIX Ry = DirectX::XMMatrixRotationY(DirectX::XMConvertToRadians(-90.0f));
	DirectX::XMMATRIX S = DirectX::XMMatrixScaling(m_scale[0], m_scale[1], m_scale[2]);
	DirectX::XMMATRIX mat = S * Ry * T;

	//変換行列をGPUに渡すための前処理
	mat = DirectX::XMMatrixTranspose(mat);
	DirectX::XMFLOAT4X4 fMat;
	//matをfMatに格納
	DirectX::XMStoreFloat4x4(&fMat, mat);


    // 描画処理
    //Geometory::SetWorld(fMat);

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

            material.ambient.x = 3.5f; // xは赤(r)を示す 
            material.ambient.y = 3.5f; // yは緑(g)を示す 
            material.ambient.z = 3.5f; // zは青(b)を示す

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

        }

#ifdef DEBUG
        if (0)
        {
            //元の四角の表示
            DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(m_pos[0], m_pos[1], m_pos[2]);

            DirectX::XMMATRIX Ry =
                DirectX::XMMatrixRotationY(DirectX::XMConvertToRadians(90.0f));
            DirectX::XMMATRIX S = DirectX::XMMatrixScaling(m_scale[0], m_scale[1], m_scale[2]);//新たにm_sizeを作ったのでこちらで代用。
            DirectX::XMMATRIX mat = S * Ry * T;

            //変換行列をGPUに渡すための前処理
            mat = DirectX::XMMatrixTranspose(mat);
            DirectX::XMFLOAT4X4 fMat;
            //matをfMatに格納
            DirectX::XMStoreFloat4x4(&fMat, mat);


            //描画処理
            Geometory::SetWorld(fMat);
            Geometory::DrawBox();
        }
#endif // _DEBUG

    }
    {
        //モデルなし
        Geometory::DrawBox();
    }
}


//座標の設定
void CEnemy::SetPos(float x, float y, float z)
{
	m_pos[0] = x;
	m_pos[1] = y;
	m_pos[2] = z;
}

//拡大率の設定
void CEnemy::SetScale(float x, float y, float z)
{
	m_scale[0] = x;
	m_scale[1] = y;
	m_scale[2] = z;
}
