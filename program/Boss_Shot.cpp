#include "Background.h"
#include "Boss.h"
#include "Boss_Shot.h"
#include "Game.h"
#include "Main.h"
#include <stdio.h>
#include "Player.h"
#include "Random.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern Player		player;		 //プレイヤー
extern Boss_Star	boss_star;	 //ボス1
extern Boss_Love	boss_love;	 //ボス2
extern Boss_Circle  boss_circle; //ボス3
extern Boss_King    boss_king;	 //ボス4
extern Boss_Penalty boss_penalty;//ボス5

//---------------------------------------------------------------------------------
//	グローバル変数
//---------------------------------------------------------------------------------
bool init_mode;//弾の画像の再読み込みをするか

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	float rot;		  //飛ばす方向
	int   frame_count;//フレームカウント
	int   shot_num;	  //何番目の弾か
	bool  rot_mode;	  //弾の方向
}
//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
Boss_Shot boss_shot[BOSS_SHOT_MAX];//ボスの弾

//---------------------------------------------------------------------------------
//	関数(それぞれボス毎にコメントで分割)
//---------------------------------------------------------------------------------
void Boss_Shot_Init()//初期化処理
{
	frame_count = 0;	//フレームカウント
	rot			= 0.0f;	//飛ばす方向
	shot_num	= 0;	//何番目の弾か
	rot_mode	= LEFT;	//弾の方向
	init_mode	= false;//弾の画像の再読み込みをするか

	//ボスの番号によって初期化を変える
	switch (Boss_Num())
	{
	case STAR:
		for (int i = 0; i < BOSS_SHOT_MAX; i++)
		{
			boss_shot[i].Init(boss_star.Pos_X(), boss_star.Pos_Y());
			boss_shot[i].Image_Load("Image/Boss_Shot/Boss_1/shot (%d).png", BOSS_SHOT_IMAGE_MAX);
		}
		break;

	case LOVE:
		for (int i = 0; i < BOSS_SHOT_MAX; i++)
		{
			boss_shot[i].Init(boss_love.Pos_X(), boss_love.Pos_Y());
			boss_shot[i].Image_Load("Image/Boss_Shot/Boss_2/shot (%d).png", BOSS_SHOT_IMAGE_MAX);
		}
		break;

	case CIRCLE:
		for (int i = 0; i < BOSS_SHOT_MAX; i++)
		{
			boss_shot[i].Init(boss_circle.Pos_X(), boss_circle.Pos_Y());
			boss_shot[i].Image_Load("Image/Boss_Shot/Boss_3/shot (%d).png", BOSS_SHOT_IMAGE_MAX);
		}
		break;

	case KING:
		for (int i = 0; i < BOSS_SHOT_MAX; i++)
		{
			boss_shot[i].Init(boss_king.Pos_X(), boss_king.Pos_Y());
			boss_shot[i].Image_Load("Image/Boss_Shot/Boss_4/shot (%d).png", BOSS_SHOT_IMAGE_MAX);
		}
		break;

	case PENALTY:
		for (int i = 0; i < BOSS_SHOT_MAX; i++)
		{
			boss_shot[i].Init(boss_penalty.Pos_X(), boss_penalty.Pos_Y());
			boss_shot[i].Image_Load("Image/Boss_Shot/Boss_5/shot (%d).png", BOSS_SHOT_IMAGE_MAX);
		}
		break;
	}
}

void Boss_Shot_Upddate()//更新処理
{
	if (init_mode)
	{
		switch (Boss_Num())
		{
		case STAR:
			for (int i = 0; i < BOSS_SHOT_MAX; i++)
			{
				boss_shot[i].Init(boss_star.Pos_X(), boss_star.Pos_Y());
				boss_shot[i].Image_Load("Image/Boss_Shot/Boss_1/shot (%d).png", BOSS_SHOT_IMAGE_MAX);
			}
			break;

		case LOVE:
			for (int i = 0; i < BOSS_SHOT_MAX; i++)
			{
				boss_shot[i].Init(boss_love.Pos_X(), boss_love.Pos_Y());
				boss_shot[i].Image_Load("Image/Boss_Shot/Boss_2/shot (%d).png", BOSS_SHOT_IMAGE_MAX);
			}
			break;

		case CIRCLE:
			for (int i = 0; i < BOSS_SHOT_MAX; i++)
			{
				boss_shot[i].Init(boss_circle.Pos_X(), boss_circle.Pos_Y());
				boss_shot[i].Image_Load("Image/Boss_Shot/Boss_3/shot (%d).png", BOSS_SHOT_IMAGE_MAX);
			}
			break;

		case KING:
			for (int i = 0; i < BOSS_SHOT_MAX; i++)
			{
				boss_shot[i].Init(boss_king.Pos_X(), boss_king.Pos_Y());
				boss_shot[i].Image_Load("Image/Boss_Shot/Boss_4/shot (%d).png", BOSS_SHOT_IMAGE_MAX);
			}
			break;

		case PENALTY:
			for (int i = 0; i < BOSS_SHOT_MAX; i++)
			{
				boss_shot[i].Init(boss_penalty.Pos_X(), boss_penalty.Pos_Y());
				boss_shot[i].Image_Load("Image/Boss_Shot/Boss_5/shot (%d).png", BOSS_SHOT_IMAGE_MAX);
			}
			break;
		}
		init_mode = false;
	}

	for (int i = 0; i < BOSS_SHOT_MAX; i++)
	{
		//画面外でも当たるように
		boss_shot[i].Update(
			(player.Pos_X() / 100.0f) + camera_x, (player.Pos_Y() / 100.0f) + camera_y,
			Bg_W(), Bg_H(),
			BOSS_SHOT_SPEED
		);
	}
}

