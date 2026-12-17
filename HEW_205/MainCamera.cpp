#include "MainCamera.h"
#include"Fruit.h"

MainCamera::MainCamera()
	//:m_pLeftPlayer(nullptr)
	: m_radXZ(0.0f)
	, m_radY(0.0f)
	, m_radius(5.0f)
	,m_isZooming(false),m_isZoomFnished(false)
	,m_zoomTime(0.0f),m_zoomDuration(0.1f)
	, m_startPos(0.0f, 0.0f, 0.0f), m_startLook(0.0f, 0.0f, 0.0f)
	, m_targetPos(0.0f, 0.0f, 0.0f), m_targetLook(0.0f, 0.0f, 0.0f)
	, m_hitZoomTime(-1.0f), m_hitStartZ(0.0f)
	,m_isStartCameraFinished(false)
	, m_normalPos(0.0f, 0.0f, 0.0f)
	, m_normalLook(0.0f, 0.0f, 0.0f)
{
	//m_pLeftPlayer = new CLeftPlayer();
	// 通常カメラの初期状態を保存
	m_normalPos = m_pos;
	m_normalLook = m_look;
}

MainCamera::~MainCamera()
{

}

void MainCamera::Update()
{
	//ズーム中だったら
	if (m_isZooming && !m_isZoomFnished)
	{
		ZoomFruit();
		return;
	}
	//障害物ズーム中でなければ終了
	if (m_hitZoomTime < 0.0f)return;

	const float hitStopTime = 0.2f;   // フルーツ停止時間（下にあるやついじって）
	const float zoomInTime = 0.03f;   // ズームイン時間
	const float zoomOutTime = 0.8f;   // ズームアウト時間
	const float zoomDistance = 1.2f; // ズーム距離

	// 経過時間
	m_hitZoomTime += 1.0f / FPS;

	float t = 0.0f;

	// 一瞬でズームイン
	if (m_hitZoomTime < zoomInTime)
	{
		t = m_hitZoomTime / zoomInTime;
	}
	// 最大ズームを維持
	else if (m_hitZoomTime < hitStopTime)
	{
		t = 1.0f;
	}
	//ズームアウト
	else
	{
		t = 1.0f - (m_hitZoomTime - hitStopTime) / zoomOutTime;
	}
	// 0.0～1.0に制限
	if (t < 0.0f)t = 0.0f;
	if (t > 1.0f)t = 1.0f;

	// SmoothStep
	float smoothT = t * t * (3.0f - 2.0f * t);

	// プレイヤー中心を維持したまま軽くズーム
	m_pos.z = m_hitStartZ + zoomDistance * smoothT;

	// ズーム終了
	if (m_hitZoomTime >= hitStopTime + zoomOutTime)
	{
		m_pos.z = m_hitStartZ;
		m_hitZoomTime = -1.0f;
	}

}

void MainCamera::SetPos(DirectX::XMFLOAT4 Pos)
{
	//ズーム中は通常の追従を停止
	if (m_isZooming)return;
	
	m_pos.x = (Pos.x + Pos.z) / 2;
	m_look.x = (Pos.x + Pos.z) / 2;
}

void MainCamera::StartZoom(DirectX::XMFLOAT3 fruitPos, float fruitRadius)
{
	if (m_isZooming)return;
	
	// 障害物ズーム中なら終了させる
	if (m_hitZoomTime >= 0.0f)
	{
		m_pos.z = m_hitStartZ;
		m_hitZoomTime = -1.0f;
	}
	m_isZooming = true;
	m_isZoomFnished = false;
	m_zoomTime = 0.0f;

	//現在のカメラの位置を保存
	m_startPos = m_pos;
	m_startLook = m_look;
	//フルーツの中心を注視点にする
    m_targetLook = fruitPos;
	// フルーツの正面にカメラを配置
	// 現在のカメラはZマイナス方向から見ている
	float distance = fruitRadius * 6.0f;

	// 近づきすぎないようにする
	if (distance < 0.6f)
	{
		distance = 0.6f;
	}

	m_targetPos = {fruitPos.x,fruitPos.y,fruitPos.z - distance};
}

