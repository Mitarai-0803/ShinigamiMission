#include "Animation.h"
#include "Background.h"
#include "Boss.h"
#include "Boss_Ui.h"
#include "Credit.h"
#include "Debug.h"
#include "Enemy.h"
#include "Float2.h"
#include "Font.h"
#include "Function.h"
#include "Game.h"
#include "Gate.h"
#include "Hit.h"
#include "Item.h"
#include "Load.h"
#include "Load.h"
#include "Main.h"
#include "Music.h"
#include "Name.h"
#include "Pause.h"
#include "Player.h"
#include "Player_Attack.h"
#include "Ranking.h"
#include "Ranking_Data.h"
#include "Result.h"
#include "Setting.h"
#include "Struct.h"
#include "Title.h"
#include "Tutorial.h"
#include "UserInterface.h"
#include "BossStory.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern int        recast_time;		//無敵時間のリキャスト
extern Player     player;			//プレイヤー
extern Name       name_enter;		//名前の入力UIとボタン
extern Load       transition_1;		//シーンの変更
extern Gate		  gate;				//ゲート

//---------------------------------------------------------------------------------
//	グローバル変数
//---------------------------------------------------------------------------------
//カメラの座標を決める変数
float camera_x;			//カメラのX座標
float camera_y;			//カメラのY座標
int scene_mode;			//シーン用変数
int next_scene;			//次のシーン用変数
bool scene_stop_mode;	//シーンの処理をするかしないか

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	int str_w;			//文字列の幅用変数
	int frame_count;	//時間のカウント用変数
}

//---------------------------------------------------------------------------------
//	初期化処理
//---------------------------------------------------------------------------------
void GameInit()
{
	//タイトルから始める
	scene_mode = TITLE;
	//scene_mode = GAME;
	//scene_mode = TUTORIAL;
	//scene_mode = CREDIT;
	//scene_mode = RANKING;
	//scene_mode = RESULT;
	//scene_mode = ENTER_NAME;
	//scene_mode = BOSS;
	//scene_mode = BOSS_UI;
	//scene_mode = BOSS_STORY;
	//scene_mode = SETTING;

	//フォントハンドルの作成
	Font_Init();

	//アニメーションの初期化処理
	AnimationInit();

	//タイトルの初期化処理
	Title_Init();

	//アイテムの画像読み込み処理
	Item_Image_Load();

	//背景の画像の読み込み処理
	Bg_ImageLoad();

	//プレイヤーの画像読み込み処理
	Player_ImageLoad();

	//敵の画像読み込み処理
	Enemy_Image_Load();

	//プレイヤーの攻撃の画像の読み込み処理
	Player_Attack_Image_Load();

	//UIの画像読み込み処理
	Ui_Load_Idmage();

	//ゲートの画像の読み込み処理
	Gate_Image_Load();

	//ボスの画像の読み込み処理
	Boss_Image_Load();

	//ボスに挑むためのUIの画像の読み込み処理
	Boss_Ui_Image_Load();

	//リザルトの初期化処理
	ResultInit();

	//設定の初期化処理
	Setting_Init();

	//名前入力の初期化処理
	Neme_Init();

	//シーンの移管画面の初期化処理
	Load_Init();

	//遊び方の画像読み込み処理
	Tutorial_Image_Load();   

	//音楽の初期化処理
	Music_Init();

	//ランキングの初期化処理
	Ranking_Init();

	//クレジットの初期化処理
	Credit_Init();

	//ボスのストーリーの画像の読み込み処理
	Boss_Story_Load_Image();

	//ポーズ画面の初期化処理
	Pause_Init();

	//ゲームシーンの初期化関数
	Game_Scene_Reset();
}
//---------------------------------------------------------------------------------
//	更新処理
//---------------------------------------------------------------------------------
void GameUpdate()
{
	switch (scene_mode)
	{
	case TITLE:
		//タイトルの更新処理
		Title_Update();
		break;

	case GAME:
		//開始までのカウント用関数を使ってカウント
		Next_Scene_count();

		if (scene_stop_mode == true)
		{
			//端まで行ったらカメラを止める
			Camera_Stop();

			//プレイヤーの更新処理
			Player_Update();

			//敵の更新処理
			EnemyUpdate();

			//プレイヤーの攻撃の更新処理
			Player_Attack_Update();

			//UIの更新処理
			Ui_Update();

			//当たり判定
			HitUpdate();

			//ゲートの更新処理
			Gate_Update();

			//アイテムの更新処理
			Item_Update();

			//背景の更新処理
			Bg_Update();

			//ボスの更新処理
			Boss_Update();

			//ESCキーが押されたら
			if (PushHitKey(KEY_INPUT_ESCAPE))
			{
				//ポーズ画面を開く
				Pause_Open();
				//ポーズ画面に移動
				scene_mode = PAUSE;
			}
		}
		break;

	case TUTORIAL:
		//遊び方の更新処理
		Tutorial_Update();
		break;

	case CREDIT:
		//クレジットの更新処理
		Credit_Update();
		break;

	case RANKING:
		//ランキングの更新処理
		Ranking_Update();
		break;

	case RESULT:
		//リザルトの更新処理
		ResultUpdate();
		break;

	case ENTER_NAME:
		//名前入力の更新処理
		Neme_Update();
		break;

	case BOSS:
		//ボスの更新処理
		Boss_Update();		

		//プレイヤーの更新処理
		Player_Update();	

		//端まで行ったらカメラを止める
		Camera_Stop();		

		//プレイヤーの攻撃の更新処理
		Player_Attack_Update();	

		//UIの更新処理
		Ui_Update();	

		//背景の更新処理
		Bg_Update();

		//アイテムの更新処理
		Item_Update();		

		//当たり判定
		HitUpdate();
		break;

	case BOSS_UI:
		//ボスに挑むためのUIの更新処理
		Boss_Ui_Update();
		break;

	case BOSS_STORY:
		//背景の更新処理
		Bg_Update();

		//ボスのストーリーの更新処理
		Boss_Story_Update();
		break;

	case SETTING:
		//設定の更新処理
		Setting_Update();
		break;

	case PAUSE:
		//ポーズ画面の更新処理
		Pause_Update();
		break;
	}

	//ロード画面の更新処理
	Load_Update();

	//アニメーションの更新設定
	AnimationUpdate();

	//デバッグの更新処理
	DebugUpdate();

	//音楽の更新処理
	Music_Update();
}

