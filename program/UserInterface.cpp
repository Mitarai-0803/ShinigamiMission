#include "Game.h"
#include "Main.h"
#include "Boss.h"
#include "Boss_Shot.h"
#include "Font.h"
#include "Function.h"
#include "Gate.h"
#include "Hit.h"
#include "Load.h"
#include "Player.h"
#include "Player_Attack.h"
#include "Player_Hp.h"
#include "Struct.h"
#include "UserInterface.h"
#include "Window.h"
#include "Image_Button.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern int			 scene_mode;			//シーン番号
extern int			 next_scene;			//次のシーン番号
extern int			 shot_mode;				//攻撃モードの変更
extern int			 score_count;			//スコア
extern Int_Pos	     soul_pos;				//魂ゲージ
extern Box_F	     soul_gage;				//魂ゲージ(サイズ)
//extern Float_Pos   mini_map_pos;			//ミニマップ
extern Float_Pos     camera_pos;			//カメラ
extern Player	     player;				//プレイヤー
extern Boss_Star	 boss_star;				//ボス1
extern Boss_Love	 boss_love;				//ボス2
extern Boss_Circle   boss_circle;			//ボス3
extern Boss_King     boss_king;				//ボス4
extern Boss_Penalty  boss_penalty;			//ボス5
extern Image_Botton  setting_botton;		//設定ボタン
extern Image_Botton  title_setting_botton;	//タイトルの設定ボタン
extern Window_Screen setting_window;		//設定画面

//---------------------------------------------------------------------------------
//	グローバル変数
//---------------------------------------------------------------------------------
int score_count;//スコア
int	soul_count;//魂をどれだけ集めたかのカウント用変数

//時間
int seconds_count;	//時間(秒)
int minutes_count;	//時間(分)

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	//文字列の幅用変数
	int str_w;

	//マウス用座標
	Float_Pos mouse;

	//ボスのマーク画像
	int mark_image;
	//ボスの方向
	float mark_dir;

	//攻撃ボタンのやつ
	Float_Pos Attack_circle;
	int Attack_circle_radius;

	//魔女の脱走時用
	int  escape_image;	//魔女の脱走したお知らせ画像
	int  escape_frame;	//魔女の脱走したお知らせ画像の描画時間
	bool escape_mode;	//魔女が脱走したかどうか

	//時間
	int frame_count;	//フレーム数

	//ゲートの方向を指す画像
	int gate_mark_image;
	//ゲートの方向
	float gate_dir;
}
//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Ui_Init()//UIの初期化処理
{
	Soul_Gage_Init();	  //魂ゲージ				の初期化処理
	//Mini_Map_Init();	  //ミニマップ				の初期化処理
	Time_Init();		  //時間					の初期化処理
	Score_Init();		  //スコア					の初期化処理
	Player_HP_Init();	  //プレイヤーのHP			の初期化処理
	Boss_Direction_Init();//ボスのいる方向マーク	の初期化処理
	Escape_Init();	      //魔女の脱走したお知らせ	の初期化処理
	Gate_Mark_Init();	  //ゲートの方向を指す矢印	の初期化処理
}

void Ui_Update()//UIの更新処理
{
	Soul_Gage_Update();	 //魂ゲージ					の更新処理
	//Mini_Map_Update(); //ミニマップ				の更新処理
	Player_HP_Update();  //プレイヤーのHP			の更新処理
	Escape_Update();	 //魔女の脱走したお知らせ	の更新処理
	Gate_Mark_Update();	 //ゲートの方向を指す矢印	の更新処理

	//ボスシーンの時
	if (scene_mode == BOSS)
	{
		//ボスの方向を指すマークの更新処理
		switch (Boss_Num())
		{
		case STAR:
			Boss_Direction_Update(boss_star);
			break;

		case LOVE:
			Boss_Direction_Update(boss_love);
			break;

		case CIRCLE:
			Boss_Direction_Update(boss_circle);
			break;

		case KING:
			Boss_Direction_Update(boss_king);
			break;

		case PENALTY:
			Boss_Direction_Update(boss_penalty);
			break;
		}
	}
	else
	{
		Time_Update();	//時間の更新処理
	}
}

void Ui_Render()//UIの描画処理
{
	Soul_Gage_Render();	  //魂ゲージ				の描画処理
	//Mini_Map_Render();  //ミニマップ				の描画処理
	Time_Render();		  //時間					の描画処理
	Score_Render();		  //スコア					の描画処理
	Player_HP_Render();   //プレイヤーのHP			の描画処理
	Escape_Render();	  //魔女の脱走したお知らせ  の描画処理

	//ボスシーンの時
	if (scene_mode == BOSS)
	{
		Boss_Hp_Render();		//ボスのHP			  の描画処理
		Boss_Direction_Render();//ボスのいる方向マークの描画処理
	}
	else//ボスシーンには必要ない描画
	{
		Gate_Mark_Render();	  //ゲートの方向を指す矢印  の描画処理
	}
}

