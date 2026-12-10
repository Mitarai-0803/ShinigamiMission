#include "Animation.h"
#include "Click_Effect.h"
#include "Enemy.h"
#include "Game.h"
#include "Main.h"
#include "MoveEffect.h"
#include "Music.h"
#include "Player.h"

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
//アニメーションの作成
MoveEffect enemy_effect_1 [ENEMY_MAX_1];//敵1
MoveEffect enemy_effect_2 [ENEMY_MAX_2];//敵2
MoveEffect enemy_effect_3 [ENEMY_MAX_3];//敵3

//HP回復時のアニメーション
MoveEffect player_hp_nam_heal_effect;	//プレイヤーのHPのアニメーション
MoveEffect player_heal_effect;			//プレイヤーのアニメーション

//マウスをクリックした時に出るエフェクト
Click_Effect click_effect[CLICK_MAX];

//敵と弾が当たった時のエフェクト
Click_Effect enemy_hit_effect[CLICK_MAX];

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	//配列番号
	int index_nam;
}

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void AnimationInit()
{
	//配列番号
	index_nam = 0;

	//敵アニメーションの初期化処理
	for (int i = 0; i < ENEMY_MAX_1; i++)
	{
		enemy_effect_1[i].Load("Image/Effect/pipo-btleffect102c.png", 10, false);
		if (i < ENEMY_MAX_2)
		{
			enemy_effect_2[i].Load("Image/Effect/pipo-btleffect102b.png", 10, false);

		}
		if (i < ENEMY_MAX_3)
		{
			enemy_effect_3[i].Load("Image/Effect/pipo-btleffect102d.png", 10, false);
		}
	}

	//HP回復時のアニメーション
	//プレイヤーのHPのアニメーションの初期化
	player_hp_nam_heal_effect.Load("Image/Effect/pipo-btleffect068.png", 10, false);
	//プレイヤーのアニメーションの初期化
	player_heal_effect.Load("Image/Effect/pipo-btleffect068.png", 10, false);

	//マウスをクリックした時に出るエフェクトの初期化
	for (int i = 0; i < CLICK_MAX; i++)
	{
		click_effect[i].Init("Image/click_animetion/pipo-hiteffect034.png");
	}
}

void AnimationUpdate()
{
	//敵アニメーションの更新処理
	for (int i = 0; i < ENEMY_MAX_1; i++)
	{
		enemy_effect_1[i].Update();

		if (i < ENEMY_MAX_2)
		{
			enemy_effect_2[i].Update();

		}
		if (i < ENEMY_MAX_3)
		{
			enemy_effect_3[i].Update();
		}
	}

	//HP回復時のアニメーション
	//プレイヤーのHPのアニメーションの更新処理
	player_hp_nam_heal_effect.Update();
	//回復エフェクトの座標設定
	player_hp_nam_heal_effect.Pos_Set(Player_Pos_X() + camera_x, (Player_Pos_Y()+20.0f) + camera_y);

	//プレイヤーのアニメーションの更新処理
	player_heal_effect.Update();

	//マウスをクリックした時に出るエフェクトの更新処理
	for (int i = 0; i < CLICK_MAX; i++)
	{
		click_effect[i].Update();
	}

	//複数回クリックされた時の処理
	if (PushMouseInput(MOUSE_INPUT_LEFT))
	{
		//配列番号番目のモードをクリックされたモードに変更
		click_effect[index_nam].Mode_On();

		//次の配列番目にする
		index_nam++;

		//配列番号が最大数以上なら戻す処理
		if (index_nam >= CLICK_MAX)
		{
			index_nam = 0;
		}
	}
}

void AnimationRender()
{
	//敵アニメーションの描画
	for (int i = 0; i < ENEMY_MAX_1; i++)
	{
		enemy_effect_1[i].Draw(1);
	}
	for (int i = 0; i < ENEMY_MAX_2; i++)
	{
		enemy_effect_2[i].Draw(1);
	}
	for (int i = 0; i < ENEMY_MAX_3; i++)
	{
		enemy_effect_3[i].Draw(1);
	}

	//HP回復時のアニメーション
	//プレイヤーのHPのアニメーションの描画
	player_hp_nam_heal_effect.Draw(1);
	//プレイヤーのアニメーションの描画
	player_heal_effect.Draw(1);

	//マウスをクリックした時に出るエフェクトの描画
	for (int i = 0; i < CLICK_MAX; i++)
	{
		click_effect[i].Render();
	}
}

void AnimationExit()
{
	//敵アニメーションの終了処理
	for (int i = 0; i < ENEMY_MAX_1; i++)
	{
		enemy_effect_1[i].Exit();
		if (i < ENEMY_MAX_2)
		{
			enemy_effect_2[i].Exit();
		}
		if (i < ENEMY_MAX_3)
		{
			enemy_effect_3[i].Exit();
		}
	}
	//HP回復時のアニメーション
	//プレイヤーのHPのアニメーションの終了処理
	player_hp_nam_heal_effect.Exit();
	//プレイヤーのアニメーションの終了処理
	player_heal_effect.Exit();
}
