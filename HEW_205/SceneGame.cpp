#include "SceneGame.h"
#include "Geometory.h"
#include "MainCamera.h"
#include "ShaderList.h"

// 死亡時に画面を黒くする時間
const float DEATH_FADE_OUT_TIME = 1.0f;

// 復帰後に画面を元に戻す時間
const float DEATH_FADE_IN_TIME = 0.2f;

SceneGame::SceneGame()
	:m_pGoal(nullptr)
	, m_pCamera(nullptr)
	, m_pModel(nullptr)
	, m_pPlayerManager(nullptr)
	, m_pStand(nullptr)
	, m_pFruit(nullptr)
	, m_pStageManager(nullptr)
	, m_pBreeze(nullptr)
	, m_pCheckpoint(nullptr)
	, m_pMinimap(nullptr)
	, m_pBackGround(nullptr)
	, m_pStageObjectManager(nullptr)
	, m_pSpeed(nullptr)
	, m_pBGM(nullptr)
	, m_pBGMVoice(nullptr)
	, m_isGameOver(false)
	, m_isDeathStopStarted(false)
	, m_isRespawnFadeIn(false)
	, m_pFade(nullptr)
	, m_pGameStartUI(nullptr)
	, m_pResultUI(nullptr)
	, m_isResultFade(false)
	, m_loadStep(0)
	, m_isLoadFinished(false)
{
	//m_pFade = new DeathFade(); //死んだ時用フェード
	//
	//m_pFade->SetFade(1.0f, true);
	//
	//m_pSpeed = new Speed();
	//
	////ステージマネージャー（ここに面、ステージを入れる）
	//m_pStageManager = new CStageManager(2, 1);
	//m_pStageManager->SetSpeed(m_pSpeed);
	//
	////m_pCamera = new CameraDebug(); //継承されたDebugのクラスを入れる
	//
	//m_pCamera = new MainCamera();
	//
	//m_pModel = new Model();
	//
	//m_pPlayerManager = new CPlayerManager();
	//m_pPlayerManager->SetSpeed(m_pSpeed);
	//
	//m_pStand = new CStand();
	//
	//m_pBackGround = new BackGround();
	//
	//m_pFruit = new CFruit();
	//m_pFruit->SetCamera(m_pCamera);
	//m_pFruit->SetStand(m_pStand);
	//m_pFruit->SetSpeed(m_pSpeed);
	//
	//m_pBreeze = new Breeze();
	//m_pBreeze->SetFruit(m_pFruit);
	//
	//m_pCheckpoint = new Checkpoint();
	//m_pCheckpoint->SetPos(m_pStageManager->GetCheckPointPos());
	//m_pCheckpoint->SetSpeed(m_pSpeed);
	//m_pCheckpoint->SetCamera(m_pCamera);
	//
	//m_pGoal = new Goal;
	//m_pGoal->SetPos(m_pStageManager->GetGoalPos());
	//m_pGoal->SetCamera(m_pCamera);
	//m_pGoal->SetSpeed(m_pSpeed);
	//
	////ステージオブジェクトマネージャー（ここに面、ステージを入れる）
	//m_pStageObjectManager = new CStageObjectManager(2, 1);
	//m_pStageObjectManager->SetCamera(m_pCamera);
	//
	//m_pMinimap = new Minimap(m_pPlayerManager, m_pGoal);
	//
	//m_pBGM = LoadSound("Sound/BGM/sceneGame_BGM.mp3", true);
	//if (m_pBGM != nullptr)
	//{
	//	m_pBGMVoice = PlaySound(m_pBGM);
	//	m_pBGMVoice->SetVolume(0.05f);
	//}
	//m_pResultUI = new ResultUI(m_pFruit, m_pPlayerManager, m_pCamera, m_pSpeed);
	//m_pGameStartUI = new GameStartUI(m_pFruit, m_pPlayerManager, m_pCamera);
	//m_pCamera->SetPos(m_pPlayerManager->GetPos());
}
// ロード画面を表示しながらゲームデータを
// 読み込むため、ゲーム開始前の生成・読み込み・初期設定(new・Set・データ読み込みなど)
// はLoadStep()に追加し分割しています
// 新しくnewする場合LoadStep()のswitch文に生成処理を追加する
//    ※既存のcaseに追加しても、新しいcaseを作ってもOK
// 
//例：case14　m_○○ = new ○○();
SceneGame::~SceneGame()
{
	if (m_pGameStartUI)
	{
		delete m_pGameStartUI;
		m_pGameStartUI = nullptr;
	}
	if (m_pBGMVoice)
	{
		m_pBGMVoice->Stop();
		m_pBGMVoice->DestroyVoice();
		m_pBGMVoice = nullptr;
	}
	if (m_pMinimap)
	{
		delete m_pMinimap;
		m_pMinimap = nullptr;
	}
	if (m_pCheckpoint)
	{
		delete m_pCheckpoint;
		m_pCheckpoint = nullptr;
	}
	if (m_pGoal)
	{
		delete m_pGoal;
		m_pGoal = nullptr;
	}
	if (m_pCamera)
	{
		delete m_pCamera;
		m_pCamera = nullptr;
	}
	if (m_pModel)
	{
		delete m_pModel;
		m_pModel = nullptr;
	}
	if (m_pPlayerManager)
	{
		delete m_pPlayerManager;
		m_pPlayerManager = nullptr;
	}
	if (m_pStand)
	{
		delete m_pStand;
		m_pStand = nullptr;
	}
	if (m_pFruit)
	{
		delete m_pFruit;
		m_pFruit = nullptr;
	}
	if (m_pStageManager)
	{
		delete m_pStageManager;
		m_pStageManager = nullptr;
	}
	if (m_pBreeze)
	{
		delete m_pBreeze;
		m_pBreeze = nullptr;
	}
	if (m_pSpeed)
	{
		delete m_pSpeed;
		m_pSpeed = nullptr;
	}

	if (m_pBackGround)
	{
		delete m_pBackGround;
		m_pBackGround = nullptr;
	}
	if (m_pStageObjectManager)
	{
		delete m_pStageObjectManager;
		m_pStageObjectManager = nullptr;
	}
	if (m_pFade)
	{
		delete m_pFade;
		m_pFade = nullptr;
	}
	if (m_pResultUI)
	{
		delete m_pResultUI;
		m_pResultUI = nullptr;
	}
}
void SceneGame::LoadStep()
{
	// 初期化が終わっている場合
	if (m_isLoadFinished)return;

	// 現在の初期化段階に応じて処理する
	switch (m_loadStep)
	{
	case 0:
		// 死亡時のフェード
		m_pFade = new DeathFade();
		m_pFade->SetFade(1.0f, true);

		// ゲーム速度管理
		m_pSpeed = new Speed();
		break;

	case 1:
		// ステージデータの読み込み
		m_pStageManager = new CStageManager(2, 1);
		m_pStageManager->SetSpeed(m_pSpeed);
		break;

	case 2:
		// カメラ
		m_pCamera = new MainCamera();
		// モデル
		m_pModel = new Model();
		break;

	case 3:
		// プレイヤー
		m_pPlayerManager = new CPlayerManager();
		m_pPlayerManager->SetSpeed(m_pSpeed);
		break;

	case 4:
		// 台
		m_pStand = new CStand();

		// 背景
		m_pBackGround = new BackGround();
		break;

	case 5:
		// フルーツ
		m_pFruit = new CFruit();

		m_pFruit->SetCamera(m_pCamera);
		m_pFruit->SetStand(m_pStand);
		m_pFruit->SetSpeed(m_pSpeed);
		break;

	case 6:
		// 風
		m_pBreeze = new Breeze();
		m_pBreeze->SetFruit(m_pFruit);
		break;

	case 7:
		// チェックポイント
		m_pCheckpoint = new Checkpoint();

		m_pCheckpoint->SetPos(m_pStageManager->GetCheckPointPos());
		m_pCheckpoint->SetSpeed(m_pSpeed);
		m_pCheckpoint->SetCamera(m_pCamera);
		break;

	case 8:
		// ゴール
		m_pGoal = new Goal();

		m_pGoal->SetPos(m_pStageManager->GetGoalPos());

		m_pGoal->SetCamera(m_pCamera);
		m_pGoal->SetSpeed(m_pSpeed);
		break;

	case 9:
		// ステージ背景オブジェクト
		m_pStageObjectManager = new CStageObjectManager(2, 1);

		m_pStageObjectManager->SetCamera(m_pCamera);
		break;

	case 10:
		// ミニマップ
		m_pMinimap = new Minimap(m_pPlayerManager, m_pGoal);
		break;

	case 11:
		// BGM
		m_pBGM = LoadSound("Sound/BGM/sceneGame_BGM.mp3", true);

		if (m_pBGM != nullptr)
		{
			m_pBGMVoice = PlaySound(m_pBGM);

			if (m_pBGMVoice != nullptr)
			{
				m_pBGMVoice->SetVolume(0.05f);
			}
		}
		break;

	case 12:
		// リザルト演出
		m_pResultUI =
			new ResultUI(m_pFruit, m_pPlayerManager, m_pCamera, m_pSpeed);
		break;

	case 13:
		// START演出
		m_pGameStartUI = new GameStartUI(m_pFruit, m_pPlayerManager, m_pCamera);

		// 初期カメラ位置
		m_pCamera->SetPos(m_pPlayerManager->GetPos());
		break;

	default:
		// すべての初期化が完了
		m_isLoadFinished = true;
		return;
	}

	// 次の初期化段階へ
	++m_loadStep;
}