void Boss_Shot_Render(Boss_Base& boss_momde)//描画処理
{
	for (int i = 0; i < BOSS_SHOT_MAX; i++)
	{
		switch (boss_momde.Mode())
		{
		case STOP://止まる
			boss_shot[i].Render(1);
			break;

		case LEFT_MOVE://左に移動
			boss_shot[i].Render(2);
			break;

		case RIGHT_MOVE://右に移動
			boss_shot[i].Render(3);
			break;

		case CENTER_MOVE://中央
			boss_shot[i].Render(4);
			break;
		}
	}
}

void Boss_Shot_Exit()//終了処理
{
	//ボスの弾の消去
	for (int i = 0; i < BOSS_SHOT_MAX; i++)
	{
		boss_shot[i].~Boss_Shot();
	}
}

//---------------------------------------------------------------------------------
//	ボス1
//---------------------------------------------------------------------------------
void Star_Shot_Update_1()
{
	//フレームをカウント
	frame_count++;

	//弾の方向の角度を45度にする処理
	rot = 45;

	//30フレームごとに
	if (frame_count % 30 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_star.Pos_X(),//X座標
			boss_star.Pos_Y(),//Y座標
			rot);   	      //角度
		//攻撃
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_star.Pos_X(),//X座標
			boss_star.Pos_Y(),//Y座標
			rot * 3);   	  //角度
		//攻撃
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

void Star_Shot_Update_2()//更新処理
{
	//フレームをカウント
	frame_count++;

	//弾の方向の角度を0～90度にする処理
	rot = GetRandomI(0, 90);

	//50フレームごとに
	if (frame_count % 50 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_star.Pos_X(),//X座標
			boss_star.Pos_Y(),//Y座標
			rot);	   		  //角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_star.Pos_X(),//X座標
			boss_star.Pos_Y(),//Y座標
			rot - 30);	   	  //角度
		//攻撃2
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_star.Pos_X(),//X座標
			boss_star.Pos_Y(),//Y座標
			rot + 30);   	  //角度
		//攻撃3
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

void Star_Shot_Update_3()//更新処理
{
	//フレームをカウント
	frame_count++;

	//弾の方向の角度を90度にする処理
	rot = 90;

	//50フレームごとに
	if (frame_count % 50 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_star.Pos_X(),//X座標
			boss_star.Pos_Y(),//Y座標
			rot);	   		  //角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_star.Pos_X(),//X座標
			boss_star.Pos_Y(),//Y座標
			rot - 30);	   	  //角度
		//攻撃2
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_star.Pos_X(),//X座標
			boss_star.Pos_Y(),//Y座標
			rot + 30);   	  //角度
		//攻撃3
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

