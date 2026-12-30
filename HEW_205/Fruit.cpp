#include "Fruit.h"
#include "Geometory.h"
#include <DirectXMath.h>
#include"Defines.h"
#include "Collision.h"

namespace
{
	const float Fruit_GRAVITY      = 0.001f; // 毎フレーム速度に足す量
	const float BOUNCE_SPEED = 0.15f;  // 跳ね返り直後の速さ（1フレームあたり）
	const float HIT_OFFSET_Y = 0.0f;   // m_pos から判定球の中心までの高さ（既存の +0.5f）
	const float HIT_RADIUS   = 0.05f;  // 判定球の半径（既存の radius/10）
	const float PUSH_OUT     = 0.001f; // 跳ね返し後に台から浮かせる量
	const float OUT_Y        = -9.0f;  // 画面外に飛ばす仮の高さ（既存）
	const float RESTITUTION = 1.0f; // 反発係数（1.0 = エネルギー損失なし）
	const float BASE_BOUNCE_SPEED = 0.1f;  //基準となる強さ
	const float CENTER_BOUNCE = 1.0f; // 中央の強さ
	const float EDGE_BOUNCE = 0.5f; // 端の強さ
	const float HIT_TIME = 10.0f;	//ヒットストップ中の時間停止
	const int INVINCIBLE_TIME = 60; // 無敵時間（1秒）

}

CFruit::CFruit()
	:m_pos(0.0f, 10.0f, 0.0f)
	, m_vel(0.0f, 0.0f, 0.0f)
	, m_rot(0.0f, 0.0f, 0.0f)
	, m_isRotating(false)
	, radius(0.3f)
	, m_pModel(nullptr)
	, m_pCamera(nullptr)
	, m_pStand(nullptr)
	, m_pGround(nullptr)
	, m_EnemyCollision()
	, m_GroundCollision()
	, m_isEnemyHit(false)
	, m_hitCount(5)
	, b_CheckRespown(false)
	, m_pSE{ nullptr, nullptr, nullptr }
	, m_pSEVoice(nullptr)
	, m_pSpeed(nullptr)
	, m_HitTime(HIT_TIME)
	, m_HitPos(0.0f, 0.0f, 0.0f)
	,m_isStandBounce(false)
	,m_standBounceVelocity(0.0f,0.0f,0.0f)
	, m_scale(3.0f)
	, SE_cooltime(0)
	, m_InvincibleTime(0) // 無敵時間
{
	m_pModel = new Model();

	if (!m_pModel->Load("Assets/Model/kazitu/kazitu.fbx", 0.023f))
	{
		MessageBox(NULL, "モデル読み込み失敗", "Load Error", MB_OK);
	}

	m_EnemyCollision.type = Collision::eSphere;
	m_GroundCollision.type = Collision::eLine;

	m_pSE[0] = LoadSound("Sound/SE/bound.mp3", false);
	m_pSE[1] = LoadSound("Sound/SE/damage.mp3", false);
	m_pSE[2] = LoadSound("Sound/SE/dead.mp3", false);
}

CFruit::~CFruit()
{
	if (m_pSEVoice != nullptr)
	{
		m_pSEVoice->Stop();
		m_pSEVoice->DestroyVoice();
		m_pSEVoice = nullptr;
	}

	m_pCamera = nullptr;
	m_pGround = nullptr;
	m_pSpeed = nullptr;

	if (m_pModel)
	{
		delete m_pModel;
		m_pModel = nullptr;
	}
}