void Ui_Exit()//UIの終了処理
{
	//マーク画像の消去
	DeleteGraph(mark_image);

	//魔女の脱走したお知らせの画像の削除
	DeleteGraph(escape_image);

	//ゲートの方向を指す画像の削除
	DeleteGraph(gate_mark_image);
}

void Ui_Load_Idmage()//UIの画像読み込み処理
{
	//ボスのマーク画像の読み込み
	mark_image = LoadGraph("Image/Mark/mark_1.png");

	//魔女の脱走したお知らせの画像の読み込み
	escape_image = LoadGraph("Image/Ui/escape_image.png");

	//ゲートの方向を指す画像の読み込み
	gate_mark_image = LoadGraph("Image/Mark/mark_2.png");
}

//---------------------------------------------------------------------------------
//	魂ゲージの処理
//---------------------------------------------------------------------------------
void Soul_Gage_Init()//魂ゲージの初期化処理
{
	//魂ゲージ
	soul_count = 0;

	//座標の初期設定
	soul_pos.x = 50;
	soul_pos.y = SCREEN_H / 2;

	//ゲージのサイズの初期設定
	soul_gage.x = soul_pos.x + 0;
	soul_gage.y = soul_pos.y + 150 * 2 - ((150.0f * 2.0f / SOUL_MAX) * soul_count);
	soul_gage.w = soul_pos.x + 30 * 2;
	soul_gage.h = soul_pos.y + 150 * 2;
}

void Soul_Gage_Update()//魂ゲージの更新処理
{
	//カウントがMAXになったらそれ以上増えないようにする処理
	if (soul_count >= (int)SOUL_MAX)
	{
		soul_count = (int)SOUL_MAX;
	}

	//座標の更新(上と同じ)
	soul_gage.y = soul_pos.y + 150 * 2 - ((150.0f * 2.0f / SOUL_MAX) * soul_count);
}

void Soul_Gage_Render()//魂ゲージの描画処理
{
	//魂ゲージの描画(中)
	DrawFillBox(soul_gage.x, soul_gage.y, soul_gage.w, soul_gage.h, GetColor(0, 255, 255));
	//魂ゲージの描画(枠)
	DrawBox(soul_pos.x + 0, soul_pos.y + 0, soul_gage.w, soul_gage.h, GetColor(255, 255, 255), FALSE);
}

//---------------------------------------------------------------------------------
//	ミニマップの処理
//---------------------------------------------------------------------------------
//void Mini_Map_Init()//ミニマップ初期化処理
//{
//	//ミニマップ用変数の初期化
//	camera_pos.x = -camera_x / 15;
//	camera_pos.y = -camera_y / 15;
//
//	mini_map_pos.x = (float)(SCREEN_W - (bg.w / 15) - 35);
//	mini_map_pos.y = 30.0f;
//}
//
//void Mini_Map_Update()//ミニマップの更新処理
//{
//	//ミニマップの座標設定
//	camera_pos.x = (float)(-camera_x / 15);
//	camera_pos.y = (float)(-camera_y / 15);
//}
//
//void Mini_Map_Render()//ミニマップの描画処理
//{
//
//	//四角
//	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
//	DrawFillBox(SCREEN_W -200, 0,SCREEN_W, SCREEN_H/4, GetColor(50, 50, 50));//白い四角
//	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 128);
//
//	//マップの文字列の描画
//	SetFontSize(30);//フォントサイズの変更
//	DrawString(mini_map_pos.x, mini_map_pos.y-30, "MAP", GetColor(243, 152, 29));
//	SetFontSize(0);//フォントサイズの変更を元に戻す
//
//	//カメラの四角
//	DrawLineBox(mini_map_pos.x + camera_pos.x,mini_map_pos.y + camera_pos.y,mini_map_pos.x + camera_pos.x + SCREEN_W / 15,mini_map_pos.y + camera_pos.y + SCREEN_H / 15,GetColor(255, 0, 0));//赤い四角
//
//	//プレイヤーの位置の丸
//	DrawCircle(mini_map_pos.x + player.pos.x / 15, mini_map_pos.y + player.pos.y / 15, 5, GetColor(255, 255, 0));
//
//	//背景の四角(移動限界)
//	DrawLineBox(mini_map_pos.x, mini_map_pos.y, 
//				mini_map_pos.x + bg.w / 15, mini_map_pos.y + bg.h / 15, GetColor(255, 255, 255));//白い四角
//}