//---------------------------------------------------------------------------------
//	描画処理
//---------------------------------------------------------------------------------
void GameRender()
{
	switch (scene_mode)
	{
	case TITLE:
		//タイトルの描画
		Title_Render();
		break;

	case GAME:
		//背景の描画処理
		Bg_Render();
		//ゲートの描画処理
		Gate_Render();
		//プレイヤーの攻撃の描画処理
		Player_Attack_Render();
		//敵の描画処理
		EnemyRender();
		//プレイヤーの描画処理
		Player_Render();
		//アイテムの描画
		Item_Render();

		//処理をしない状態なら
		if (scene_stop_mode == false)
		{
			//ゲートの描画処理
			Gate_Render();

			//ブレンドモードの変更
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, 180);
			//四角の描画
			DrawFillBox(0, (SCREEN_H / 2) - 100, SCREEN_W, (SCREEN_H / 2) + 100, GetColor(0, 0, 0));
			//ブレンドモードの変更を戻す
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			//フレームカウントが０になった
			if (frame_count / 60 != 0)
			{
				//文字の横幅の取得(高さはフォントサイズ)
				str_w = GetDrawStringWidthToHandle("0", -1, Font_Handle(0));
				//文字の描画
				DrawFormatStringToHandle((SCREEN_W / 2) - (str_w / 2), (SCREEN_H / 2) - (70 / 2), GetColor(255, 255, 255), Font_Handle(0), "%d", frame_count / 60);
			}
			else//フレームカウントが０になっていない
			{
				//文字の横幅の取得(高さはフォントサイズ)
				str_w = GetDrawStringWidthToHandle("スタート!", -1, Font_Handle(0));
				//文字の描画
				DrawStringToHandle((SCREEN_W / 2) - (str_w / 2), (SCREEN_H / 2) - (70 / 2), "スタート!", GetColor(255, 255, 255), Font_Handle(0));
			}
		}
		
		//UIの描画処理
		Ui_Render();
		break;

	case TUTORIAL:
		//遊び方の描画処理
		Tutorial_Render();
		break;

	case CREDIT:
		//クレジットの描画処理
		Credit_Render();
		break;

	case RANKING:
		//ランキングの描画処理
		Ranking_Render();
		break;

	case RESULT:
		//リザルトの描画処理
		ResultRender();
		break;

	case ENTER_NAME:
		//名前入力の更新処理
		Neme_Render();
		break;

	case BOSS:
		//背景の描画処理
		Bg_Render();
		//プレイヤーの攻撃の描画処理
		Player_Attack_Render();
		//プレイヤーの描画処理
		Player_Render();
		//ボスの描画処理
		Boss_Render();
		//アイテムの描画
		Item_Render();
		//UIの描画処理
		Ui_Render();
		break;

	case BOSS_UI:
		//背景の描画処理
		Bg_Render();
		//ゲートの描画処理
		Gate_Render();
		//敵の描画処理
		EnemyRender();
		//プレイヤーの描画処理
		Player_Render();
		//アイテムの描画
		Item_Render();
		//UIの描画処理
		Ui_Render();
		//ボスに挑むためのUIの描画処理
		Boss_Ui_Render();
		break;

	case BOSS_STORY:
		//背景の描画処理
		Bg_Render();
		//ボスのストーリーの描画処理
		Boss_Story_Render();
		break;

	case SETTING:
		//タイトルの描画
		Title_Render();
		//設定の描画
		Setting_Render();
		break;

	case PAUSE:
		//背景の描画処理
		Bg_Render();
		//ゲートの描画処理
		Gate_Render();
		//敵の描画処理
		EnemyRender();
		//プレイヤーの描画処理
		Player_Render();
		//アイテムの描画
		Item_Render();
		//ボスに挑むためのUIの描画処理
		Boss_Ui_Render();
		//UIの描画処理
		Ui_Render();
		//ポーズ画面の描画処理
		Pause_Render();
		break;
	}

	//アニメーションの描画処理
	AnimationRender();

	//ロード画面の描画
	Load_Render();

	//デバッグの描画処理
	DebugRender();
}
//---------------------------------------------------------------------------------
//	終了処理
//---------------------------------------------------------------------------------
void GameExit()
{
	//プレイヤーの終了処理
	Player_Exit();

	//プレイヤーの攻撃の終了処理処理
	Player_Attack_Exit();

	//タイトルの終了処理
	Title_Exit();

	//UIの終了処理
	Ui_Exit();

	//背景の終了処理
	Bg_Exit();

	//アイテムの終了処理
	Item_Exit();

	//敵の終了処理
	EnemyExit();

	//フォントハンドルの削除
	Font_Exit();

	//アニメーションの終了処理
	AnimationExit();

	//ボスの終了処理
	Boss_Exit();

	//ボスのストーリーの終了処理
	Boss_Story_Exit();
}
//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
//端まで行ったらカメラを止める
void Camera_Stop()
{
	//背景の端じゃなければカメラを動かす
	if (player.Pos_X() > SCREEN_W / 2.0f && player.Pos_X() < Bg_W() - (SCREEN_W / 2.0f))//横
	{
		camera_x = SCREEN_W / 2.0f - player.Pos_X();//カメラを動かす
	}

	if (player.Pos_Y() > SCREEN_H / 2.0f && player.Pos_Y() < Bg_H() - (SCREEN_H / 2.0f))//縦
	{
		camera_y = SCREEN_H / 2.0f - player.Pos_Y();//カメラを動かす
	}
}

