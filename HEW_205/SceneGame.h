#ifndef __SCENE_GAME_H__
#define __SCENE_GAME_H__

//ーーーーーーーーーー
// 　　ゲーム画面
//ーーーーーーーーーー

#include "Goal.h"
#include "Scene.h"
#include "Camera.h"
#include "Model.h"
#include "PlayerManager.h"
#include "Stand.h"
#include "Fruit.h"
#include "StageManager.h"
#include "Breeze.h"
#include"Checkpoint.h"
#include "SceneManager.h"
#include"Minimap.h"
#include "BackGround.h"
#include "Sound.h"
#include"MainCamera.h"
#include "StageObjectManager.h"
#include "Speed.h"
#include "Fade.h"
#include "DeathFade.h"
#include "GameStartUI.h"
#include "ResultUI.h"

class SceneGame : public Scene
{
public:
	SceneGame();
	~SceneGame();
	void Update() final;
	void Draw() final;
	void ModelDraw(Model* model,float posX, float posY, float posZ, float sizeX, float sizeY, float sizeZ);
	void R_IsHitGround();
	void L_IsHitGround();
	void R_IsHitSideGround();
	void L_IsHitSideGround();
	void FruitIsHitGround();
	void FruitIsHitEnemy();
	bool UpdateDeathZoom();// 死亡時のズーム処理
	
	//チェックポイント（もしくは初期位置）に戻す
	void ReturnPoint();
	// ゲームの初期化を1段階進める
	void LoadStep();
	// すべての初期化が完了したか
	bool IsLoadFinished() const;

private:
	Goal* m_pGoal; //ゴールオブジェクト
	MainCamera* m_pCamera; //継承元のカメラクラスのみ
	Model* m_pModel;
	CPlayerManager* m_pPlayerManager;
	CStand* m_pStand;
	CFruit* m_pFruit;
	CStageManager* m_pStageManager;
	Breeze* m_pBreeze;
	Checkpoint* m_pCheckpoint;
	Minimap* m_pMinimap;
	BackGround* m_pBackGround;
	CStageObjectManager* m_pStageObjectManager;
	Speed* m_pSpeed;
	bool m_isDeathStopStarted; //デスストップ中の処理の停止フラグ
	bool m_isRespawnFadeIn;  //復帰後のフェードイン中かチェック
	Fade* m_pFade;

	XAUDIO2_BUFFER* m_pBGM;	
	IXAudio2SourceVoice* m_pBGMVoice;
	bool m_isGameOver; // ゲームオーバー状態
	GameStartUI* m_pGameStartUI;
	ResultUI* m_pResultUI;
	bool m_isResultFade; //リザルト後のフェードの開始
	int m_loadStep;// 現在の初期化段階
	bool m_isLoadFinished;// 初期化完了フラグ
};

#endif // __SCENE_GAME_H__