//---------------------------------------------------------------------------------
//	時間の処理
//---------------------------------------------------------------------------------
void Time_Init()//時間の初期化処理
{
	//時間の初期化
	frame_count = 60; //フレーム
	seconds_count = 0;//秒
	minutes_count = 3;//分
}

void Time_Update()//時間の更新処理
{
	//フレーム数をカウント(時間)
	frame_count++;

	//秒数が60以上になったら
	if (seconds_count >= 60)
	{
		minutes_count++;	//分を増やす
		seconds_count = 0;	//秒数を0にする
	}

	//フレーム数が60以上なら
	if (frame_count >= 60)
	{
		seconds_count--;	//秒数を減らす
		frame_count = 0;	//フレームを０に戻す
	}

	//始めの分が0以上かつ秒が0から始まる時の処理
	if (seconds_count <= 0 && minutes_count >= 0)
	{
		seconds_count = 59;	//秒を59にする
		minutes_count--;	//分を１減らす
		frame_count = 0;	//フレームカウントを０にする
	}
	//分が０以下だったら秒数も０にする処理
	if (minutes_count < 0)
	{
		seconds_count = 0;
	}

	//時間がすべてなくなったら
	if (seconds_count <= 0 && minutes_count <= 0 && frame_count <= 0)
	{	//リザルト画面へ
		next_scene = RESULT;
		transition_1.Move_On();
	}
}

void Time_Render()//時間の描画処理
{
	//文字の横幅の取得
	str_w = GetDrawFormatStringWidthToHandle(Font_Handle(1), "%2d:%02d", minutes_count, seconds_count);
	//時間の描画
	DrawFormatStringToHandle((SCREEN_W / 2) - (str_w / 2), 15, GetColor(255, 255, 255), Font_Handle(1), "%2d:%02d", minutes_count, seconds_count);

	//画面の中心(縦軸)の描画
	//DrawLine(SCREEN_W / 2, 0, SCREEN_W / 2, SCREEN_H, GetColor(255, 255, 255));
}

//---------------------------------------------------------------------------------
//	スコアの処理
//---------------------------------------------------------------------------------
void Score_Init()
{
	//スコアの初期設定
	score_count = 0;
}

void Score_Render()
{
	//ブレンドモードの変更----------------------------------------
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 128);
	//円の描画(黒)
	DrawCircle(SCREEN_W - 70, -20, 170, GetColor(50, 50, 50));
	//円の描画(白線)
	DrawCircle(SCREEN_W - 70, -20, 170, GetColor(255, 255, 255), false);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);//----------------

	//フォントサイズの変更------
	SetFontSize(35);

	//文字の横幅の取得
	str_w = GetDrawFormatStringWidthToHandle(Font_Handle(1), "%4d", score_count);
	//スコアの描画
	DrawFormatStringToHandle((SCREEN_W - str_w) - 20, 50, GetColor(255, 255, 255), Font_Handle(1), "%4d", score_count);

	//文字の横幅の取得
	str_w = GetDrawStringWidthToHandle("スコア", -1, Font_Handle(1));
	//スコアの文字の描画
	DrawStringToHandle(SCREEN_W - str_w - 20, 0, "スコア", GetColor(255, 255, 255), Font_Handle(1));

	SetFontSize(0);//-----------
}

//---------------------------------------------------------------------------------
//	スコアの値を返す関数
//---------------------------------------------------------------------------------
int Score()
{
	//スコアの初期設定
	return score_count;
}

//---------------------------------------------------------------------------------
//	魔女の脱走したお知らせの処理
//---------------------------------------------------------------------------------
void Escape_Init()
{
	//魔女が脱走したかどうか
	escape_mode = false;
	//魔女の脱走したお知らせ画像の描画時間
	escape_frame = 0;
}

void Escape_Update()
{
	//スコアが500以上
	if (score_count >= 500)
	{
		//脱走していない状態
		if (escape_mode == false)
		{
			//描画する状態にする
			escape_frame = 60 * 2;
			//この処理をしない
			escape_mode = true;
		}
	}

	//描画時間を減らす
	escape_frame--;

	//描画時間を0以下にしない処理
	if (escape_frame <= 0)
	{
		escape_frame = 0;
	}
}

void Escape_Render()
{
	//描画時間が0より大きいなら
	if (escape_frame > 0)
	{
		//魔女の脱走したお知らせの描画
		DrawRotaGraph(SCREEN_W / 2, 150, 1.0f, 0.0f, escape_image, true);
	}
}