bool SceneGame::IsLoadFinished() const
{
	return m_isLoadFinished;
}

void SceneGame::Update()
{
	// フェード更新
	m_pFade->Update();

	//吸収が終わってから表示
	if (m_pGoal->IsFinished())
		m_pResultUI->Update();

	if (m_pResultUI->IsResultFadeStart())
	{
		if (!m_isResultFade)
		{
			m_pFade->SetFade(DEATH_FADE_OUT_TIME, false);
			m_pFade->Start(false);
			m_isResultFade = true;
		}
		if (m_pFade->IsFinish())
		{
			RequestSceneChange(SCENE_LOADING);
		}
		return;
	}

	// ゲーム開始待機
	if (m_pGameStartUI->IsWaiting())
	{
		m_pGameStartUI->Update();
		// Enterが押されるまでは通常更新を停止
		// フルーツ中心のカメラ
		m_pCamera->SetPos(m_pPlayerManager->GetPos());
		m_pCamera->UpdateStartCamera(m_pFruit->GetPos());
		return;
	}

	m_pSpeed->Update();

	//フェードイン中速度を0に固定
	if (m_pFade->IsFadeIn() && !m_pFade->IsFinish())
		m_pSpeed->AllStop();

	// 死亡ズームとゴール吸収中はフルーツの通常更新を停止
	if (!UpdateDeathZoom() && !m_pGoal->IsAbsorbing() && !m_pGoal->IsFinished())
	{
		m_pFruit->Update();
	}


	m_pFruit->ResetRespown();//こちらを先に呼び出し、地面接触をリセットする。

	m_pStageManager->Update();

	m_pGoal->Update(m_pFruit);

	m_pPlayerManager->Update();
	m_pPlayerManager->Reset();

	//プレイヤーと地面の当たり判定
	//長すぎるので別の関数へ左遷
	R_IsHitGround();
	L_IsHitGround();
	R_IsHitSideGround();
	L_IsHitSideGround();

	// ゴール吸収中・吸収完了後は障害物判定を停止
	if (!m_pGoal->IsAbsorbing() && !m_pGoal->IsFinished())
		FruitIsHitEnemy();
	// プレイヤーとチェックポイントの接触判定
	m_pCheckpoint->CheckPlayerCollision(m_pPlayerManager->GetPos());
	// ゴール吸収中・吸収完了後は地面判定を行わない
	if (!m_pGoal->IsAbsorbing() && !m_pGoal->IsFinished())
		FruitIsHitGround();

	m_pCamera->SetPos(m_pPlayerManager->GetPos());
	m_pCamera->Update();
	m_pCamera->UpdateStartCamera(m_pFruit->GetPos());// スタート演出中のカメラ切り替え

	m_pStand->SetPos(m_pPlayerManager->GetPos());
	m_pStand->Update();

	//一旦風を消す
	//m_pBreeze->Update();
	m_pGameStartUI->Update();// START画像の位置更新

	m_pCheckpoint->Update();
	m_pMinimap->Update();
	m_pStageObjectManager->Update();

}