void Star_Shot_Update_4()//更新処理
{
	//フレームをカウント
	frame_count++;

	//弾の方向の処理
	if (rot_mode == LEFT)
	{
		//角度を増やす
		rot += BOSS_SHOT_ROT_SPEED;
	}
	else if (rot_mode == RIGHT)
	{
		//角度を減らす
		rot -= BOSS_SHOT_ROT_SPEED;
	}

	//180以上になったら
	if (rot >= 180.0f + 45.0f)
	{
		//弾方向を反対側にする
		rot_mode = RIGHT;
	}
	//0以下になったら
	else if (rot <= -45.0f)
	{
		//弾方向を反対側にする
		rot_mode = LEFT;
	}

	//5フレームごとに
	if (frame_count % 5 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_star.Pos_X(),//X座標
			boss_star.Pos_Y(),//Y座標
			rot);	   		  //角度

		//攻撃
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

//---------------------------------------------------------------------------------
//	ボス2
//---------------------------------------------------------------------------------
void Love_Shot_Update_1()
{
	//フレームをカウント
	frame_count++;

	//弾の方向の処理
	if (rot_mode == LEFT)
	{
		//角度を左の方向にする
		rot = 90.0f + 45.0f;
	}
	else if (rot_mode == RIGHT)
	{
		//角度を右の方向にする
		rot = 90.0f - 45.0f;
	}

	//40フレームごとに
	if (frame_count % 40 == 0)
	{
		//左向きなら
		if (rot_mode == LEFT)
		{
			//右向きにする
			rot_mode = RIGHT;
		}
		//右向きなら
		else if (rot_mode == RIGHT)
		{
			//左向きにする
			rot_mode = LEFT;
		}
	}

	//40フレームごとに
	if (frame_count % 40 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_love.Pos_X(),//X座標
			boss_love.Pos_Y(),//Y座標
			rot + 20.0f);	  //角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_love.Pos_X(),//X座標
			boss_love.Pos_Y(),//Y座標
			rot + 10.0f);	  //角度
		//攻撃2
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_love.Pos_X(),//X座標
			boss_love.Pos_Y(),//Y座標
			rot);   		  //角度
		//攻撃3
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_love.Pos_X(),//X座標
			boss_love.Pos_Y(),//Y座標
			rot - 10.0f);	  //角度
		//攻撃4
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_love.Pos_X(),//X座標
			boss_love.Pos_Y(),//Y座標
			rot - 20.0f); 	  //角度
		//攻撃5
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

void Love_Shot_Update_2()
{
	//フレームをカウント
	frame_count++;

	//弾の方向の処理
	if (rot_mode == LEFT)
	{
		//角度を増やす
		rot += BOSS_SHOT_ROT_SPEED;
	}
	else if (rot_mode == RIGHT)
	{
		//角度を減らす
		rot -= BOSS_SHOT_ROT_SPEED;
	}

	//100度以上になったら
	if (rot >= 90.0f + 20.0f)
	{
		//弾方向を反対側にする
		rot_mode = RIGHT;
	}
	//80度以下になったら
	else if (rot <= 90.0f - 20.0f)
	{
		//弾方向を反対側にする
		rot_mode = LEFT;
	}

	//20フレームごとに
	if (frame_count % 20 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_love.Pos_X(),//X座標
			boss_love.Pos_Y(),//Y座標
			rot);   		  //角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_love.Pos_X(),//X座標
			boss_love.Pos_Y(),//Y座標
			rot);   		  //角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

void Love_Shot_Update_3()
{
	//フレームをカウント
	frame_count++;

	//弾の方向の処理
	rot = 90.0f + 45.0f;

	//20フレームごとに
	if (frame_count % 20 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_love.Pos_X(),//X座標
			boss_love.Pos_Y(),//Y座標
			rot + 45.0f);   	  //角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_love.Pos_X(),//X座標
			boss_love.Pos_Y(),//Y座標
			rot);   		  //角度
		//攻撃2
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_love.Pos_X(),//X座標
			boss_love.Pos_Y(),//Y座標
			rot - 45.0f);   	  //角度
		//攻撃3
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

void Love_Shot_Update_4()
{
	//フレームをカウント
	frame_count++;

	//弾の方向の処理
	rot = 90;

	//20フレームごとに
	if (frame_count % 20 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_love.Pos_X(),//X座標
			boss_love.Pos_Y(),//Y座標
			rot + 90); 		  //角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_love.Pos_X(),//X座標
			boss_love.Pos_Y(),//Y座標
			rot);   		  //角度
		//攻撃2
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_love.Pos_X(),//X座標
			boss_love.Pos_Y(),//Y座標
			rot - 90); 		  //角度
		//攻撃3
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

//---------------------------------------------------------------------------------
//	ボス3
//---------------------------------------------------------------------------------
void Circle_Shot_Update_1()
{
	//フレームをカウント
	frame_count++;

	//弾の方向の処理
	rot = GetRandomI(0, 180);

	//15フレームごとに
	if (frame_count % 15 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_circle.Pos_X(),//X座標
			boss_circle.Pos_Y(),//Y座標
			rot);		 		//角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

void Circle_Shot_Update_2()
{
	//フレームをカウント
	frame_count++;

	//弾の方向の処理
	rot = GetRandomI(0, 180);

	//30フレームごとに
	if (frame_count % 30 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_circle.Pos_X(),//X座標
			boss_circle.Pos_Y(),//Y座標
			rot + 40);		    //角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_circle.Pos_X(),//X座標
			boss_circle.Pos_Y(),//Y座標
			rot);		 		//角度
		//攻撃2
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_circle.Pos_X() - 15.0f,//X座標
			boss_circle.Pos_Y() - 15.0f,//Y座標
			rot - 40);		 		  //角度
		//攻撃3
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

