#include "Background.h"
#include "Enemy.h"
#include "Game.h"
#include "Hit.h"
#include "Item.h"
#include "Main.h"
#include "MoveEffect.h"
#include "Player_Hp.h"
#include "Random.h"
#include "Font.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern int		  scene_mode;				//シーン番号
extern int		  seconds_count;			//時間(秒)
extern int		  minutes_count;			//時間(分)
extern Enemy_1	  enemy_1[ENEMY_MAX_1];		//敵1
extern MoveEffect player_hp_nam_heal_effect;//プレイヤーのHPのアニメーション

//---------------------------------------------------------------------------------
//	インスタンスの作成
//---------------------------------------------------------------------------------
Time_Item time_item[ITEM_MAX];		//時間延長アイテム
Heal_Item heal_item[ITEM_MAX];		//回復アイテム
Heal_Item boss_heal_item[ITEM_MAX];	//ボス戦の回復アイテム

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	//フレーム数
	int frame_count;
}

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Item_Init()//初期化処理
{
	//フレーム数の初期化
	frame_count = 0;

	//アイテムの初期化
	for (int i = 0; i < ITEM_MAX; i++)
	{
		time_item[i].Init();
		heal_item[i].Init();
		boss_heal_item[i].Init();
	}
}

void Item_Update()//更新処理
{
	//フレーム数カウント
	frame_count++;

	for (int i = 0; i < ITEM_MAX; i++)
	{
		time_item[i].Update();
		time_item[i].Item_Efficacy_Update();
		heal_item[i].Update();

		if (scene_mode == BOSS)
		{
			//フレームのカウントが5秒以上なら
			if (frame_count >= 60 * 5)
			{
				//座標の設定
				Float_Pos pos = { Bg_W() / 2.0f ,-10.0f };
				//確率でアイテムを落とす
				Item_Process(pos, boss_heal_item);

				//フレームカウントのリセット
				frame_count = 0;
			}

			boss_heal_item[i].Update();
		}
	}
}

void Item_Render()//描画処理
{
	for (int i = 0; i < ITEM_MAX; i++)
	{
		//アイテムの描画
		time_item[i].Render();
		heal_item[i].Render();

		//アイテムの効果の描画
		time_item[i].Item_Render();

		if (scene_mode == BOSS)
		{
			boss_heal_item[i].Render();
		}
	}
}

void Item_Exit()//終了処理
{
	//アイテムの削除
	for (int i = 0; i < ITEM_MAX; i++)
	{
		time_item[i].~Time_Item();
		heal_item[i].~Heal_Item();
		boss_heal_item[i].~Heal_Item();
	}
}

void Item_Image_Load()//画像読み込み処理
{
	//アイテムの初期化
	for (int i = 0; i < ITEM_MAX; i++)
	{
		time_item[i].Image_Load("Image/Item/time.png");
		heal_item[i].Image_Load("Image/Item/heal.png");
		boss_heal_item[i].Image_Load("Image/Item/heal.png");
	}
}

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
//回復する処理(1回)
void Heal_Item::Item_Efficacy()
{
	//プレイヤーのHPを1増やす
	Player_HP_Add();
	//回復エフェクトの再生
	player_hp_nam_heal_effect.Play();
}

//時間を増やす処理
void Time_Item::Item_Efficacy()
{
	//秒数を増やす
	seconds_count += ITEM_PLUS_TIME;
	//描画時間を増やす
	drwa_frame = 60;
}

//時間を増やす処理(更新処理)
void Time_Item::Item_Efficacy_Update()
{
	//描画時間を減らす
	drwa_frame--;

	//描画時間が0以下または60より値が多ければ
	if (drwa_frame <= 0|| drwa_frame > 60)
	{
		//0で固定する
		drwa_frame = 0;
	}
}

//時間を増やした時の描画処理
void Time_Item::Item_Render()
{
	//描画時間が0以上なら
	if (drwa_frame > 0)
	{
		//増やした時間文字列の描画
		DrawFormatStringToHandle(SCREEN_W / 2 + 80, 25, GetColor(255, 255, 255), Font_Handle(3), "＋%d", ITEM_PLUS_TIME);
	}
}
