#include "Game.h"
#include "Image_Button.h"
#include "Load.h"
#include "Main.h"
#include "Tutorial.h"

//---------------------------------------------------------------------------------
// 外部参照
//---------------------------------------------------------------------------------
extern Image_Botton title_scene_botton;	//タイトルに戻るボタン
extern int next_scene;					//次のシーン用変数

//---------------------------------------------------------------------------------
// グローバル変数
//---------------------------------------------------------------------------------
int  mouse_wheel;	//マウスのホイール
int  page_index;	//ページ数

//---------------------------------------------------------------------------------
// ローカル変数
//---------------------------------------------------------------------------------
int	 tutorial_image[PAGE_MAX];	//画像
char path[PATH_CHAR_MAX];		//作成したパス

//---------------------------------------------------------------------------------
// 関数
//---------------------------------------------------------------------------------
void Tutorial_Init()//初期化処理
{
	//ページ数
	page_index = 0;
	//マウスのホイールの状態
	mouse_wheel = 0;
}

void Tutorial_Update()//更新処理
{
	//マウスのホイールの入力の状態を取得
	mouse_wheel = GetMouseWheelRotVol();

	//マウスのホイールを回したら(下)
	if (mouse_wheel == -1)
	{
		//次のページにする
		page_index++;

		//最大数以上にはしない処理
		if (page_index >= PAGE_MAX - 1)
		{
			page_index = PAGE_MAX - 1;
		}
	}

	//マウスのホイールを回したら(上)
	if (mouse_wheel == 1)
	{
		//前のページにする
		page_index--;

		//0以下にはしない処理
		if (page_index <= 0)
		{
			page_index = 0;
		}
	}

	//タイトルに戻るボタンの更新処理
	title_scene_botton.Update();

	//タイトルに戻るボタンが押されたら
	if (title_scene_botton.Push_Mode() == MODE_ON)
	{
		//シーンをタイトル画面にする
		next_scene = TITLE;
	
		transition_1.Move_On();	
	}
}

void Tutorial_Render()//描画処理
{
	DrawFormatString(0, 100, GetColor(255, 255, 255), "%d", page_index);
	DrawFormatString(0, 120, GetColor(255, 255, 255), "%d", mouse_wheel);
	//遊び方のページの画像の描画
	DrawRotaGraph(SCREEN_W / 2, SCREEN_H / 2, 1.0f, 0.0f, tutorial_image[page_index], true);
	//タイトルに戻るボタンの描画処理
	title_scene_botton.Render();
}

void Tutorial_Exit()//終了処理
{
	//画像の削除
	for (int i = 0; i < PAGE_MAX; i++)
	{
		DeleteGraph(tutorial_image[i]);
	}
}

void Tutorial_Image_Load()//画像読み込み処理
{
	//画像の読み込み
	for (int i = 0; i < PAGE_MAX; i++)
	{
		//パスの作成
		sprintf_s(path, "Image/Tutorial_Page/tutorial_page (%d).png", i + 1);
		//画像の読み込み
		tutorial_image[i] = LoadGraph(path);
	}


	//タイトルに戻るボタン
	title_scene_botton.Init("Image/Botton/title_botton.png", 50.0f, SCREEN_H - 100.0f);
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