void SceneGame::Draw()
{
	//背景を表示するためだけの有効化
	SetDepthTest(DEPTH_DISABLE);
	m_pBackGround->Draw();

	//深度テストの有効化
	SetDepthTest(DEPTH_ENABLE);

	Geometory::SetView(m_pCamera->GetViewMatrix());
	Geometory::SetProjection(m_pCamera->GetProjectionMatrix());
	ShaderList::SetView(m_pCamera->GetViewMatrix());
	ShaderList::SetProjection(m_pCamera->GetProjectionMatrix());
	ShaderList::SetCameraPos(m_pCamera->GetPos());
	//フォグの設定
	ShaderList::SetFog(DirectX::XMFLOAT4(0.25f, 0.50f, 0.80f, 1.0f), 2.0f, 40.0f);

	m_pStageObjectManager->Draw();
	m_pStageManager->Draw();
	//Geometory::DrawBox();
	m_pGoal->Draw();
	m_pPlayerManager->Draw();
	m_pStand->Draw();

	m_pFruit->Draw();
	m_pCheckpoint->Draw();

	// 深度テストを無効化
	SetDepthTest(DEPTH_DISABLE);
	m_pMinimap->Draw();// ミニマップ
	m_pGameStartUI->Draw();// START演出

	//吸収が終わってから表示
	if (m_pGoal->IsFinished())
		m_pResultUI->Draw();

	SetDepthTest(DEPTH_ENABLE);

	// フェードは最後に描画する
	m_pFade->Draw();
	//SetDepthTest(DEPTH_ENABLE);
}