void Circle_Shot_Update_3()
{
	//フレームをカウント
	frame_count++;

	//弾の方向の処理
	rot = GetRandomI(0, 180);

	//30フレームごとに
	if (frame_count % 30 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_circle.Pos_X() + 15.0f,//X座標
			boss_circle.Pos_Y() + 15.0f,//Y座標
			rot + 40);		    //角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_circle.Pos_X(),//X座標
			boss_circle.Pos_Y(),//Y座標
			rot);		 		//角度
		//攻撃2
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_circle.Pos_X() - 15.0f,//X座標
			boss_circle.Pos_Y() - 15.0f,//Y座標
			rot);		 		  //角度
		//攻撃3
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

void Circle_Shot_Update_4()
{
	//フレームをカウント
	frame_count++;

	//弾の方向の処理
	rot = GetRandomI(0, 180);

	//30フレームごとに
	if (frame_count % 30 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_circle.Pos_X() + 15.0f,//X座標
			boss_circle.Pos_Y() + 15.0f,//Y座標
			rot + 40);		    //角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_circle.Pos_X()+30.0f,//X座標
			boss_circle.Pos_Y()+30.0f,//Y座標
			rot);		 		//角度
		//攻撃2
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_circle.Pos_X() - 15.0f,//X座標
			boss_circle.Pos_Y() - 15.0f,//Y座標
			rot);		 		  //角度
		//攻撃3
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

//---------------------------------------------------------------------------------
//	ボス4
//---------------------------------------------------------------------------------
void King_Shot_Update_1()
{
	//フレームをカウント
	frame_count++;

	//フレームをカウント
	frame_count++;

	//弾の方向の角度を0～180度にする処理
	rot = GetRandomI(180);

	//50フレームごとに
	if (frame_count % 50 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_king.Pos_X() - 150.0f,//X座標
			boss_king.Pos_Y() - 150.0f,//Y座標
			rot);   				 //角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_king.Pos_X(),//X座標
			boss_king.Pos_Y(),//Y座標
			rot);   		  //角度
		//攻撃2
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_king.Pos_X() + 150.0f,//X座標
			boss_king.Pos_Y() - 150.0f,//Y座標
			rot);   				  //角度
		//攻撃3
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

void King_Shot_Update_2()
{
	//フレームをカウント
	frame_count++;

	//弾の方向の角度を0～180度にする処理
	rot = GetRandomI(180);

	//50フレームごとに
	if (frame_count % 50 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_king.Pos_X() - 150.0f,//X座標
			boss_king.Pos_Y() - 150.0f,//Y座標
			rot);   				 //角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_king.Pos_X(),//X座標
			boss_king.Pos_Y(),//Y座標
			rot);   		  //角度
		//攻撃2
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_king.Pos_X() + 150.0f,//X座標
			boss_king.Pos_Y() - 150.0f,//Y座標
			rot);   				  //角度
		//攻撃3
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_king.Pos_X(),		   //X座標
			boss_king.Pos_Y() - 250.0f,//Y座標
			rot);   				   //角度
		//攻撃4
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

void King_Shot_Update_3()
{
	//フレームをカウント
	frame_count++;

	//弾の方向の角度を45度にする処理
	rot += 45;

	//20フレームごとに
	if (frame_count % 20 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_king.Pos_X(),//X座標
			boss_king.Pos_Y(),//Y座標
			rot);   	  //角度
		//攻撃
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			boss_king.Pos_X(),//X座標
			boss_king.Pos_Y(),//Y座標
			rot * 3);   	  //角度
		//攻撃
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}

void King_Shot_Update_4()
{
	//フレームをカウント
	frame_count++;

	//弾の方向の角度を90度にする処理
	rot = 90;

	//20フレームごとに
	if (frame_count % 20 == 0)
	{
		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			(Bg_W() / 2.0f) - BOSS_RIGHT,//X座標
			boss_king.Pos_Y(),				//Y座標
			rot - 45.0f);   				//角度
		//攻撃1
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//ボスの座標と向きに合わせる
		boss_shot[shot_num].Set_Pos_Rot(
			(Bg_W() / 2.0f) + BOSS_LEFT,//X座標
			boss_king.Pos_Y(),			   //Y座標
			rot + 45.0f);				   //角度
		//攻撃2
		boss_shot[shot_num].mode_ = MODE_MOVE;		 //攻撃は動く状態にします
		shot_num++;									 //次の番号にする
		if (shot_num >= BOSS_SHOT_MAX)				 //攻撃の最後まで行ったら
		{
			shot_num = 0;							 //最初から
		}

		//カウントを0にリセット
		frame_count = 0;
	}
}


//---------------------------------------------------------------------------------
//	ボス5
//---------------------------------------------------------------------------------
void Penaltty_Shot_Update_1()
{
}

void Penaltty_Shot_Update_2()
{
}

void Penaltty_Shot_Update_3()
{
}

void Penaltty_Shot_Update_4()
{
}