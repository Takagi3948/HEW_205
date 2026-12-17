#pragma once

#include "Camera.h"
#include "Input.h"


// クラス
class MainCamera : public Camera
{
private:
	//CLeftPlayer* m_pLeftPlayer;
	float m_radXZ;
	float m_radY;
	float m_radius;
	bool m_isZooming;//ズーム中華
	bool m_isZoomFnished;//ズーム完了か
	float m_zoomTime;//経過時間
	float m_zoomDuration;//ズーム時間
	float m_hitZoomTime;//ヒットストップ経過時間
	float m_hitStartZ;//通常時のカメラZ座標
	bool m_isStartCameraFinished;// スタートカメラの切り替えが完了したか

	DirectX::XMFLOAT3 m_startPos;// ズーム開始時のカメラ位置
	DirectX::XMFLOAT3 m_startLook;// ズーム開始時の注視点
	DirectX::XMFLOAT3 m_targetPos;// ズーム終了時のカメラ位置
	DirectX::XMFLOAT3 m_targetLook;// フルーツの中心
	DirectX::XMFLOAT3 m_normalPos;// 通常カメラの基準位置
	DirectX::XMFLOAT3 m_normalLook;	// 通常カメラの基準注視点
public:
	MainCamera();
	~MainCamera();

	// 更新
	void Update() final;
	void SetPos(DirectX::XMFLOAT4 Pos);

	// ズーム開始
	void StartZoom(DirectX::XMFLOAT3 fruitPos, float fruitRadius);
	void ZoomFruit();
	// ズーム状態取得
	bool IsZooming();
	bool IsZoomFinished();

	// 通常カメラに戻す
	void ResetZoom();

	//障害物ズーム開始
	void StarHitZoom();
	//フルーツのヒットストップ中か
	bool IsHitStopping();
	// スタート演出用カメラ
	void UpdateStartCamera(DirectX::XMFLOAT3 fruitPos);
};