void CFruit::Update()
{
	if (m_pos.y <= OUT_Y) return;//画面外に落ちた物は何もしない

	// 無敵時間のカウントダウン
	if (m_InvincibleTime > 0 && !m_pSpeed->IsHitStop())
	{
		m_InvincibleTime--;
	}

	//ヒットストップ中なら振動する処理
	if (m_pSpeed->IsHitStop())
	{
		if (m_HitTime > 0.0f)
			m_HitTime--;

		// 経過フレーム数
		float elapsed = HIT_TIME - m_HitTime - 5.0f;

		// 振幅：最初は最大の0.1、徐々に小さくする
		float length = 0.1f * (1.0f - elapsed / 10.0f);

		// 振動速度
		float angle = elapsed * 2.5f + 10.0f;

		m_HitPos = {
			sinf(angle) * length,
			cosf(angle) * length,
			0.0f
		};
	}
	else	//そうでないなら普通の処理
	{

		//動かす前に判定球の中心
		DirectX::XMFLOAT3 prev = { m_pos.x, m_pos.y + HIT_OFFSET_Y, m_pos.z };

		//重力→速度→位置
		m_vel.y -= Fruit_GRAVITY;
		m_pos.x += m_vel.x * m_pSpeed->GetSpeed();
		m_pos.y += m_vel.y * m_pSpeed->GetSpeed();

		DirectX::XMFLOAT3 cur = { m_pos.x, m_pos.y + HIT_OFFSET_Y, m_pos.z };

		//台との判定
		if (m_pStand)
		{
			DirectX::XMFLOAT3 hitPos, n;
			// 台との判定
			if (m_pStand)
			{
				DirectX::XMFLOAT3 hitPos, n;

				if (m_pStand->SweptHit(prev, cur, HIT_RADIUS, hitPos, n))
				{
					// 初めて台に当たったら回転開始
					m_isRotating = true;

					// 衝突直前の速度
					DirectX::XMFLOAT3 inVel = m_vel;

					// 入射角を考慮した反射
					float dot = inVel.x * n.x + inVel.y * n.y;

					m_vel.x = inVel.x - 2.0f * dot * n.x;
					m_vel.y = inVel.y - 2.0f * dot * n.y;

					float reflectX = inVel.x - 2.0f * dot * n.x;
					float reflectY = inVel.y - 2.0f * dot * n.y;

					// 反射方向の長さ
					float length = sqrtf(reflectX * reflectX + reflectY * reflectY);


					// ---------------------------------
					// 当たった位置による反発力の調整
					// ---------------------------------

					// Standの中心位置と半分の幅を取得
					float centerX = m_pStand->GetPos().x;
					float halfWidth = m_pStand->GetSize().x * 0.5f;

					// 中央からの距離を0～1に正規化
					float t = fabsf(hitPos.x - centerX) / halfWidth;

					// 範囲外にならないように制限
					if (t > 1.0f)
					{
						t = 1.0f;
					}

					// 中央1.5倍、端0.3倍
					float bouncePower = CENTER_BOUNCE
						+ (EDGE_BOUNCE - CENTER_BOUNCE) * t;

				// ずっと加算されないように
				if (length > 0.0001f)
				{
					m_vel.x = (reflectX / length) * BASE_BOUNCE_SPEED * bouncePower;
					m_vel.y = (reflectY / length) * BASE_BOUNCE_SPEED * bouncePower;
					// 台に反射した瞬間の速度を保存
					m_standBounceVelocity = m_vel;
					m_isStandBounce = true;
				}

					// 台へのめり込み防止
					m_pos.x = hitPos.x + n.x * PUSH_OUT;
					m_pos.y = hitPos.y + n.y * PUSH_OUT - HIT_OFFSET_Y;

					//10Fだけ効果音を鳴らさないようにする
					if (SE_cooltime == 0)
					{
						m_pSEVoice = PlaySound(m_pSE[0]);
						m_pSEVoice->SetVolume(1.0f);
						SE_cooltime = 10;

					}
					
				}
			}
		}

		if (SE_cooltime != 0)
			SE_cooltime--;

		//当たり判定の計算
		m_EnemyCollision.sphere.center = m_pos;
		m_EnemyCollision.sphere.radius = radius;

		m_GroundCollision.line.start = {
			m_pos.x,
			m_pos.y,
			m_pos.z
		};

		m_GroundCollision.line.end = {
			m_pos.x,
			m_pos.y - 0.25f,
			m_pos.z
		};

		// 回転開始後はずっと回転
		if (m_isRotating)
		{
			m_rot.x += 0.04;
			m_rot.y += 0.04;
			m_rot.z -= 0.07;

			if (m_rot.y >= DirectX::XM_2PI)
			{
				m_rot.y -= DirectX::XM_2PI;
			}
		}
	}
}