//開始までのカウント用関数
void Next_Scene_count()
{
	//フレームカウントを減らす
	frame_count--;

	//フレーム数のカウントが0以下になったら
	if (frame_count <= 0)
	{
		//処理をする
		scene_stop_mode = true;
	}
}

//ゲームシーンの初期化関数
void Game_Scene_Reset()
{
	//処理をしないところから始める
	scene_stop_mode = false;

	//4秒からカウントを始める
	frame_count = 60 * 4;

	//当たり判定の初期化処理
	HitInit();

	//アイテムの初期化処理
	Item_Init();

	//背景の初期化処理
	Bg_Init();

	//プレイヤーの初期化処理
	Player_Init();

	//敵の初期化処理
	EnemyInit();

	//プレイヤーの攻撃の初期化処理
	Player_Attack_Init();

	//カメラ座標の設定
	Camera_Stop();

	//UIの初期化処理
	Ui_Init();

	//遊び方の初期化処理
	Tutorial_Init();

	//ゲートの初期化処理
	Gate_Init();

	//入力文字列の初期化処理
	Neme_Clean_String();

	//ボスの初期化処理
	Boss_Init();

	//ボスに挑むためのUIの初期化処理
	Boss_Ui_Init();

	//ボスのストーリーの初期化
	Boss_Story_Init();
}