void SceneGame::ModelDraw(Model* model, float posX, float posY, float posZ, float sizeX, float sizeY, float sizeZ)
{
	if (model)
	{

		//モデルを表示するためのワールド行列を変換
		DirectX::XMFLOAT4X4 fWorld;

		DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(posX, posY, posZ);
		DirectX::XMMATRIX S = DirectX::XMMatrixScaling(sizeX, sizeY, sizeZ);
		DirectX::XMMATRIX world = S * T;

		world = DirectX::XMMatrixTranspose(world);
		DirectX::XMStoreFloat4x4(&fWorld, world);


		//シェーダーに必要なデータを設定
		ShaderList::SetWorld(fWorld);
		ShaderList::SetView(m_pCamera->GetViewMatrix());
		ShaderList::SetProjection(m_pCamera->GetProjectionMatrix());

		// モデルに使用する各種シェーダーを設定
		model->SetVertexShader(ShaderList::GetVS(ShaderList::VS_WORLD));
		model->SetPixelShader(ShaderList::GetPS(ShaderList::PS_LAMBERT));

		// メッシュ別にモデルを表示
		for (int i = 0; i < model->GetMeshNum(); ++i) {

			// モデルのメッシュを取得
			const Model::Mesh* mesh = model->GetMesh(i);

			// メッシュに割り当てられているマテリアルを取得
			Model::Material material = *model->GetMaterial(mesh->materialID);


			// シェーダーへマテリアルを設定
			ShaderList::SetMaterial(material);

			// モデルの描画(内部的に一括で行っていた描画処理を、メッシュごとの描画処理に変更)
			model->Draw(i);
		}
	}
	else
	{
		return;
	}
}


//右PlayerとGroundの当たり判定
void SceneGame::R_IsHitGround()
{
	int groundCount = m_pStageManager->GetGroundCount();

	for (int g = 0; g < groundCount; g++)
	{
		Collision::Info groundCollision = m_pStageManager->GetGroundCollision(g);

		Collision::Result Rightresult = Collision::Hit(m_pPlayerManager->RightGetCollision(), groundCollision);

		//判定
		if (Rightresult.isHit)
		{
			//  点の情報
			Collision::Point point;
			point.pos = Rightresult.point; //  平面と線分の交点を設定
			//---  斜面の情報（四角形ではなく、三角形に分割）
			Collision::Triangle* triangle = m_pStageManager->GetGroundTriangle(g);

			if (!triangle) continue;

			for (int i = 0; i < 2; ++i) {
				Rightresult = Collision::Hit(point, triangle[i]);
				if (Rightresult.isHit) {
					m_pPlayerManager->RightOnCollision(Rightresult);
					break;
				}
			}
		}
	}



}

