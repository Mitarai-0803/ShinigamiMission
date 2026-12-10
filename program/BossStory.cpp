#include "BossStory.h"
#include "One_Line_Char_Draw.h"
#include "Story.h"
#include "Boss.h"
#include "Player.h"
#include "Background.h"
#include "Main.h"
#include "Random.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	グローバル変数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	float boss_pos_y;		//ボス座標
	float player_pos_y;		//プレイヤー座標
	float boss_move_rot;	//ボス座標を動かすための角度
	float player_move_rot;	//プレイヤー座標を動かすための角度
	bool  draw_mode;		//描画をするか
	bool  draw_text_mode;	//描画用テキストを変更するか
	int   frame_cout;		//フレームカウント
	int   boss_banner_2_x[BANNER_MAX];	//ボス出現のバナー2のX座標

	//出力文字列
	const char* boss_star_text[LINE_MAX] = {
		"そこどいてくれるかしら？",
		"私はまだ死ねないのよ、やるべきことがあるの",
		"わかったらそこをどきなさい！",
	};

	const char* boss_love_text[LINE_MAX] = {
		"そこどいてくれるかにゃ？",
		"まだまだやりたいことがあるのにゃ！",
		"わかったらそこをどけにゃ！",
	};

	const char* boss_circle_text[LINE_MAX] = {
		"そこどいてくれる？",
		"僕まだ食べたいものいっぱいあるんだ！",
		"だから僕は外に出るの！",
	};

	const char* boss_king_text[LINE_MAX] = {
		"そこをどいてくれないか？",
		"私を待ってくれている人がいるんだ",
		"わかったらそこをどけ！",
	};

	const char* boss_penalty_text[LINE_MAX] = {
		"...そこどいてくれない？",
		"私天気のいい外で寝たいんだけど...",
		"どかないなら力ずくで行くよ...",
	};
}

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
Story story_text;	//ストーリーテキスト
Image boss_icon[5];	//ボスのアイコン
Image boss_banner_1;//ボス出現のバナー1
Image boss_banner_2[BANNER_MAX];//ボス出現のバナー2

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Boss_Story_Init()//初期化処理
{
	//描画用テキストを変更するか
	draw_text_mode = true;

	//フレームカウント
	frame_cout = 0;

	//ボス出現のバナー2のX座標
	boss_banner_2_x[0] = 0;
	boss_banner_2_x[1] = -SCREEN_W;
}

void Boss_Story_Update()//更新処理
{
	//描画用テキストを変更する状態なら
	if (draw_text_mode)
	{
		//ストーリテキストの初期化
		story_text.Init(boss_star_text, boss_icon[Boss_Num()].Handle());

		//描画用テキストを変更しない状態にする
		draw_text_mode = false;
	}

	//ストーリテキストの更新処理
	story_text.Update();

	//座標を動かすための角度を足していく
	boss_move_rot += GetRandomF(1.0f, 5.0f);
	player_move_rot += 2.5f;

	//プレイヤー座標
	boss_pos_y = 10.0f * sinf(TO_RADIAN(boss_move_rot));
	player_pos_y = 10.0f * sinf(TO_RADIAN(player_move_rot));

	//描画が終わったら
	if (story_text.Draw_Text_Max())
	{
		//フレームカウント
		frame_cout++;
	}

	//ボスバナー2が端まで行ったら
	for (int i = 0; i < BANNER_MAX; i++)
	{
		//右に移動させる処理
		boss_banner_2_x[i] += 3;

		//左に戻す処理
		if (boss_banner_2_x[i] >= +SCREEN_W)
		{
			boss_banner_2_x[i] = -SCREEN_W;
		}
	}
}

void Boss_Story_Render()//描画処理
{
	//ストーリーテキストの描画
	story_text.Render(player_pos_y);

	//ボスの描画
	DrawRotaGraphF(SCREEN_W / 2.0f, SCREEN_H / 2.0f - 200.0f + boss_pos_y, 0.4f, 0.0f, Boss_Handle(Boss_Num()), true);

	//プレイヤーの描画
	DrawRotaGraphF(SCREEN_W / 2.0f, SCREEN_H / 2.0f + 100.0f + player_pos_y, PLAYER_IMAGE_SCALE, 0.0f, Player_Handle(1), TRUE);

	//ボスバナー1の描画
	DrawRotaGraphF(SCREEN_W / 2.0f, SCREEN_H / 2.0f, 0.5f, 0.0f, boss_banner_1.Handle(), TRUE);

	//ボスバナー2の描画
	for (int i = 0; i < BANNER_MAX; i++)
	{
		DrawRotaGraphF(boss_banner_2_x[i], SCREEN_H / 2.0f, 1.0f, 0.0f, boss_banner_2[i].Handle(), TRUE);
	}
}

void Boss_Story_Exit()
{
	//ボスアイコン
	for (int i = 0; i < 5; i++)
	{
		boss_icon[i].~Image();
	}

	//ボスのバナー
	boss_banner_1.~Image();
	for (int i = 0; i < BANNER_MAX; i++)
	{
		boss_banner_2[i].~Image();
	}
}

void Boss_Story_Load_Image()//画像読み込み処理
{
	//ボスアイコン画像の読み込み
	for (int i = 0; i < 5; i++)
	{
		char path[100];
		sprintf_s(path, "Image/Boss/Bossboss_icon/boss_boss_icon (%d).png", i + 1);
		boss_icon[i].Init(path);
	}

	//ボスのバナー画像の読み込み
	boss_banner_1.Init("Image/Ui/boss_banner_1.png");

	//ボスのバナー画像の読み込み
	for (int i = 0; i < BANNER_MAX; i++)
	{
		boss_banner_2[i].Init("Image/Ui/boss_banner_2.png");
	}
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
