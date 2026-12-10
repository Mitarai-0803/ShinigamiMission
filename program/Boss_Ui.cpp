#include "Boss.h"
#include "Boss_Shot.h"
#include "Boss_Ui.h"
#include "Font.h"
#include "Game.h"
#include "Image_Button.h"
#include "Load.h"
#include "Main.h"
#include "Str_Button.h"
#include "Window.h"

//---------------------------------------------------------------------------------
// 外部参照
//---------------------------------------------------------------------------------
extern int			 scene_mode;					//シーン用変数
extern int			 score_count;					//スコア
extern int			 next_scene;				    //シーンモード
extern bool			 init_mode;						//弾の画像の再読み込みをするか
extern Window_Screen boss_window;					//ボス戦選択画面
extern Str_Button    boss_button[BOSS_BUTTON_MAX];	//ボス戦用UIのボタン
extern Image_Botton  back_scene_botton;		        //1つ前のシーンに戻るボタン

//---------------------------------------------------------------------------------
// ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	//描画用の文字列
	const char* str[BOSS_BUTTON_MAX] =
	{
		"1   星の魔女 　500    500   ★",
		"2   愛の魔女 　1500  1000 ★★",
		"3   食の魔女 　3000  1500 ★★★",
		"4   王の魔女 　5000  2000 ★★★★",
		"5   眠りの魔女 7500  2500 ★★★★★",
	};

	//クリックされたボタン番号
	int click_botton_index;

	//文字列の幅用変数
	int str_w;

	//ゲーム画面に戻るのかどうか
	bool game_back_mode;

	//魔女に挑戦したかどうか
	bool challenge_mode[BOSS_MAX];
}

//---------------------------------------------------------------------------------
// 関数
//---------------------------------------------------------------------------------
void Boss_Ui_Init()//初期化処理
{
	//クリックされたボタン番号
	click_botton_index = 0;

	//ゲーム画面に戻るのかどうか
	game_back_mode = false;

	//文字列の幅用変数
	str_w = 0;

	//魔女に挑戦したかどうか
	for (int i = 0; i < BOSS_MAX; i++)
	{
		challenge_mode[i] = false;
	}

	//ボス戦用UIのボタンの初期化
	for (int i = 0; i < BOSS_BUTTON_MAX; i++)
	{
		boss_button[i].Init(str[i], 220.0f, 200.0f + (70.0f * i), Font_Handle(1));
	}
}

void Boss_Ui_Update()//更新処理
{
	//ボス戦用ウィンドウ
	boss_window.Update();
	//1つ前のシーンに戻るボタン
	back_scene_botton.Update();

	//1つ前のシーンに戻るボタンが押されたら
	if (back_scene_botton.Push_Mode())
	{
		//ゲーム画面に戻るモードにする
		game_back_mode = true;
		//ウィンドウを閉じる
		boss_window.Close();
	}

	//描画するモードになったら
	if (boss_window.Size_Mode())
	{
		//ボス戦用UIボタンの更新処理
		for (int i = 0; i < BOSS_BUTTON_MAX; i++)
		{
			//スコアを満たしていたら
			if (score_count >= 500 && i == 0)
			{
				//チャレンジしていない状態なら
				if (challenge_mode[i] == false)
				{
					boss_button[i].Update();
				}
			}
			if (score_count >= 1500 && i == 1)
			{
				//チャレンジしていない状態なら
				if (challenge_mode[i] == false)
				{
					boss_button[i].Update();
				}
			}
			if (score_count >= 3000 && i == 2)
			{
				//チャレンジしていない状態なら
				if (challenge_mode[i] == false)
				{
					boss_button[i].Update();
				}
			}
			if (score_count >= 5000 && i == 3)
			{
				//チャレンジしていない状態なら
				if (challenge_mode[i] == false)
				{
					boss_button[i].Update();
				}
			}
			if (score_count >= 7500 && i == 4)
			{
				//チャレンジしていない状態なら
				if (challenge_mode[i] == false)
				{
					boss_button[i].Update();
				}
			}

			if (boss_button[i].Click_Mode())
			{
				//クリック番号の取得
				click_botton_index = i;

				//ウィンドウを閉じる
				boss_window.Close();
			}
		}
	}

	//設定のウィンドウが閉じる状態かつ最小サイズになったら
	if (boss_window.Open_Mode() == false)
	{
		if (boss_window.Size_Mode() == false)
		{
			//ゲーム画面に戻るモードにする
			if (game_back_mode == true)
			{
				//ゲーム画面に戻らないモードにする
				game_back_mode = false;

				//ゲームシーンに変更
				scene_mode = GAME;
			}
			else
			{
				//ボス番号を押されたボタン番号をそのまま渡す
				Set_Boss_Num(click_botton_index);
				challenge_mode[click_botton_index] = true;
				init_mode = true;//弾の画像の再読み込みをする

				//ボスストーリーシーンへ
				next_scene = BOSS;
				transition_1.Move_On();
			}
		}
	}
}

void Boss_Ui_Render()//描画処理
{
	//ウィンドウの表示
	boss_window.Render(180, 0, 0, 0);

	//ボス戦用UIのウィンドウが開けたら
	if (boss_window.Drwa_Mode() == true)
	{
		//文字列の幅を取得
		str_w = GetDrawStringWidthToHandle("魔女の魂へ挑戦", -1, Font_Handle(0));
		DrawStringToHandle(SCREEN_W / 2.0f - str_w / 2.0f, 50, "魔女の魂へ挑戦", GetColor(255, 255, 255), Font_Handle(0));

		str_w = GetDrawStringWidthToHandle("必要スコアは残ります", -1, Font_Handle(1));
		DrawStringToHandle(SCREEN_W / 2.0f - str_w / 2.0f, 550, "必要スコアは残ります", GetColor(255, 255, 255), Font_Handle(1));

		str_w = GetDrawStringWidthToHandle(" No  　 二つ名 　  必要スコア   報酬　 脅威度", -1, Font_Handle(2));
		DrawStringToHandle(SCREEN_W / 2.0f - str_w / 2.0f - 20.0f, 150, " No  　 二つ名 　  必要スコア   報酬　 脅威度", GetColor(255, 255, 255), Font_Handle(2));

		//ボス戦用UIボタンの描画処理
		for (int i = 0; i < BOSS_BUTTON_MAX; i++)
		{
			boss_button[i].Render(str[i]);
		}
	}

	//1つ前のシーンに戻るボタン
	back_scene_botton.Render();
}

void Boss_Ui_Image_Load()//画像の読み込み処理
{
	//ボス戦用ウィンドウの初期化
	boss_window.Init("Image/Window/window_w.png", SCREEN_W / 2.0f, SCREEN_H / 2.0f, 0.9f);

	//1つ前のシーンに戻るボタン
	back_scene_botton.Init("Image/Botton/back_botton.png", 600.0f, 610.0f);
}