void MainCamera::ZoomFruit()
{
	//経過時間おｗ進める
	m_zoomTime += 1.0f / FPS;

	//進行割合
	float t = m_zoomTime / m_zoomDuration;
	if (t > 1.0f)t = 1.0f;

	//滑らかに変化させる
	float smoothT = t * t * (3.0f - 2.0f * t);

	//カメラ位置を補間
	m_pos.x = m_startPos.x + (m_targetPos.x - m_startPos.x) * smoothT;
	m_pos.y = m_startPos.y + (m_targetPos.y - m_startPos.y) * smoothT;
	m_pos.z = m_startPos.z + (m_targetPos.z - m_startPos.z) * smoothT;
	//注視点の補間
	m_look.x = m_startLook.x + (m_targetLook.x - m_startLook.x) * smoothT;
	m_look.y = m_startLook.y + (m_targetLook.y - m_startLook.y) * smoothT;
	m_look.z = m_startLook.z + (m_targetLook.z - m_startLook.z) * smoothT;

	// ズーム終了
	if (t >= 1.0f)
	{
		//最終位置を確定
		m_pos = m_targetPos;
		m_look = m_targetLook;
		m_isZoomFnished = true;
	}
}

bool MainCamera::IsZooming()
{
	return m_isZooming ;
}

bool MainCamera::IsZoomFinished()
{
	return m_isZoomFnished;
}

void MainCamera::ResetZoom()
{
	// ズーム開始前のカメラ状態に戻す
	m_pos = m_startPos;
	m_look = m_startLook;

	m_isZooming = false;
	m_isZoomFnished = false;
	m_zoomTime = 0.0f;

	
}

void MainCamera::StarHitZoom()
{
	// 死亡ズーム中なら開始しない
	if (m_isZooming)return;

	// すでに障害物ズーム中なら開始しない
	if (m_hitZoomTime >= 0.0f)return;

	// ヒットズーム開始
	m_hitZoomTime = 0.0f;

	// 通常カメラのZ座標を保存
	m_hitStartZ = m_pos.z;
}

bool MainCamera::IsHitStopping()
{
	const float hitStopTime = 0.2f;//フルーツの停止時間
	return m_hitZoomTime >= 0.0f && m_hitZoomTime < hitStopTime;
}

void MainCamera::UpdateStartCamera(DirectX::XMFLOAT3 fruitPos)
{
	if (m_isStartCameraFinished)return;
	
	// 切り替え開始・終了の高さ
	const float startY = 9.0f;
	const float endY = 4.0f;

	// 通常カメラの基準位置
	DirectX::XMFLOAT3 normalPos = m_normalPos;
	DirectX::XMFLOAT3 normalLook = m_normalLook;

	// 現在のプレイヤー追従X座標を反映
	normalPos.x = m_pos.x;
	normalLook.x = m_look.x;

	// フルーツ中心との差分
	DirectX::XMFLOAT3 offset =
	{
		fruitPos.x - normalLook.x,
		fruitPos.y - normalLook.y,
		fruitPos.z - normalLook.z
	};

	// 進行割合
	float t = (startY - fruitPos.y) / (startY - endY);

	if (t < 0.0f)t = 0.0f;
	if (t > 1.0f)t = 1.0f;

	// SmoothStep
	float smoothT = t * t * (3.0f - 2.0f * t);

	// カメラ位置
	m_pos.x = normalPos.x + offset.x * (1.0f - smoothT);
	m_pos.y = normalPos.y + offset.y * (1.0f - smoothT);
	m_pos.z = normalPos.z + offset.z * (1.0f - smoothT);

	// 注視点
	m_look.x = normalLook.x + offset.x * (1.0f - smoothT);
	m_look.y = normalLook.y + offset.y * (1.0f - smoothT);
	m_look.z = normalLook.z + offset.z * (1.0f - smoothT);

	if (t >= 1.0f)
	{
		// 通常カメラへ完全に戻す
		m_pos = normalPos;
		m_look = normalLook;

		m_isStartCameraFinished = true;
	}
}




