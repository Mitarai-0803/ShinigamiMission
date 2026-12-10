#include "Font.h"
#include "Game.h"
#include "Image_Button.h"
#include "Main.h"
#include "Name.h"
#include "Str_Button.h"
#include "Font.h"
#include "Ranking_Data.h"
#include "Hit.h"
#include "Load.h"
#include "Background.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern Str_Button name_button[NAME_BUTTON_MAX];	//名前の入力ボタン
extern Background bg_name;	                    //名前の入力の背景
extern Image_Botton name_one_delete_botton;		//名前の入力を1文字消すボタン
extern Image_Botton name_delete_botton;			//名前の入力を全て消すボタン
extern Image_Botton name_ok_botton;				//名前の入力を確定するボタン
extern Ranking_Data score_data;					//スコアデータ
extern int enemy_count[ENEMY_KINDS];			//敵の倒した数(ゲーム)
extern int score_count;							//スコアカウント(ゲーム)
extern int scene_mode;							//シーン番号用変数
extern int next_scene;							//次のシーン番号用変数

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	int  box_name;	    //名前入力の後ろの四角画像
	bool ok_botton_mode;//決定ボタンを押したか
}

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
Name name_enter; // 名前の入力UIとボタン

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Neme_Init()//初期化処理
{
	//決定ボタンを押したか
	ok_botton_mode = false;

	//名前入力の背景
	bg_name.Init("Image/Background/name_bg.png");
	bg_name.Set_Pos(SCREEN_W / 2.0f, SCREEN_H / 2.0f);

	//入力するボタンの横幅
	name_enter.botton_str_w_ = GetDrawStringWidthToHandle("あ", -1, Font_Handle(2));//１文字の横幅の取得
	name_enter.botton_str_w_ += BOTTON_SPACE * (17 - 1); //文字の隙間×横の行数-1

	//名前を入力するボタン初期化設定
	name_enter.Init((SCREEN_W / 2.0f) - (name_enter.botton_str_w_ / 2.0f) - 50.0f, (SCREEN_H / 2.0f) - 30.0f);

	//名前入力の後ろの四角画像
	box_name = LoadGraph("Image/Window/window_w.png");

	//名前の入力を1文字消すボタン
	name_one_delete_botton.Init("Image/Botton/delete_botton.png", name_enter.botton_str_w_ + 160.0f, (SCREEN_H / 2.0f) - 30.0f);
	//名前の入力を全て消すボタン
	name_delete_botton.Init("Image/Botton/all_delete_botton.png", name_enter.botton_str_w_ + 160.0f, (SCREEN_H / 2.0f) + 130.0f);
	//名前の入力を確定するボタン
	name_ok_botton.Init("Image/Botton/ok_botton.png", name_enter.botton_str_w_ + 100.0f, (SCREEN_H / 2.0f) - 180.0f);
}

void Neme_Update()//更新処理
{
	//名前を書く更新処理
	name_enter.Update();//名前の入力UIとボタン
}

void Neme_Render()//描画処理
{
	//名前入力の背景
	bg_name.Render(0.7f, true,false, camera_x);

	//名前入力の後ろの四角(半透明)
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 150);
	DrawRotaGraph(SCREEN_W / 2.0f, SCREEN_H / 2.0f, 0.9f, 0.0f, box_name, true);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	//名前を書く描画処理
	name_enter.Render(Font_Handle(0));
}

void Neme_Clean_String()//入力文字列の初期化処理
{
	//決定ボタンを押したか
	ok_botton_mode = false;

	//入力文字の初期化
	name_enter.Clean_String();
}

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void Name::Init(float x_pos, float y_pos) // 初期化処理
{
	// ボタンのインデックス
	botoon_index_ = 0;
	// 入力された数
	input_index_ = 0;
	// 入力した文字
	import_str_.clear();

	// 名前の入力ボタン
	for (int i = 0; i < NAME_BUTTON_MAX; i++)
	{
		name_button[i].Init(botton_str[i], 0.0f, 0.0f, Font_Handle(2));
	}

	// ボタンの座標の初期設定
	int rows = NAME_BUTTON_MAX / 5; // 横5列
	int cols = NAME_BUTTON_MAX / 17; // 縦17行（ボタン数に応じて変更）

	for (int y = 0; y < cols; y++)
	{
		for (int x = 0; x < rows; x++)
		{
			name_button[botoon_index_].Set_Pos(x_pos + (BOTTON_SPACE * x), y_pos + (BOTTON_SPACE * y));
			botoon_index_++;
		}
	}
}

