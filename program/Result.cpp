#include "Float2.h"
#include "Font.h"
#include "Game.h"
#include "Hit.h"
#include "Image.h"
#include "Image_Button.h"
#include "Main.h"
#include "Result.h"
#include "UserInterface.h"
#include "Load.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern Image reaper;					//死神
extern Image_Botton result_next_botton;	//リザルトの次のシーンに行くボタン
extern int enemy_count[ENEMY_KINDS];	//敵の倒した数(ゲーム)
extern int score_count;					//スコアカウント(ゲーム)
extern int next_scene;					//次のシーン用変数

//---------------------------------------------------------------------------------
//	グローバル変数
//---------------------------------------------------------------------------------
//リザルトでのスコアカウント用変数
int result_enemy_count[ENEMY_KINDS];//敵の倒した数(リザルト)
int result_score_count;				//スコアのカウント(リザルト)
bool move_mode;						//増やすか増やさないか

Float2 kill_nam_str_pos;	//倒した数の文字列の座標
Float2 rank_nam_str_pos;	//ランクの文字列の座標

Float2 start;	//スタート座標
Float2 goal;	//ゴール座標(目標座標)

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	Enemy_1 result_enemy_1[ENEMY_KINDS];	//描画用の敵1のインスタンスの作成
	Info_E  result_enemy_info[ENEMY_KINDS];	//敵の初期設定用

	int str_w;			//文字列の幅用変数
	int frame_count;	//時間のカウント用変数

	//死神評価の四角用座標
	Int_Pos text_box_pos_1{ SCREEN_W / 2 - 400, SCREEN_H / 2 + 200 };		 //左上
	Int_Pos text_box_pos_2{ text_box_pos_1.x + 900 ,text_box_pos_1.y + 130 };//右下
	int RADIAS = 10;

	//関数用の引数
	Float_Pos evaluat_str_pos;//座標

	//ランク用文字列
	const char* rank[4] = { "S","A","B","C" };
}

//---------------------------------------------------------------------------------
//	初期化処理
//---------------------------------------------------------------------------------
void ResultInit()
{
	//フレームカウント
	frame_count = 0;

	//リザルトでのスコアカウント用変数の初期化
	result_score_count = 0;

	//倒した数の文字列の座標の初期化
	kill_nam_str_pos.x = -100;
	kill_nam_str_pos.y = 100;

	//ランクの文字列の座標の初期化
	rank_nam_str_pos.x = SCREEN_W / 2 + 80;
	rank_nam_str_pos.y = SCREEN_H / 2 - 70;

	//敵の描画座標の初期化
	for (int i = 0; i < ENEMY_KINDS; i++)
	{
		//サイズの変更
		result_enemy_info[i].scale = ENEMY_SIZE;
		//設定の読み込み
		result_enemy_1[i].Init(result_enemy_info[i]);
		//設定の読み込み
		result_enemy_1[i].Image_Load("Image/animation/enemy (%d).png");
	}

	//始める地点の座標の設定
	start.x = kill_nam_str_pos.x;
	start.y = kill_nam_str_pos.y;

	//目標地点の座標の設定
	goal.x = start.x + 200;
	goal.y = start.y;

	//動かすモードにする
	move_mode = true;

	//文字の描画関数の引数の初期化
	evaluat_str_pos = { SCREEN_W / 2.0f - 330.0f,SCREEN_H / 2.0f + 235.0f };

	//次のシーンに行くボタンの初期化
	result_next_botton.Init("Image/Botton/next_botton_2.png", (float)SCREEN_W / 2-150, (float)SCREEN_H / 2+50);
}

//---------------------------------------------------------------------------------
//	更新処理
//---------------------------------------------------------------------------------
void ResultUpdate()
{
	//カウントを増やす
	result_score_count++;

	//スコアの値になったら
	if (result_score_count >= score_count)
	{
		//スコアの値で固定
		result_score_count = score_count;

		//フレーム数をカウントして
		frame_count++;
	}

	//敵
	for (int i = 0; i < ENEMY_KINDS; i++)
	{
		//カウントを増やす
		result_enemy_count[i]++;

		//スコアの値になったら
		if (result_enemy_count[i] >= enemy_count[i])
		{
			//スコアの値で固定
			result_enemy_count[i] = enemy_count[i];
			//敵の座標の設定
			result_enemy_1[i].Pos_Set(kill_nam_str_pos.x + 20.0f, (kill_nam_str_pos.y + 100.0f) + (100.0f * i));
		}

		//敵アニメーションの更新処理
		result_enemy_1[i].Play_Animation(10);
	}
	//敵の倒した数の文字列を動かす処理
	Move_To_Goal(kill_nam_str_pos, start, goal, STR_SPEED, move_mode);

	//ボタンの更新処理
	result_next_botton.Update();
	//ボタンが押されたら
	if (result_next_botton.Push_Mode())
	{
		//シーンを名前の入力画面にする
		next_scene = ENTER_NAME;
		transition_1.Move_On();
	}

	//死神座標設定
	reaper.Set_Pos(SCREEN_W / 2 + 500, SCREEN_H / 2 + 200);
}

