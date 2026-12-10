#include "Main.h"
#include "Game.h"
#include "Hit.h"
#include "Player_Attack.h"
#include "Struct.h"	 
#include "Player.h"	 
#include "Shot_Base.h"
#include "Random.h"
#include "Boss_Base.h"
#include "Background.h"
#include "Boss.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern int			scene_mode;	 //シーン番号
extern Player		player;		 //プレイヤー
extern Shot_Base	shot[SHOT_MAX];//攻撃１の座標,角度,モード
extern Boss_Star	boss_star;	 //ボス1
extern Boss_Love	boss_love;	 //ボス2
extern Boss_Circle  boss_circle; //ボス3
extern Boss_King    boss_king;	 //ボス4
extern Boss_Penalty boss_penalty;//ボス5

//---------------------------------------------------------------------------------
//	変数
//---------------------------------------------------------------------------------
namespace
{
	int shot_num;		//何番目の攻撃か
	int frame_count;	//フレームカウント
}

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Player_Attack_Init()//初期化処理
{
	//0番目の攻撃から始めます
	shot_num = 0;
	//フレームカウント
	frame_count = 0;

	for (int i = 0; i < SHOT_MAX; i++)
	{
		//弾の初期化
		shot[i].Init(player.Pos_X(), player.Pos_Y());
	}
}

void Player_Attack_Update()//更新処理
{
	//フレームをカウント
	frame_count++;

	//ゲートとプレイヤーが当たっていないときまたはボス戦の時
	if (Player_Gate_Hit() == false|| scene_mode == BOSS)
	{
		//5フレームごとに
		if (frame_count % 5 == 0)
		{
			//攻撃(上)
			shot[shot_num].mode_ = MODE_MOVE;			//攻撃は動く状態にします
			//プレイヤーの座標と向きに合わせる
			shot[shot_num].Set_Pos_Rot(player.Pos_X(), player.Pos_Y(), player.Rot() - 20);
			shot_num++;									 //次の番号にする
			if (shot_num >= SHOT_MAX)					 //攻撃の最後まで行ったら
			{
				shot_num = 0;							 //最初から
			}

			//攻撃(中)
			shot[shot_num].mode_ = MODE_MOVE;			//攻撃は動く状態にします
			//プレイヤーの座標と向きに合わせる
			shot[shot_num].Set_Pos_Rot(player.Pos_X(), player.Pos_Y(), player.Rot());
			shot_num++;									 //次の番号にする
			if (shot_num >= SHOT_MAX)					 //攻撃の最後まで行ったら
			{
				shot_num = 0;							 //最初から
			}

			//攻撃(下)
			shot[shot_num].mode_ = MODE_MOVE;			//攻撃は動く状態にします
			//プレイヤーの座標と向きに合わせる
			shot[shot_num].Set_Pos_Rot(player.Pos_X(), player.Pos_Y(), player.Rot() + 20);
			shot_num++;									 //次の番号にする
			if (shot_num >= SHOT_MAX)					 //攻撃の最後まで行ったら
			{
				shot_num = 0;							 //最初から
			}

			//カウントを0にリセット
			frame_count = 0;
		}
	}

	for (int i = 0; i < SHOT_MAX; i++)
	{
		//ボス戦の時
		if (scene_mode == BOSS)
		{
			//画面外でも当たるように
			shot[i].Update(
				(player.Pos_X() / 100.0f) + camera_x,
				(player.Pos_Y() / 100.0f) + camera_y,
				Bg_W(),
				Bg_H(),
				SHOT_SPEED);

			//ボスのHPが0だったら
			if (
				boss_star   .Hp() <= 0 ||
				boss_love   .Hp() <= 0 ||
				boss_circle .Hp() <= 0 ||
				boss_king   .Hp() <= 0 ||
				boss_penalty.Hp() <= 0
				)
			{
				//すべての弾を止める
				shot[i].mode_ = MODE_WAIT;
			}
		}
		else//そうじゃなければ
		{
			//画面内にいる敵にしか当たらないようにする
			shot[i].Update(0.0f, 0.0f, SCREEN_W, SCREEN_H, SHOT_SPEED);
		}
	}
}

void Player_Attack_Render()//描画処理
{
	//弾の描画処理
	for (int i = 0; i < SHOT_MAX; i++)
	{
		shot[i].Render(GetRandomI(0, SHOT_IMAGE_MAX - 1));
	}
}

void Player_Attack_Exit()//終了処理
{
	for (int i = 0; i < SHOT_MAX; i++)
	{
		shot[i].~Shot_Base();
	}
}

void Player_Attack_Image_Load()//画像の読み込み処理
{
	for (int i = 0; i < SHOT_MAX; i++)
	{
		//弾の画像の読み込み
		shot[i].Image_Load("Image/shot/shot (%d).png", SHOT_IMAGE_MAX);
		//弾の初期化
		shot[i].Init(player.Pos_X(), player.Pos_Y());
	}
}
