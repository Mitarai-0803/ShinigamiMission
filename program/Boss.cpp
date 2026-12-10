 
#include "Boss.h"
#include "Boss_Shot.h"
#include "Game.h"
#include "Main.h"
#include "Player.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern Boss_Shot boss_shot[BOSS_SHOT_MAX];	//ボスの弾

//---------------------------------------------------------------------------------
//	グローバル変数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	int frame_count; //フレームカウント
	int boss_num;	 //ボスの番号
}

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
Boss_Star	 boss_star;	  //ボス1
Boss_Love	 boss_love;	  //ボス2
Boss_Circle  boss_circle; //ボス3
Boss_King    boss_king;	  //ボス4
Boss_Penalty boss_penalty;//ボス5

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Boss_Init()//初期化処理
{
	boss_num = 0;//ボスの番号

	Boss_Shot_Init();//ボスの弾の初期化処理

	//ボスの初期化
	boss_star	.Init(300, 500 , 0.4f);//ボス1
	boss_love	.Init(300, 1500, 0.4f);//ボス2
	boss_circle	.Init(300, 3000, 0.4f);//ボス3
	boss_king	.Init(300, 4000, 0.4f);//ボス4
	boss_penalty.Init(300, 5000, 0.4f);//ボス5
}

void Boss_Update()//更新処理
{
	switch (boss_num)
	{
	case STAR:
		boss_star.Update();
		break;

	case LOVE:
		boss_love.Update();
		break;

	case CIRCLE:
		boss_circle.Update();
		break;

	case KING:
		boss_king.Update();
		break;

	case PENALTY:
		boss_penalty.Update();
		break;
	}

	Boss_Shot_Upddate();//ボスの弾の更新処理
}

void Boss_Render()//描画処理
{
	switch (boss_num)
	{
	case STAR:
		boss_star.Render();
		break;

	case LOVE:
		boss_love.Render();
		break;

	case CIRCLE:
		boss_circle.Render();
		break;

	case KING:
		boss_king.Render();
		break;

	case PENALTY:
		boss_penalty.Render();
		break;
	}
}

void Boss_Exit()//終了処理
{
	boss_star   .~Boss_Star();		//ボス1
	boss_love   .~Boss_Love();		//ボス2
	boss_circle .~Boss_Circle();	//ボス3
	boss_king   .~Boss_King();		//ボス4
	boss_penalty.~Boss_Penalty();	//ボス5
	Boss_Shot_Exit();			    //ボスの弾
}

void Boss_Image_Load()//画像の読み込み処理
{
	boss_star	.Image_Load("Image/Boss/boss_1.png");
	boss_love	.Image_Load("Image/Boss/boss_2.png");
	boss_circle	.Image_Load("Image/Boss/boss_3.png");
	boss_king	.Image_Load("Image/Boss/boss_4.png");
	boss_penalty.Image_Load("Image/Boss/boss_5.png");
}

void Set_Boss_Num(int num) //ボス番号を設定する
{
	boss_num= num;
}

int Boss_Num()
{
	return boss_num;//ボスの番号
}

int Boss_Handle(int image_num) //画像番号を返す
{
	switch (image_num)
	{
	case STAR:
		return boss_star.Handle();
		break;

	case LOVE:
		return boss_love.Handle();
		break;

	case CIRCLE:
		return boss_circle.Handle();
		break;

	case KING:
		return boss_king.Handle();
		break;

	case PENALTY:
		return boss_penalty.Handle();
		break;
	}
}

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
//ボス1
void Boss_Star::Atttack()//攻撃処理
{
	//攻撃処理
	switch (move_mode_)
	{
	case STOP://止まる
		Star_Shot_Update_1();
		break;

	case LEFT_MOVE://左に移動
		Star_Shot_Update_2();
		break;

	case RIGHT_MOVE://右に移動
		Star_Shot_Update_3();
		break;

	case CENTER_MOVE://中央
		Star_Shot_Update_4();
		break;
	}

	Boss_Shot_Upddate();
}

void Boss_Star::Atttack_Render()//攻撃の描画処理
{
	Boss_Shot_Render(boss_star);
}

//ボス2
void Boss_Love::Atttack()//攻撃処理
{
	//攻撃処理
	switch (move_mode_)
	{
	case STOP://止まる
		Love_Shot_Update_1();
		break;

	case LEFT_MOVE://左に移動
		Love_Shot_Update_2();
		break;

	case RIGHT_MOVE://右に移動
		Love_Shot_Update_3();
		break;

	case CENTER_MOVE://中央
		Love_Shot_Update_4();
		break;
	}

	Boss_Shot_Upddate();
}
void Boss_Love::Atttack_Render()//攻撃の描画処理
{
	Boss_Shot_Render(boss_love);//弾
}

//ボス3
void Boss_Circle::Atttack()//攻撃処理
{
	//攻撃処理
	switch (move_mode_)
	{
	case STOP://止まる
		Circle_Shot_Update_1();
		break;

	case LEFT_MOVE://左に移動
		Circle_Shot_Update_2();
		break;

	case RIGHT_MOVE://右に移動
		Circle_Shot_Update_3();
		break;

	case CENTER_MOVE://中央
		Circle_Shot_Update_4();
		break;
	}
}
void Boss_Circle::Atttack_Render()//攻撃の描画処理
{
	Boss_Shot_Render(boss_circle);//弾
}

//ボス4
void Boss_King::Atttack()//攻撃処理
{
	//攻撃処理
	switch (move_mode_)
	{
	case STOP://止まる
		King_Shot_Update_1();
		break;

	case LEFT_MOVE://左に移動
		King_Shot_Update_2();
		break;

	case RIGHT_MOVE://右に移動
		King_Shot_Update_3();
		break;

	case CENTER_MOVE://中央
		King_Shot_Update_4();
		break;
	}
}
void Boss_King::Atttack_Render()//攻撃の描画処理
{
	Boss_Shot_Render(boss_king);//弾
}

//ボス5
void Boss_Penalty::Atttack()//攻撃処理
{
	switch (move_mode_)
	{
	case STOP://止まる
		Penaltty_Shot_Update_1();
		break;

	case LEFT_MOVE://左に移動
		Penaltty_Shot_Update_2();
		break;

	case RIGHT_MOVE://右に移動
		Penaltty_Shot_Update_3();
		break;

	case CENTER_MOVE://中央
		Penaltty_Shot_Update_4();
		break;
	}
}
void Boss_Penalty::Atttack_Render()//攻撃の描画処理
{
	Boss_Shot_Render(boss_penalty);//弾
}