void Name::Update() // 更新処理
{
	// 名前の入力ボタン
	for (int i = 0; i < NAME_BUTTON_MAX; i++)
	{
		name_button[i].Update();

		// 文字列が空でない場合のみ追加
		if (!ContainsFullWidthSpace(botton_str[i]))
		{
			// 文字入力ボタンが押されたとき
			if (name_button[i].Click_Mode() == true)
			{
				//入力最大文字数以下なら
				if (input_index_ < STRING_INPUT_MAX)
				{
					// 入力された文字を追加
					import_str_ += botton_str[i];
					// 入力された文字数を増やす
					input_index_++;
					break;
				}
			}
		}
	}

	//１文字消すボタン
	name_one_delete_botton.Update();
	//押したときの処理
	if (name_one_delete_botton.Push_Mode())
	{
		//入力最小文字数以上なら
		if (input_index_ >= 1)
		{
			//入力された長さから-1番目の1文字を削除(2バイト文字だから二回削除)
			import_str_.erase(import_str_.size() - 1, 1);
			import_str_.erase(import_str_.size() - 1, 1);
			//入力された文字数を減らす
			input_index_--;
		}
	}

	//名前の入力をすべて消すボタン
	name_delete_botton.Update();
	//押したときの処理
	if (name_delete_botton.Push_Mode())
	{
		//入力文字列の初期化
		Clean_String();
	}

	//名前の入力を確定するボタン
	name_ok_botton.Update();

	//決定ボタンを押していない状態なら
	if (ok_botton_mode == false)
	{
		//押したときの処理
		if (name_ok_botton.Push_Mode())
		{
			//入力された文字列が1以上なら
			if (input_index_ >= 1)
			{
				//セーブデータに追加してソートして書き込み
				score_data.AddRecord(import_str_, score_count, enemy_count[0] + enemy_count[1] + enemy_count[2]);
				//スコア順にソート
				score_data.SortAndSave("data/score.txt");

				//決定ボタンを押した状態にする
				ok_botton_mode = true;

				//ランキング画面に
				next_scene = RANKING;
				transition_1.Move_On();
			}
		}
	}
}

void Name::Render(int fonthandel) // 描画処理
{
	// 名前の入力ボタンの描画
	for (int i = 0; i < NAME_BUTTON_MAX; i++)
	{
		name_button[i].Render(botton_str[i]);
	}

	// 現在の入力文字列を描画
	DrawFormatStringToHandle(SCREEN_W/2-300, 180, GetColor(255, 255, 255), fonthandel, "名前: %s", import_str_.c_str());

	// 入力文字列の注意点を描画
	DrawStringToHandle(SCREEN_W / 2 - 150, SCREEN_H / 2-80, "※1文字以上・5文字以内", GetColor(255, 255, 255), Font_Handle(4));

	//１文字消すボタンの描画
	name_one_delete_botton.Render();
	//名前の入力を全て消すボタンの描画
	name_delete_botton.Render();

	//入力文字が1文字以上なら
	if (input_index_ >= 1)
	{
		//名前の入力を確定するボタンの描画
		name_ok_botton.Render();
	}
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------
void Name::Clean_String()//入力文字列の初期化
{
	//入力された文字を削除(すべて)
	import_str_.clear();
	input_index_ = 0;
}

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
bool Name::ContainsFullWidthSpace(const char* str)
{
	// 文字列が終わるまでループ
	while (*str != '\0')
	{
		if (*str == '\n') {  //改行を発見したら
			return true;
		}
		str++;  // 次の文字に進む
	}
	return false;  // 改行がなければfalseを返す
}
int Name::Input_Num()//今の入力文字数
{
	return input_index_;
}