//左PlayerとGroundの当たり判定
void SceneGame::L_IsHitGround()
{
	int groundCount = m_pStageManager->GetGroundCount();

	for (int g = 0; g < groundCount; g++)
	{
		Collision::Info groundCollision = m_pStageManager->GetGroundCollision(g);

		Collision::Result Leftresult = Collision::Hit(m_pPlayerManager->LeftGetCollision(), groundCollision);

		//判定
		if (Leftresult.isHit)
		{
			//  点の情報
			Collision::Point point;
			point.pos = Leftresult.point; //  平面と線分の交点を設定
			//---  斜面の情報（四角形ではなく、三角形に分割）
			Collision::Triangle* triangle = m_pStageManager->GetGroundTriangle(g);

			if (!triangle) continue;

			//地面に当たってるか判定を取る
			for (int i = 0; i < 2; ++i) {
				Leftresult = Collision::Hit(point, triangle[i]);
				if (Leftresult.isHit) {
					m_pPlayerManager->LeftOnCollision(Leftresult);
					break;
				}

			}
		}
	}
}

//右プレイヤーと地面（横）の当たり判定
void SceneGame::R_IsHitSideGround()
{
	int groundCount = m_pStageManager->GetGroundCount();

	for (int g = 0; g < groundCount; g++)
	{
		// 左右2つの側面平面
		Collision::Info* groundCollision =
			m_pStageManager->GetGroundSideCollision(g);

		// 左右4つの三角形
		Collision::Triangle* triangle =
			m_pStageManager->GetGroundSideTriangle(g);

		if (!groundCollision || !triangle) continue;

		// プレイヤーの横方向の線分
		Collision::Info playerCollision =
			m_pPlayerManager->RightGetSideCollision();

		// 左右の側面を調べる
		for (int side = 0; side < 2; side++)
		{
			Collision::Result result =
				Collision::Hit(playerCollision, groundCollision[side]);

			if (!result.isHit) continue;

			Collision::Point point;
			point.pos = result.point;

			// side 0なら三角形0,1
			// side 1なら三角形2,3
			for (int i = 0; i < 2; i++)
			{
				int triangleIndex = side * 2 + i;

				Collision::Result triangleResult =
					Collision::Hit(point, triangle[triangleIndex]);

				if (triangleResult.isHit)
				{
					m_pPlayerManager->RightOnSideCollision(
						triangleResult, side);

					break;
				}
			}
		}
	}
}

//左プレイヤーと地面（横）の当たり判定
void SceneGame::L_IsHitSideGround()
{
	int groundCount = m_pStageManager->GetGroundCount();

	for (int g = 0; g < groundCount; g++)
	{
		// 左右2つの側面平面
		Collision::Info* groundCollision =
			m_pStageManager->GetGroundSideCollision(g);

		// 左右4つの三角形
		Collision::Triangle* triangle =
			m_pStageManager->GetGroundSideTriangle(g);

		if (!groundCollision || !triangle) continue;

		// プレイヤーの横方向の線分
		Collision::Info playerCollision =
			m_pPlayerManager->LeftGetSideCollision();

		// 左右の側面を調べる
		for (int side = 0; side < 2; side++)
		{
			Collision::Result result =
				Collision::Hit(playerCollision, groundCollision[side]);

			if (!result.isHit) continue;

			Collision::Point point;
			point.pos = result.point;

			// side 0なら三角形0,1
			// side 1なら三角形2,3
			for (int i = 0; i < 2; i++)
			{
				int triangleIndex = side * 2 + i;

				Collision::Result triangleResult =
					Collision::Hit(point, triangle[triangleIndex]);

				if (triangleResult.isHit)
				{
					m_pPlayerManager->LeftOnSideCollision(
						triangleResult, side);

					break;
				}
			}
		}
	}
}



void SceneGame::FruitIsHitGround()
{
	// ゲームオーバー後は地面判定を行わない
	if (m_isGameOver)return;
	int groundCount = m_pStageManager->GetGroundCount();

	for (int g = 0; g < groundCount; g++)
	{
		Collision::Info groundCollision = m_pStageManager->GetGroundCollision(g);

		Collision::Result result = Collision::Hit(m_pFruit->GetGroundCollision(), groundCollision);

		//判定
		if (result.isHit)
		{
			//  点の情報
			Collision::Point point;
			point.pos = result.point; //  平面と線分の交点を設定
			//---  斜面の情報（四角形ではなく、三角形に分割）
			Collision::Triangle* triangle = m_pStageManager->GetGroundTriangle(g);

			if (!triangle) continue;

			//地面に当たってるか判定を取る
			for (int i = 0; i < 2; ++i) {
				result = Collision::Hit(point, triangle[i]);
				if (result.isHit) {
					// フルーツの現在位置
					DirectX::XMFLOAT3 fruitPos = m_pFruit->GetPos();
					// フルーツの半径
					float fruitRadius = m_pFruit->GetRadius();
					// 死亡ズーム開始
					m_pCamera->StartZoom(fruitPos, fruitRadius);
					// 地面判定を終了
					return;
				}

			}
		}
	}
}