//---------------------------------------------------------------------------------
//	回復を落とす処理
//---------------------------------------------------------------------------------
void Heal_Init()
{
	//マウス座標の初期化
	mouse = { 0 };
	//円の座標の初期化(中の円)
	Attack_circle.x = SCREEN_W - 200 + (50 * 2);
	Attack_circle.y = SCREEN_H - (50 * 2);
	//半径の初期化
	Attack_circle_radius = 30;
}

void Heal_Update()
{
	//マウスをクリックしたとき
	if (CheckMouseInput())
	{
		//座標を取得
		mouse.x = GetMouseX();
		mouse.y = GetMouseY();
	}
}

void Heal_Render()
{
	//攻撃モードの変更ボタン用の円の描画
	DrawCircle(Attack_circle.x, Attack_circle.y, Attack_circle_radius, GetColor(255, 255, 255), TRUE);
}

//---------------------------------------------------------------------------------
//	ボスのHPの処理
//---------------------------------------------------------------------------------
void Boss_Hp_Render()
{
	//半透明にする
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 180);

	//ボスの番号によって描画を変える
	switch (Boss_Num())
	{
	case STAR:
		//文字列の幅の取得
		str_w = GetDrawStringWidth("星の魔女：スター", -1);
		//ボスの名前の文字列の描画
		DrawString((SCREEN_W / 2) - (str_w / 2), BOSS_HP_POS_2 - 20, "星の魔女：スター", GetColor(255, 255, 255));

		//ボスのHPゲージの描画
		DrawBox(BOSS_HP_POS_1, BOSS_HP_POS_2, ((BOSS_HP_POS_1 + BOSS_HP_SIZE) / boss_star.Max_Hp()) * boss_star.Hp() + BOSS_HP_POS_1, BOSS_HP_POS_2 + 20, GetColor(255, 50, 50), true);
		//ボスのHPゲージの白枠の描画
		DrawBox(BOSS_HP_POS_1 - 1, BOSS_HP_POS_2 - 1, (BOSS_HP_POS_1 * 2) + BOSS_HP_SIZE + 1, BOSS_HP_POS_2 + 20 + 1, GetColor(255, 255, 255), false);
		break;

	case LOVE:
		//文字列の幅の取得
		str_w = GetDrawStringWidth("愛の魔女：ラブ", -1);
		//ボスの名前の文字列の描画
		DrawString((SCREEN_W / 2) - (str_w / 2), BOSS_HP_POS_2 - 20, "愛の魔女：ラブ", GetColor(255, 255, 255));

		//ボスのHPゲージの描画
		DrawBox(BOSS_HP_POS_1, BOSS_HP_POS_2, ((BOSS_HP_POS_1 + BOSS_HP_SIZE) / boss_love.Max_Hp()) * boss_love.Hp() + BOSS_HP_POS_1, BOSS_HP_POS_2 + 20, GetColor(255, 50, 50), true);
		//ボスのHPゲージの白枠の描画
		DrawBox(BOSS_HP_POS_1 - 1, BOSS_HP_POS_2 - 1, (BOSS_HP_POS_1 * 2) + BOSS_HP_SIZE + 1, BOSS_HP_POS_2 + 20 + 1, GetColor(255, 255, 255), false);
		break;

	case CIRCLE:
		//文字列の幅の取得
		str_w = GetDrawStringWidth("食の魔女：サークル", -1);
		//ボスの名前の文字列の描画
		DrawString((SCREEN_W / 2) - (str_w / 2), BOSS_HP_POS_2 - 20, "食の魔女：サークル", GetColor(255, 255, 255));

		//ボスのHPゲージの描画
		DrawBox(BOSS_HP_POS_1, BOSS_HP_POS_2, ((BOSS_HP_POS_1 + BOSS_HP_SIZE) / boss_circle.Max_Hp()) * boss_circle.Hp() + BOSS_HP_POS_1, BOSS_HP_POS_2 + 20, GetColor(255, 50, 50), true);
		//ボスのHPゲージの白枠の描画
		DrawBox(BOSS_HP_POS_1 - 1, BOSS_HP_POS_2 - 1, (BOSS_HP_POS_1 * 2) + BOSS_HP_SIZE + 1, BOSS_HP_POS_2 + 20 + 1, GetColor(255, 255, 255), false);
		break;

	case KING:
		//文字列の幅の取得
		str_w = GetDrawStringWidth("王の魔女：キング", -1);
		//ボスの名前の文字列の描画
		DrawString((SCREEN_W / 2) - (str_w / 2), BOSS_HP_POS_2 - 20, "王の魔女：キング", GetColor(255, 255, 255));

		//ボスのHPゲージの描画
		DrawBox(BOSS_HP_POS_1, BOSS_HP_POS_2, ((BOSS_HP_POS_1 + BOSS_HP_SIZE) / boss_king.Max_Hp()) * boss_king.Hp() + BOSS_HP_POS_1, BOSS_HP_POS_2 + 20, GetColor(255, 50, 50), true);
		//ボスのHPゲージの白枠の描画
		DrawBox(BOSS_HP_POS_1 - 1, BOSS_HP_POS_2 - 1, (BOSS_HP_POS_1 * 2) + BOSS_HP_SIZE + 1, BOSS_HP_POS_2 + 20 + 1, GetColor(255, 255, 255), false);
		break;

	case PENALTY:
		//文字列の幅の取得
		str_w = GetDrawStringWidth("眠りの魔女：ペナルティ", -1);
		//ボスの名前の文字列の描画
		DrawString((SCREEN_W / 2) - (str_w / 2), BOSS_HP_POS_2 - 20, "眠りの魔女：ペナルティ", GetColor(255, 255, 255));

		//ボスのHPゲージの描画
		DrawBox(BOSS_HP_POS_1, BOSS_HP_POS_2, ((BOSS_HP_POS_1 + BOSS_HP_SIZE) / boss_penalty.Max_Hp()) * boss_penalty.Hp() + BOSS_HP_POS_1, BOSS_HP_POS_2 + 20, GetColor(255, 50, 50), true);
		//ボスのHPゲージの白枠の描画
		DrawBox(BOSS_HP_POS_1 - 1, BOSS_HP_POS_2 - 1, (BOSS_HP_POS_1 * 2) + BOSS_HP_SIZE + 1, BOSS_HP_POS_2 + 20 + 1, GetColor(255, 255, 255), false);
		break;
	}

	//不透明に戻す
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