//---------------------------------------------------------------------------------
//	描画処理
//---------------------------------------------------------------------------------
void ResultRender()
{
	//背景の描画(四角)
	DrawFillBox(0, 0, SCREEN_W, SCREEN_H, GetColor(200, 200, 200));

	//死神の描画
	DrawRotaGraphF(reaper.Pos_X(), reaper.Pos_Y(), 0.5f, 0.0f, reaper.Handle(), TRUE);

	//文字の横幅の取得
	str_w = GetDrawStringWidthToHandle("リザルト", -1, Font_Handle(0));
	//文字の描画
	DrawFormatStringToHandle((SCREEN_W / 2) - str_w / 2, 30, GetColor(0, 0, 0), Font_Handle(0), "リザルト");

	//文字の横幅の取得
	str_w = GetDrawFormatStringWidthToHandle( Font_Handle(0), "スコア：%d", Score());
	//スコアの文字列の描画
	DrawFormatStringToHandle(SCREEN_W / 2 - str_w/2 - 30, 150, GetColor(0, 0, 0), Font_Handle(0), "スコア：%d", Score());

	//倒した数の文字列の描画
	DrawFormatStringToHandle(kill_nam_str_pos.x, kill_nam_str_pos.y, GetColor(0, 0, 0), Font_Handle(1), "倒した数");

	//倒した数の描画
	for (int i = 0; i < ENEMY_KINDS; i++)
	{
		DrawFormatStringToHandle(kill_nam_str_pos.x + 80, (kill_nam_str_pos.y + 10) + 90 * (i + 1), GetColor(0, 0, 0), Font_Handle(1), "= %d", result_enemy_count[i]);
	}

	//文字の横幅の取得
	str_w = GetDrawStringWidthToHandle("ランク：", -1, Font_Handle(0));
	//ランクの文字列の描画
	DrawFormatStringToHandle((rank_nam_str_pos.x - str_w), rank_nam_str_pos.y-10, GetColor(0, 0, 0), Font_Handle(0), "ランク：");

	//死神評価のテキストボックスの描画
	DrawFillBox(text_box_pos_1.x, text_box_pos_1.y, text_box_pos_2.x, text_box_pos_2.y, GetColor(255, 255, 255));									 //縦
	DrawFillBox(text_box_pos_1.x - RADIAS, text_box_pos_1.y + RADIAS, text_box_pos_2.x + RADIAS, text_box_pos_2.y - RADIAS, GetColor(255, 255, 255));//横

	//円の描画
	DrawCircleAA(text_box_pos_1.x	 , text_box_pos_1.y + RADIAS	, RADIAS, 300, GetColor(255, 255, 255), true);//左上
	DrawCircleAA(text_box_pos_2.x - 2, text_box_pos_1.y + RADIAS	, RADIAS, 300, GetColor(255, 255, 255), true);//右上
	DrawCircleAA(text_box_pos_1.x	 , text_box_pos_2.y - RADIAS - 2, RADIAS, 300, GetColor(255, 255, 255), true);//左下
	DrawCircleAA(text_box_pos_2.x - 2, text_box_pos_2.y - RADIAS - 2, RADIAS, 300, GetColor(255, 255, 255), true);//右下

	//文字の横幅の取得
	str_w = GetDrawStringWidthToHandle("死神評価", -1, Font_Handle(1));
	//死神評価の文字用の四角
	DrawFillBox(text_box_pos_1.x - 10, text_box_pos_1.y - 70, text_box_pos_1.x + str_w + 10, text_box_pos_1.y - 10, GetColor(255, 255, 255));//横
	//死神評価の文字列の描画
	DrawFormatStringToHandle(text_box_pos_1.x, text_box_pos_1.y - 65, GetColor(0, 0, 0), Font_Handle(1), "死神評価");

	//ボタン
	result_next_botton.Render();

	//敵の描画
	result_enemy_1[0].Single_Pos_Render(100, 100, 255);
	result_enemy_1[1].Single_Pos_Render(255, 100, 100);
	result_enemy_1[2].Single_Pos_Render(0, 255, 0);

	score_count;

	//描画する文字列の処理
	//特殊評価
	if (Score() == 0)
	{
		//文字列の描画
		DrawFormatStringToHandle(evaluat_str_pos.x, evaluat_str_pos.y, GetColor(0, 0, 0), Font_Handle(1), "0?一体今まで何をしてたんだ？");

		//ランクの描画
		DrawFormatStringToHandle(rank_nam_str_pos.x, rank_nam_str_pos.y, GetColor(0, 0, 0), Font_Handle(0), rank[3]);
	}
	//悪い評価(1～500)
	else if (Score() >= 1 && Score() <= 500)
	{
		//文字列の描画
		DrawFormatStringToHandle(evaluat_str_pos.x, evaluat_str_pos.y - 30.0f, GetColor(0, 0, 0), Font_Handle(1), "まだまだ足りないぞ");
		//文字列の描画
		DrawFormatStringToHandle(evaluat_str_pos.x, evaluat_str_pos.y + 30.0f, GetColor(0, 0, 0), Font_Handle(1), "これからもっとがんばれよ");

		//ランクの描画
		DrawFormatStringToHandle(rank_nam_str_pos.x, rank_nam_str_pos.y, GetColor(0, 0, 0), Font_Handle(0), rank[3]);
	}
	//普通評価(501～2000)
	else if (Score() >= 501 && Score() <= 2000)
	{
		//文字列の描画
		DrawFormatStringToHandle(evaluat_str_pos.x-40.0f, evaluat_str_pos.y, GetColor(0, 0, 0), Font_Handle(1), "まあまあだな、これからも精進しなよ");

		//ランクの描画
		DrawFormatStringToHandle(rank_nam_str_pos.x, rank_nam_str_pos.y, GetColor(0, 0, 0), Font_Handle(1), rank[2]);
	}
	//良評価(1501～3000)
	else if (Score() >= 2001 && Score() <= 3000)
	{
		//文字列の描画
		DrawFormatStringToHandle(evaluat_str_pos.x, evaluat_str_pos.y - 30.0f, GetColor(0, 0, 0), Font_Handle(1), "いい調子じゃないか！");
		//文字列の描画
		DrawFormatStringToHandle(evaluat_str_pos.x, evaluat_str_pos.y + 30.0f, GetColor(0, 0, 0), Font_Handle(1), "その調子で頑張るように！");

		//ランクの描画
		DrawFormatStringToHandle(rank_nam_str_pos.x, rank_nam_str_pos.y, GetColor(0, 0, 0), Font_Handle(0), rank[1]);
	}
	//最高評価(3001以上)
	else if (Score() >= 3001)
	{
		//文字列の描画
		DrawFormatStringToHandle(evaluat_str_pos.x, evaluat_str_pos.y - 30.0f, GetColor(0, 0, 0), Font_Handle(1), "手際がいいな");
		//文字列の描画
		DrawFormatStringToHandle(evaluat_str_pos.x, evaluat_str_pos.y + 30.0f, GetColor(0, 0, 0), Font_Handle(1), "上に昇進の話をしておくよ!");

		//ランクの描画
		DrawFormatStringToHandle(rank_nam_str_pos.x + 50, rank_nam_str_pos.y, GetColor(0, 0, 0), Font_Handle(0), rank[0]);
	}
}

//---------------------------------------------------------------------------------
//	文字を1文字づつ描画する関数
//	戻り値：なし
//  引数：
//	文字の最大数			:const int
//	文字を出すまでの時間	:const int
//	色					:RGB(構造体)
//  座標X,Y				:Float_Pos* 
//	フレーム数			:int*
//	文字列				:char*
//---------------------------------------------------------------------------------
//void Draw_One_String(const int STR_DRAW_TIME, const int CHAR_NAM_MAX, RGB* rgb, Float_Pos* pos, int* flame, char* str)
//{
//	//文字の数分のループ
//	for (int i = 0; i < CHAR_NAM_MAX; i++)
//	{
//		//フレーム数をカウント
//		flame[i]++;
//
//		//フレームが一定の数になったら
//		if (flame[i] >= STR_DRAW_TIME * (i + 1))
//		{
//			flame[i] = STR_DRAW_TIME * (i + 1);  //一定の数で止める
//			pos[i].x = 20 * i + 1;			 //横にずらす
//			DrawFormatString(pos[i].x, pos[i].y, GetColor(rgb[i].r, rgb[i].g, rgb[i].b), "%c%c", str[i], str[i + 1]);//文字の描画
//		}
//	}
//}