void SceneGame::FruitIsHitEnemy()
{
	//ヒットストップ中は障害物判定停止
	if (m_pCamera->IsHitStopping())return;

	int enemyCount = m_pStageManager->GetEnemyCount();

	for (int g = 0; g < enemyCount; g++)
	{
		Collision::Info enemyCollision = m_pStageManager->GetEnemyCollision(g);

		Collision::Result result = Collision::Hit(m_pFruit->GetEnemyCollision(), enemyCollision);

		//判定
		if (result.isHit)
		{
			if (m_pFruit->OnEnemyCollision(result, enemyCollision))
			{
				//５回当たって死んだ
				// フルーツの現在位置
				DirectX::XMFLOAT3 fruitPos = m_pFruit->GetPos();
				// フルーツの半径
				float fruitRadius = m_pFruit->GetRadius();
				// 死亡ズーム開始
				m_pCamera->StartZoom(fruitPos, fruitRadius);
			}
			//実際に反射した場合だけ演出
			if (m_pFruit->ConsumeEnemyHit())
			{
				m_pCamera->StarHitZoom();
				//同じフレームで障害物を処理しない
				break;
			}
		}
	}
}

bool SceneGame::UpdateDeathZoom()
{
	// ズームしていなければ通常更新
	if (!m_pCamera->IsZooming())
		return false;

	// ズームが完了していなければカメラを更新
	if (!m_pCamera->IsZoomFinished())
	{
		m_pCamera->Update();
		return true;
	}

	// ---------------------------------
	// デスストップ開始
	// ---------------------------------
	if (!m_isDeathStopStarted)
	{
		Collision::Result result = {};

		// 果物の死亡処理
		m_pFruit->OnGroundCollision(result);

		// 死亡時のフェードアウト開始
		m_pFade->SetFade(DEATH_FADE_OUT_TIME, false);
		m_pFade->Start(false);

		m_isDeathStopStarted = true;
	}

	// ---------------------------------
	// デスストップ中・フェードアウト中
	// ---------------------------------
	if (!m_isRespawnFadeIn)
	{
		// デスストップが終わっていない
		// または画面がまだ黒くなっていない
		if (m_pSpeed->IsDeathStop() || !m_pFade->IsFinish())
		{
			return true;
		}

		// ---------------------------------
		// チェックポイントに復帰
		// ---------------------------------

		// カメラのズームを解除
		m_pCamera->ResetZoom();

		// チェックポイントに戻す
		ReturnPoint();

		// カメラ位置を戻す
		m_pCamera->SetPos(m_pPlayerManager->GetPos());

		// フェードイン開始
		m_pFade->SetFade(DEATH_FADE_IN_TIME, true);
		m_pFade->Start(true);

		m_isRespawnFadeIn = true;

		return true;
	}

	// ---------------------------------
	// 復帰後のフェードイン
	// ---------------------------------
	if (!m_pFade->IsFinish())
	{
		return true;
	}

	// フェードイン終了
	m_isDeathStopStarted = false;
	m_isRespawnFadeIn = false;

	return true;
}

void SceneGame::ReturnPoint()
{

	// チェックポイントが有効なら復帰
	if (m_pCheckpoint->IsActive())
	{
		float* pos = m_pCheckpoint->GetCheckpoint();

		const float offsetX = 0.0f;

		m_pPlayerManager->CheckpointRespawn(pos[0] + offsetX, pos[1] - 0.5f, pos[2]);

		m_pFruit->CheckpointRespawn(pos[0] + offsetX, pos[1] + 3.5f, pos[2]);
	}
	else
	{
		// チェックポイントが無効ならゲームオーバー
		//初期位置に戻る
		m_pPlayerManager->CheckpointRespawn(0.0f, 0.65f, 0.0f);
		m_pFruit->CheckpointRespawn(0.0f, 6.0f, 0.0f);

		//m_isGameOver = true;
	}

}