void CFruit::Draw()
{
	//フルーツが完全に縮小したら描写しない
	if (m_scale <= 0.0f)return;

	// 無敵時間中は5フレームごとに点滅
	if (m_InvincibleTime > 0)
	{
		if ((m_InvincibleTime / 5) % 2 == 1)
		{
			return;
		}
	}

	//変換行列の計算
	DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(
		m_pos.x + m_HitPos.x,
		m_pos.y + m_HitPos.y,
		m_pos.z + m_HitPos.z
	);

	DirectX::XMMATRIX Rx = DirectX::XMMatrixRotationX(m_rot.x);
	DirectX::XMMATRIX Ry = DirectX::XMMatrixRotationY(m_rot.y);
	DirectX::XMMATRIX Rz = DirectX::XMMatrixRotationZ(m_rot.z);
	DirectX::XMMATRIX R = Rx * Ry * Rz;
	DirectX::XMMATRIX S = DirectX::XMMatrixScaling(m_scale,m_scale,m_scale);
	// 中心位置の補正
	DirectX::XMMATRIX C = DirectX::XMMatrixTranslation(0.0f, -0.14f, 0.0f);
	DirectX::XMMATRIX mat = C * S * R * T;

	//変換行列をGPUに渡すための前処理
	mat = DirectX::XMMatrixTranspose(mat);
	DirectX::XMFLOAT4X4 fMat;
	//matをfMatに格納
	DirectX::XMStoreFloat4x4(&fMat, mat);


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

		switch (m_hitCount)
		{
		case 5:
			// 通常色
			material.ambient.x = 2.0f;
			material.ambient.y = 2.0f;
			material.ambient.z = 2.0f;
			break;

		case 4:
			// ちょいくすんだ色
			material.ambient.x = 1.0f;
			material.ambient.y = 1.0f;
			material.ambient.z = 1.0f;
			break;

		case 3:
			// ちょい暗め
			material.ambient.x = 0.5f;
			material.ambient.y = 0.5f;
			material.ambient.z = 0.5f;
			break;

		case 2:
			// 暗め
			material.ambient.x = -0.5f;
			material.ambient.y = -0.5f;
			material.ambient.z = -0.5f;
			break;

		case 1:
			// 結構暗め
			material.ambient.x = -1.5f;
			material.ambient.y = -1.5f;
			material.ambient.z = -1.5f;
			break;

		case 0:
			// ゲームオーバー
			material.ambient.x = -2.0f;
			material.ambient.y = -2.0f;
			material.ambient.z = -2.0f;
			break;
		}
		// シェーダーへマテリアルを設定
		ShaderList::SetMaterial(material);

		// モデルの描画(内部的に一括で行っていた描画処理を、メッシュごとの描画処理に変更)
		m_pModel->Draw(i);
	}


}

