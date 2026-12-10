#include "Ranking.h"
#include "Main.h"
#include "Background.h"
#include "Font.h"
#include "Game.h"
#include "Ranking_Data.h"
#include <string>
#include "Image_Button.h"
#include "Load.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern int next_scene;					//次のシーン用変数
extern Background bg_Ranking;			//ランキングの背景
extern Ranking_Data score_data;			//スコアのデータ
extern Image_Botton title_scene_botton;	//タイトルに戻るボタン

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	std::string name[DRAW_DATA_MAX];//名前のデータ
	int score[DRAW_DATA_MAX];		//スコア
	int kill[DRAW_DATA_MAX];		//倒した数
}

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
Ranking ranking;//ランキング

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Ranking_Init()//初期化処理
{
	//ローカル変数の初期化
	for (int i = 0; i < DRAW_DATA_MAX; i++)
	{
		name[i] = " ";//名前のデータ
		score[i] = 0;  //スコア
		kill[i] = 0;  //倒した数
	}

	//背景画像の読み込み
	bg_Ranking.Init("Image/Background/ranking_bg.png");
	//背景座標の設定
	bg_Ranking.Set_Pos(SCREEN_W / 2.0f, SCREEN_H / 2.0f);

	//ランキングの初期化
	ranking.Init();
}

void Ranking_Update()//更新処理
{
	//ランキングの更新処理
	ranking.Update();

	//データを読み込む
	score_data.Load_Data("data/score.txt", name, score, kill, DRAW_DATA_MAX);

	//タイトルに戻るボタンの更新処理
	title_scene_botton.Update();

	//タイトルに戻るボタンが押されたら
	if (title_scene_botton.Push_Mode() == MODE_ON)
	{
		//すべてのシーンの初期化
		Game_Scene_Reset();

		//シーンをタイトル画面にする
		next_scene = TITLE;
		transition_1.Move_On();
	}
}

void Ranking_Render()//描画処理
{
	//背景の描画
	bg_Ranking.Render(0.7f, true, false, 0.0f);//背景
	//ランキングの描画
	ranking.Render();
	//タイトルに戻るボタンの更新処理
	title_scene_botton.Render();
}

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void Ranking::Init()//初期化処理
{
	//座標
	pos_.x = SCREEN_W / 4.0f-50.0f;
	pos_.y = SCREEN_H / 10.0f;
	//文字列の間隔
	space_ = 30.0f;
	//文字列の幅
	str_w_ = 0.0f;
}

void Ranking::Update()//更新処理
{
	//項目の座標
	str_w_ = GetDrawStringWidthToHandle("No", -1, Font_Handle(0));
	number_pos_ = { (pos_.x * 1.0f)- space_ - (str_w_ / 2.0f) ,pos_.y + 100 };

	str_w_ = GetDrawStringWidthToHandle("Name", -1, Font_Handle(0));
	name_pos_ = { (pos_.x * 2.0f) - space_ - (str_w_ / 2.0f) ,pos_.y + 100 };

	str_w_ = GetDrawStringWidthToHandle("Score", -1, Font_Handle(0));
	score_pos_ = { (pos_.x * 3.0f) - space_ - (str_w_ / 2.0f) ,pos_.y + 100 };

	str_w_ = GetDrawStringWidthToHandle("Kill", -1, Font_Handle(0));
	kill_pos_ = { (pos_.x * 4.0f) - space_ - (str_w_ / 2.0f) ,pos_.y + 100 };
}

void Ranking::Render()//描画処理
{
	//文字列の幅を取得
	str_w_ = GetDrawStringWidthToHandle("ランキング", -1, Font_Handle(0));
	//ランキングの文字列の描画
	DrawStringToHandle((SCREEN_W / 2.0f) - (str_w_ / 2.0f), pos_.y, "ランキング", GetColor(255, 255, 255), Font_Handle(0));

	//順位の文字列の描画
	DrawStringToHandle(number_pos_.x, number_pos_.y, "No", GetColor(255, 255, 255), Font_Handle(0));
	//名前の文字列の描画
	DrawStringToHandle(name_pos_.x, name_pos_.y, "Name", GetColor(255, 255, 255), Font_Handle(0));
	//スコアの文字列の描画
	DrawStringToHandle(score_pos_.x, score_pos_.y, "Score", GetColor(255, 255, 255), Font_Handle(0));
	//倒した数の文字列の描画
	DrawStringToHandle(kill_pos_.x, kill_pos_.y, "Kill", GetColor(255, 255, 255), Font_Handle(0));

	for (int i = 0; i < DRAW_DATA_MAX; i++)
	{
		//順位の描画
		DrawFormatStringToHandle(number_pos_.x + 30.0f, number_pos_.y + 70.0f + (70.0f * i), GetColor(255, 255, 255), Font_Handle(1), "%d", i + 1);
		//名前の描画
		DrawFormatStringToHandle(name_pos_.x - 15.0f, name_pos_.y + 70.0f + (70.0f * i), GetColor(255, 255, 255), Font_Handle(1), "%s", name[i].c_str());
		//スコアの描画
		DrawFormatStringToHandle(score_pos_.x + 30.0f, score_pos_.y + 70.0f + (70.0f * i), GetColor(255, 255, 255), Font_Handle(1), "%05d", score[i]);
		//倒した数の描画
		DrawFormatStringToHandle(kill_pos_.x - 10.0f, kill_pos_.y + 70.0f + (70.0f * i), GetColor(255, 255, 255), Font_Handle(1), "%05d", kill[i]);
	}
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------

