#include "Animation.h"
#include "Click_Effect.h"
#include "Font.h"
#include "Function.h"
#include "Game.h"
#include "Image.h"
#include "Image_Button.h"
#include "Item.h"
#include "Load.h"
#include "Main.h"
#include "Music.h"
#include "Random.h"
#include "Setting.h"
#include "Str_Button.h"
#include "Struct.h"
#include "Title.h"
#include "Window.h"
#include "Tutorial.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern int			 next_scene;					  //シーンモード
extern int			 scene_mode;					  //次のシーン
extern int			 font_handle[FONT_MAX];			  //フォント
extern Image		 reaper;						  //死神
extern Image		 title_reaper;					  //タイトルの死神
extern Str_Button	 title_button[TITLE_BUTTON_MAX]; //ボタン
extern Image_Botton  title_setting_botton;			  //タイトルの設定ボタン
extern Window_Screen setting_window;				  //設定画面

//---------------------------------------------------------------------------------
//	グローバル変数
//---------------------------------------------------------------------------------
// ボタン用の文字列を格納する配列
const char* button_text[TITLE_BUTTON_MAX] =
{
	"はじめる",
	"遊び方",
	"クレジット",
	"ランキング"
};

Image_Property_F title_logo;//タイトルロゴ

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	//マウス座標
	Float_Pos mouse;

	//タイトルの死神を上下させる用変数
	float center_pos_y;
	float move_rot;

	//フレーム数
	int frame_count;
}

//---------------------------------------------------------------------------------
//	初期化処理
//---------------------------------------------------------------------------------
void Title_Init()
{
	//画像の初期化
	Image_Init();

	//タイトルロゴの初期設定
	title_logo.image = LoadGraph("Image/Ui/title_logo.png");
	title_logo.pos.x = 70;
	title_logo.pos.y = 50;
	GetGraphSize(title_logo.image, &title_logo.w, &title_logo.h);//タイトルロゴの画像の幅の取得

	//ボタンの初期化
	for (int i = 0; i < TITLE_BUTTON_MAX; i++)
	{
		title_button[i].Init(button_text[i], 80, (title_logo.h + 40) + (i * 90), Font_Handle(0));
	}

	//設定ボタンの初期化設定
	title_setting_botton.Init("Image/Botton/setting_botton.png", SCREEN_W - 90, SCREEN_H - 90);

	//タイトルの死神を上下させる用変数
	center_pos_y = 350.0f;
	move_rot = 0.0f;

	//フレーム数
	frame_count = 0;
}

//---------------------------------------------------------------------------------
//	更新処理
//---------------------------------------------------------------------------------
void Title_Update()
{
	//死神を上下させる処理
	//角度を足していく
	move_rot += 1.0f;
	//上下に揺らす処理
	title_reaper.Set_Pos(
		(SCREEN_W / 2) + 300 + 10.0f * cosf(TO_RADIAN(move_rot)),
		center_pos_y + 30.0f * sinf(TO_RADIAN(move_rot)));

	//ボタンの更新処理
	for (int i = 0; i < TITLE_BUTTON_MAX; i++)
	{
		title_button[i].Update();

		//クリックされたら
		if (title_button[i].Click_Mode())
		{
			//ボタンクリックSEを流す
			botton_se.Se_Play(false, true);

			//遊び方の初期化処理
			Tutorial_Init();

			//シーンの変更
			next_scene = i + 1;
			transition_1.Move_On();
		}
	}

	//フレーム数をカウント
	frame_count++;

	//フレームカウントが1分以上になったら
	if (frame_count >= (60 * 60))
	{
		//プレイ動画を再生
		PlayMovie("Movie/死神任務 2025-02-04 15-41-13 (online-video-cutter.com).mp4", 1, DX_MOVIEPLAYTYPE_BCANCEL);
		//フレームカウントを戻す
		frame_count = 0;
	}

	//設定ボタンの更新処理
	title_setting_botton.Update();

	//設定ボタンが押されたら
	if (title_setting_botton.Push_Mode())
	{
		//設定画面を開く
		setting_window.Open();
		//設定画面へ
		scene_mode = SETTING;
	}
}

//---------------------------------------------------------------------------------
//	描画処理
//---------------------------------------------------------------------------------
void Title_Render()
{
	//背景(四角)の描画
	DrawFillBox(0, 0, SCREEN_W, SCREEN_H, GetColor(0, 0, 0));

	//タイトル死神の描画
	DrawRotaGraph(title_reaper.Pos_X(), title_reaper.Pos_Y(), 0.4f, 0.0f, title_reaper.Handle(), true);

	//タイトルロゴの描画
	DrawGraphF(title_logo.pos.x, title_logo.pos.y, title_logo.image, TRUE);

	//ボタンの描画
	for (int i = 0; i < TITLE_BUTTON_MAX; i++)
	{
		title_button[i].Render(button_text[i]);
	}

	//設定ボタンの描画処理
	title_setting_botton.Render();
}

//---------------------------------------------------------------------------------
//	終了処理
//---------------------------------------------------------------------------------
void Title_Exit()
{
	DeleteGraph(title_logo.image);//タイトルロゴ
}

//---------------------------------------------------------------------------------
//	関連関数の処理
//---------------------------------------------------------------------------------