bool CFruit::OnEnemyCollision(Collision::Result collision,Collision::Info enemyBox)
{
	//入射角も含めた反射
	// EnemyのBOXの範囲を取得
	float minX = enemyBox.box.center.x - enemyBox.box.size.x * 0.5f;
	float maxX = enemyBox.box.center.x + enemyBox.box.size.x * 0.5f;
	float minY = enemyBox.box.center.y - enemyBox.box.size.y * 0.5f;
	float maxY = enemyBox.box.center.y + enemyBox.box.size.y * 0.5f;

	// Fruitの中心に最も近いBOX上の点を求める
	float closestX = m_pos.x;
	float closestY = m_pos.y;

	if (closestX < minX) closestX = minX;
	if (closestX > maxX) closestX = maxX;

	if (closestY < minY) closestY = minY;
	if (closestY > maxY) closestY = maxY;

	// 法線を計算
	float nx = m_pos.x - closestX;
	float ny = m_pos.y - closestY;

	float length = sqrtf(nx * nx + ny * ny);

	// BOX内部に中心が入っている場合
	if (length < 0.0001f)
	{
		float left = m_pos.x - minX;
		float right = maxX - m_pos.x;
		float bottom = m_pos.y - minY;
		float top = maxY - m_pos.y;

		float minDist = left;
		nx = -1.0f;
		ny = 0.0f;

		if (right < minDist)
		{
			minDist = right;
			nx = 1.0f;
			ny = 0.0f;
		}

		if (bottom < minDist)
		{
			minDist = bottom;
			nx = 0.0f;
			ny = -1.0f;
		}

		if (top < minDist)
		{
			nx = 0.0f;
			ny = 1.0f;
		}
	}
	else
	{
		nx /= length;
		ny /= length;
	}

	// 衝突直前の速度
	DirectX::XMFLOAT3 inVel = m_vel;

	// 入射角を考慮した反射
	float dot = inVel.x * nx + inVel.y * ny;

	// Enemyから離れる方向なら反射しない
	if (dot >= 0.0f) return false;

	// 跳ね返る角度
	float angle = DirectX::XMConvertToRadians(75.0f);

	// 衝突直前の速度の大きさを取得
	float speed = sqrtf(inVel.x * inVel.x + inVel.y * inVel.y);

	// 跳ね返る左右の方向
	float direction = 1.0f;

	// 障害物の中心より左側なら左に跳ね返る
	if (m_pos.x < enemyBox.box.center.x)
	{
		direction = -1.0f;
	}

	// 指定した角度で斜め上に跳ね返る
	m_vel.x = cosf(angle) * speed * direction;
	m_vel.y = sinf(angle) * speed;

	// めり込み防止
	float offset = radius + PUSH_OUT;

	// 横または下から衝突した場合
	if (ny <= 0.0f)
	{
		if (direction < 0.0f)
		{
			m_pos.x = minX - offset;
		}
		else
		{
			m_pos.x = maxX + offset;
		}
	}
	// 上から衝突した場合
	else
	{
		m_pos.x = closestX + nx * offset;
		m_pos.y = maxY + ny * offset;
	}


	// 無敵時間中ならダメージ処理を行わない
	if (m_InvincibleTime > 0)
	{
		return false;
	}

	// 無敵時間の開始
	m_InvincibleTime = INVINCIBLE_TIME;

	// 障害物に衝突したことを記録
	m_isEnemyHit = true;

	// Enemyから離れる方向なら反射しない
	if (dot >= 0.0f) return false;

	// 障害物に当たった回数を減らす
	if (m_hitCount > 0)
	{
		m_hitCount--;
	}

	// 5回当たったらゲームオーバー
	if (m_hitCount <= 0)
	{
		m_hitCount = 0;

		m_HitTime = HIT_TIME;
		m_HitPos = { 0.0f, 0.0f, 0.0f };
		//デスストップの開始
		m_pSpeed->StartDeathStop(0.2f, 60.0f);

		//死んだらtrue
		return true;
	}

	m_pSEVoice = PlaySound(m_pSE[1]);
	m_pSEVoice->SetVolume(1.0f);
	m_HitTime = HIT_TIME;
	m_HitPos = { 0.0f, 0.0f, 0.0f };

	//ヒットストップの発生
	m_pSpeed->StartHitStop(0.1f);

	//死んでないならfalse
	return false;

}

void CFruit::OnGroundCollision(Collision::Result collision)
{
	m_pSEVoice = PlaySound(m_pSE[2]);
	m_pSEVoice->SetVolume(1.0f);
	//デスストップの開始
	m_pSpeed->StartDeathStop(0.2f, 60.0f);

	b_CheckRespown = true;
}

void CFruit::SetPos(float x, float y, float z)
{
	m_pos.x = x;
	m_pos.y = y;
	m_pos.z = z;
}

DirectX::XMFLOAT3 CFruit::GetPos()
{
	return m_pos;
}

float CFruit::GetRadius()
{
	return radius;
}

bool CFruit::CheckRespown()
{
	return b_CheckRespown;
}

//死亡を返す
bool CFruit::IsGameOver()
{
	if (m_hitCount == 0)
		return true;
	else
		return false;
}

bool CFruit::ConsumeStandBounce(DirectX::XMFLOAT3& velocity)
{
	if (!m_isStandBounce)return false;

	velocity = m_standBounceVelocity;
	m_isStandBounce = false;

	return true;
}

void CFruit::SetScale(float scale)
{
	if (scale < 0.0f)scale = 0.0f;

	m_scale = scale;

}

// チェックポイントへ移動
void CFruit::CheckpointRespawn(float x, float y, float z)
{
	// フルーツの位置
	m_pos = { x, y, z };
	// 速度リセット
	m_vel = { 0.0f, 0.0f, 0.0f };
	//ヒットカウントリセット
	m_hitCount = 5;
	// 敵との当たり判定
	m_EnemyCollision.sphere.center = m_pos;
	// 地面との当たり判定
	m_GroundCollision.line.start = m_pos;

	m_GroundCollision.line.end = {m_pos.x,m_pos.y - 0.25f,m_pos.z};
}
