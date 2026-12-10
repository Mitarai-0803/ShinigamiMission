#include "Font.h"
#include "Function.h"
#include "Game.h"
#include "Image.h"
#include "Image_Button.h"
#include "Main.h"
#include "Music.h"
#include "Setting.h"
#include "Str_Button.h"
#include "Window.h"
#include "Volume_Bar.h"
#include "Load.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern Image_Botton     setting_botton;					//設定ボタン
extern Str_Button	    tittle_button[TITLE_BUTTON_MAX];//ボタン
extern Window_Screen    setting_window;					//設定画面
extern const char*		button_text[TITLE_BUTTON_MAX];	//ボタン用文字列
extern int			    volume;							//BGM音量
extern int			    se_volume;						//SE音量
extern int			    scene_mode;						//シーン番号用変数

//---------------------------------------------------------------------------------
//	グローバル変数
//---------------------------------------------------------------------------------
//設定画面の四角
Float_Pos pos;
Float_Pos size;
//フレームカウント
int frame;
//フレームのカウントを始めるか
bool frame_mode;

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Setting_Init()//初期化処理
{
	//画像のボタンの初期設定
	setting_botton.Init("Image/Botton/title_botton.png", SCREEN_W / 2.0f - 140.0f, SCREEN_H / 2.0f + 120.0f);

	//設定画面の初期化処理
	setting_window.Init("Image/Window/window_w.png", SCREEN_W / 2.0f, SCREEN_H / 2.0f, 0.7f);

	//フレームカウントの初期設定
	frame = 0;
	//フレームのカウントを始めるか
	frame_mode = false;

	//音量設定用バーの初期化処理
	Volume_Init();
}

void Setting_Update()//更新処理
{
	//音量設定用バーの更新処理
	Volume_Update();

	//設定ウィンドウの更新処理
	setting_window.Update();

	//設定ボタンの更新処理
	setting_botton.Update();

	//設定ボタンが押されたら
	if (setting_botton.Push_Mode())
	{
		//設定画面を閉じる
		setting_window.Close();
	}

	//設定のウィンドウが閉じる状態かつ最小サイズになったら
	if (setting_window.Open_Mode() == false)
	{
		if (setting_window.Size_Mode() == false)
		{
			//タイトルへ
			scene_mode = TITLE;
		}
	}
}

void Setting_Render()//描画処理
{
	//設定ウィンドウの描画
	setting_window.Render(150, 0, 0, 0);

	//設定のウィンドウが最大サイズになったら描画する
	if (setting_window.Drwa_Mode())
	{
		//設定ボタンの描画処理
		setting_botton.Render();

		//設定の文字列描画
		int str_w_ = GetDrawStringWidthToHandle("設定", -1, Font_Handle(0));//文字列の幅を取得
		//設定の文字列の描画
		DrawStringToHandle(setting_window.Pos_X() - (str_w_ / 2.0f), setting_window.Pos_Y() - 200.0f, "設定", GetColor(255, 255, 255), Font_Handle(0));

		//BGMの文字列の描画
		DrawStringToHandle(setting_window.Pos_X() - 300.0f, setting_window.Pos_Y() - 65.0f, "BGM", GetColor(255, 255, 255), Font_Handle(0));
		//SEの文字列の描画
		DrawStringToHandle(setting_window.Pos_X() - 300.0f, setting_window.Pos_Y() + 20.0f, "SE", GetColor(255, 255, 255), Font_Handle(0));

		//音量設定用バーの描画
		Volume_Render();
	}
}
