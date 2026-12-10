#include "Pause.h"
#include "Main.h"
#include "Game.h"
#include "Image_Button.h"
#include "Setting.h"
#include "Volume_Bar.h"
#include "Window.h"
#include "Load.h"
#include "Font.h"

//---------------------------------------------------------------------------------
// 外部参照
//---------------------------------------------------------------------------------
extern Window_Screen pause_window;		//ポーズ画面
extern Image_Botton  setting_botton;	//タイトルに戻るボタン
extern int		     scene_mode;		//シーン番号用変数
extern int			 next_scene;		//次のシーン

//---------------------------------------------------------------------------------
// グローバル変数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
// ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	bool one_process;//1回のみ処理する用の変数
}

//---------------------------------------------------------------------------------
// 関数
//---------------------------------------------------------------------------------
void Pause_Init()//初期化処理
{
	//設定画面の初期化処理
	pause_window.Init("Image/Window/window_w.png", SCREEN_W / 2.0f, SCREEN_H / 2.0f, 0.7f);

	//1回のみ処理する用の変数
	one_process = false;
}

void Pause_Update()//更新処理
{
	//音量設定用バーの更新処理
	Volume_Update();

	//ポーズウィンドウの更新処理
	pause_window.Update();

	//設定ボタンの更新処理
	setting_botton.Update();

	//ESCキーが押されたら
	if (PushHitKey(KEY_INPUT_ESCAPE))
	{
		//タイトルへ
		scene_mode = GAME;
	}

	//設定ボタンが押されたら
	if (setting_botton.Push_Mode())
	{
		//設定画面を閉じる
		pause_window.Close();

		//1回のみ処理するモードに変更
		one_process = true;
	}

	//ポーズウィンドウが閉じる状態かつ最小サイズになったら
	if (pause_window.Open_Mode() == false)
	{
		if (pause_window.Size_Mode() == false)
		{
			//処理するモードなら
			if (one_process)
			{
				//ゲームシーンの初期化
				Game_Scene_Reset();

				//タイトルへ
				next_scene = TITLE;
				transition_1.Move_On();

				//処理しないモードに変更
				one_process = false;
			}
		}
	}
}

void Pause_Render()//描画処理
{
	//ポーズウィンドウの描画
	pause_window.Render(150, 0, 0, 0);

	//ポーズウィンドウが最大サイズになったら描画する
	if (pause_window.Drwa_Mode())
	{
		//設定ボタンの描画処理
		setting_botton.Render();

		//設定の文字列描画
		int str_w_ = GetDrawStringWidthToHandle("ポーズ", -1, Font_Handle(0));//文字列の幅を取得
		//設定の文字列の描画
		DrawStringToHandle(pause_window.Pos_X() - (str_w_ / 2.0f), pause_window.Pos_Y() - 200.0f, "ポーズ", GetColor(255, 255, 255), Font_Handle(0));

		//BGMの文字列の描画
		DrawStringToHandle(pause_window.Pos_X() - 300.0f, pause_window.Pos_Y() - 65.0f, "BGM", GetColor(255, 255, 255), Font_Handle(0));
		//SEの文字列の描画
		DrawStringToHandle(pause_window.Pos_X() - 300.0f, pause_window.Pos_Y() + 20.0f, "SE", GetColor(255, 255, 255), Font_Handle(0));

		//音量設定用バーの描画
		Volume_Render();
	}
}

void Pause_Open()//ポーズ画面を開く処理
{
	//設定画面を開く
	pause_window.Open();
}

//---------------------------------------------------------------------------------
// メンバ関数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
// 値を代入するメンバ関数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
// 値を返すメンバ関数
//---------------------------------------------------------------------------------