//---------------------------------------------------------------------------------
//	ボスのいる方向の処理
//---------------------------------------------------------------------------------
//ボスのいる方向マークの初期化処理
void Boss_Direction_Init()
{
	mark_dir = 0.0f;		//ボスの方向
}

//ボスのいる方向マークの更新処理
void Boss_Direction_Update(Boss_Base& boss)
{
	//プレイヤーから見てボスの方向を取得
	mark_dir = Object_Point_To_Direction(Player_PosF(), boss.Pos(), mark_dir, ROT_SPEED);
}

//ボスのいる方向マークの描画処理
void Boss_Direction_Render()
{
	//ボスの方向の描画
	DrawRotaGraph(SCREEN_W - 100, SCREEN_H - 200, 1.0f, mark_dir, mark_image, true);
}

//---------------------------------------------------------------------------------
//	ゲートの方向を指す矢印の処理
//---------------------------------------------------------------------------------
void Gate_Mark_Init()//ゲートの方向を指す矢印の初期化処理
{
	//ゲートの方向
	gate_dir = 0;
}

void Gate_Mark_Update()//ゲートの方向を指す矢印の更新処理
{
	//プレイヤー座標
	Float_Pos player_pos = Player_PosF();

	//プレイヤー座標にカメラ座標の追加
	player_pos.x += camera_x;
	player_pos.y += camera_y;

	//プレイヤーから見てゲートの方向を取得
	gate_dir = Object_Point_To_Direction(player_pos, Gate_Pos(), gate_dir, ROT_SPEED);
}

void Gate_Mark_Render()//ゲートの方向を指す矢印の描画処理
{
	//カウントがMAXかつゲートと当たっていないなら
	if (soul_count >= (int)SOUL_MAX && Player_Gate_Hit() == false)
	{
		//ゲートの方向を指す矢印画像の描画
		DrawRotaGraph(Player_Pos_X() + camera_x, Player_Pos_Y() + camera_y, 1.0f, gate_dir, gate_mark_image, true);

		////ゲートの方向に向かえの文字列の描画
		//int str_nam = GetDrawStringWidthToHandle("魂がいっぱいになった！", -1, Font_Handle(0));
		//DrawStringToHandle(SCREEN_W / 2 - str_nam / 2, Player_Pos_Y() + camera_y + 30, "魂がいっぱいになった！", GetColor(255, 255, 255), Font_Handle[2], true);

		//str_nam = GetDrawStringWidthToHandle("ゲートへ向かえ！", -1, Font_Handle(0));
		//DrawStringToHandle(SCREEN_W / 2 - str_nam / 2, Player_Pos_Y() + camera_y, "ゲートへ向かえ！", GetColor(255, 255, 255), Font_Handle[2], true);
	}
}