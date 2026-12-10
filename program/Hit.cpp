#include "Player_Attack.h"
#include "Enemy.h"
#include "Function.h"
#include "Game.h"
#include "Hit.h"
#include "Main.h"
#include "MoveEffect.h"
#include "Player.h"
#include "Player_Hp.h"
#include "Random.h"
#include "Shot_Base.h"
#include "Struct.h"
#include "UserInterface.h"
#include "Gate.h"
#include "Load.h"
#include "Boss_Base.h"
#include "Boss_Shot.h"
#include "Boss.h"
#include "Music.h"
#include "Background.h"
 

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern int  player_hp_nam;	//プレイヤーのHP
extern int  soul_count;		//魂の数
extern int  score_count;	//スコア
extern int  scene_mode;		//シーン番号
extern int  next_scene;		//次のシーン番号
extern bool debug_mode;		//デバッグ状態かどうか
extern MoveEffect   enemy_effect_1[ENEMY_MAX_1];		//敵1
extern MoveEffect   enemy_effect_2[ENEMY_MAX_2];		//敵2
extern MoveEffect   enemy_effect_3[ENEMY_MAX_3];		//敵3
extern Enemy_1	    enemy_1[ENEMY_MAX_1];				//敵1
extern Enemy_2	    enemy_2[ENEMY_MAX_2];				//敵2
extern Enemy_3	    enemy_3[ENEMY_MAX_3];				//敵3
extern Info_E	    enemy_1_info;						//敵1の初期化
extern Info_E	    enemy_2_info;						//敵2の初期化
extern Info_E	    enemy_3_info;						//敵3の初期化
extern Player       player;								//プレイヤー
extern Player_Hp    player_hp_nam_pos[PLAYER_HP_MAX];	//プレイヤーのHP座標
extern Shot_Base    shot[SHOT_MAX];						//攻撃１の座標,角度,モード
extern Gate		    gate;								//ゲート
extern Time_Item    time_item[ITEM_MAX];				//時間延長アイテム
extern Heal_Item    heal_item[ITEM_MAX];				//回復アイテム
extern Heal_Item    boss_heal_item[ITEM_MAX];			//ボス戦の回復アイテム
extern Boss_Shot    boss_shot[BOSS_SHOT_MAX];			//ボスの弾
extern Boss_Star	boss_star;							//ボス1
extern Boss_Love	boss_love;							//ボス2
extern Boss_Circle  boss_circle;						//ボス3
extern Boss_King    boss_king;							//ボス4
extern Boss_Penalty boss_penalty;						//ボス5

//---------------------------------------------------------------------------------
//	別ファイルで使う変数
//---------------------------------------------------------------------------------
//敵を何体倒したかのカウント
int enemy_count[ENEMY_KINDS];

//無敵時間を入れる変数
int recast_time;

//倒した敵をカウントする変数
int enemy_1_count;
int enemy_2_count;
int enemy_3_count;

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	//敵が消える前の座標の取得用
	Float_Pos vanish_pos[ENEMY_MAX_1];

	//アイテムのインデックス
	int item_index;

	//SEのインデックス
	int enemy_hit_index;//敵に弾が当たった時
	int enemy_kill_index;//敵を倒した時

	//アイテムの確率
	int item_probabil;

	//フレーム数
	int frame_count;

	//ランダムな値用変数の
	int randome_num;
}
//---------------------------------------------------------------------------------
//	初期化処理
//---------------------------------------------------------------------------------
void HitInit()
{
	//ランダムな値用変数の初期化
	randome_num = 0;

	//無敵時間の初期化
	recast_time = SHIELD_TIME;

	//倒した敵をカウントする変数の初期化
	enemy_1_count = 0;
	enemy_2_count = 0;
	enemy_3_count = 0;

	//敵を何体倒したかのカウントの初期化
	for (int i = 0; i < ENEMY_KINDS; i++)
	{
		enemy_count[i] = 0;
	}

	//消える前の座標の取得用変数の初期化
	for (int i = 0; i < ENEMY_MAX_1; i++)
	{
		vanish_pos[i] = { 0.0f };
	}

	//アイテムのインデックス
	item_index = 0;

	//アイテムの確率
	item_probabil = 0;

	//フレーム数
	frame_count = 0;

	//SEのインデックス
	enemy_hit_index = 0; //敵に弾が当たった時
	enemy_kill_index = 0;//敵を倒した時
}

//---------------------------------------------------------------------------------
//	更新処理
//---------------------------------------------------------------------------------
void HitUpdate()
{
	//ボス関係の当たり判定
	if (scene_mode == BOSS)
	{
		//当たるまでの無敵時間を増やす
		recast_time++;

		for (int i = 0; i < BOSS_SHOT_MAX; i++)
		{
			//当たり判定の時間が定数以上なら
			if (recast_time >= SHIELD_TIME)
			{
				//時間を固定する
				recast_time = SHIELD_TIME;

				//次のシーンがボスのままなら当たり判定をする
				if (next_scene==BOSS)
				{
					//ボスの攻撃とプレイヤーの当たり判定
					Boss_Attack_Player_Hit(boss_shot[i]);
				}
			}
		}

		//プレイヤーの攻撃の当たり判定
		for (int i = 0; i < SHOT_MAX; i++)
		{
			//ボスによって渡す値を変える
			switch (Boss_Num())
			{
			case STAR:
				//ボスとプレイヤー攻撃の当たり判定
				Player_Attack_Boss_Hit(shot[i], boss_star);
				break;

			case LOVE:
				//ボスとプレイヤー攻撃の当たり判定
				Player_Attack_Boss_Hit(shot[i], boss_love);
				break;

			case CIRCLE:
				//ボスとプレイヤー攻撃の当たり判定
				Player_Attack_Boss_Hit(shot[i], boss_circle);
				break;

			case KING:
				//ボスとプレイヤー攻撃の当たり判定
				Player_Attack_Boss_Hit(shot[i], boss_king);
				break;

			case PENALTY:
				//ボスとプレイヤー攻撃の当たり判定
				Player_Attack_Boss_Hit(shot[i], boss_penalty);
				break;
			}
		}

		//アイテムとプレイヤーの当たり判定
		for (int i = 0; i < ITEM_MAX; i++)
		{
			//プレイヤーとアイテムの当たり判定
			Player_Item_Hit(boss_heal_item[i]);
		}
	}
	//それ以外の当たり判定
	else
	{
		//当たるまでの無敵時間を増やす
		recast_time++;

		//それぞれのカウントの合計を入れる
		soul_count = (enemy_1_count + enemy_2_count + enemy_3_count);

		//アイテムとプレイヤーの当たり判定
		for (int i = 0; i < ITEM_MAX; i++)
		{
			//プレイヤーとアイテムの当たり判定
			Player_Item_Hit(time_item[i]);
			//プレイヤーとアイテムの当たり判定
			Player_Item_Hit(heal_item[i]);
		}

		//攻撃の当たり判定
		for (int j = 0; j < SHOT_MAX; j++)
		{
			//敵とプレイヤーの当たり判定
			for (int i = 0; i < ENEMY_MAX_1; i++)
			{
				//プレイヤーと敵の当たり判定
				Player_Enemy_Hit(enemy_1[i]);
				//アニメーションの座標設定
				enemy_effect_1[i].Pos_Set(vanish_pos[i].x + camera_x, vanish_pos[i].y + camera_y);
				//敵とプレイヤーの攻撃の当たり判定(円と円の当たり判定)
				Player_Attack_Enemy_Hit(shot[j], enemy_1[i], enemy_1_info, enemy_1_count, enemy_count[0], enemy_effect_1[i], vanish_pos[i]);

				if (i < ENEMY_MAX_2)
				{
					//プレイヤーと敵の当たり判定
					Player_Enemy_Hit(enemy_2[i]);
					//アニメーションの座標設定
					enemy_effect_2[i].Pos_Set(vanish_pos[i + 1].x + camera_x, vanish_pos[i + 1].y + camera_y);
					//敵とプレイヤーの攻撃の当たり判定(円と円の当たり判定)
					Player_Attack_Enemy_Hit(shot[j], enemy_2[i], enemy_2_info, enemy_2_count, enemy_count[1], enemy_effect_2[i], vanish_pos[i + 1]);
				}

				if (i < ENEMY_MAX_3)
				{
					//プレイヤーと敵の当たり判定
					Player_Enemy_Hit(enemy_3[i]);
					//アニメーションの座標設定
					enemy_effect_3[i].Pos_Set(vanish_pos[i + 2].x + camera_x, vanish_pos[i + 2].y + camera_y);
					//敵とプレイヤーの攻撃の当たり判定(円と円の当たり判定)
					Player_Attack_Enemy_Hit(shot[j], enemy_3[i], enemy_3_info, enemy_3_count, enemy_count[2], enemy_effect_3[i], vanish_pos[i + 2]);
				}

				//ゲートとプレイヤーの当たり判定
				if (enemy_1_count >= 1)
				{
					Player_Gate_Hit(enemy_1[i], enemy_1_count);
				}
				else if (enemy_2_count >= 1)
				{
					Player_Gate_Hit(enemy_2[i], enemy_2_count);
				}
				else if (enemy_3_count >= 1)
				{
					Player_Gate_Hit(enemy_3[i], enemy_3_count);
				}
			}
		}
	}
}
//---------------------------------------------------------------------------------
//	それぞれの当たり判定の関数
//---------------------------------------------------------------------------------
//敵とプレイヤーの当たり判定
void Player_Enemy_Hit(Enemy_Base& enemy)
{
	//当たり判定の時間が定数以上なら
	if (recast_time >= SHIELD_TIME)
	{
		//時間を固定する
		recast_time = SHIELD_TIME;

		//敵とプレイヤーの当たり判定(円同士の当たり判定)
		if (Player_Enemu_Hit(enemy))
		{
			//敵を上に戻して横座標をランダムにする
			enemy.Pos_Init();

			//プレイヤーのHPを減らす(-1)
			Player_HP_Reduce();

			//プレイヤーのHPがなくなったら
			if (player_hp_nam <= 0)
			{
				//リザルト画面へ
				next_scene = RESULT;
				transition_1.Move_On();
			}

			//当たり判定のカウントのリセット
			recast_time = 0;
		}
	}
}

//敵とプレイヤーの攻撃の当たり判定
void Player_Attack_Enemy_Hit(Shot_Base& shot, Enemy_Base& enemy, Info_E& e, int& count, int& sum_count, MoveEffect& effect, Float_Pos& vanish_pos)
{
	//弾が動いている時
	if (shot.mode_ == MODE_MOVE)
	{
		//敵とプレイヤーの攻撃の当たり判定
		if (Player_Attack_Enemy_Hit(shot, enemy))
		{
			//敵のHPを減らす
			enemy.Hp_Down();

			//敵のHPがなくなったら
			if (enemy.Hp() <= 0)
			{
				//消える敵座標の取得
				vanish_pos.x = enemy.Pos_X();
				vanish_pos.y = enemy.Pos_Y();

				//アイテムの処理
				randome_num = GetRandomI(1);//どっちのアイテムを出すか
				if (randome_num == 0)
				{
					Item_Process(vanish_pos, time_item);
				}
				else
				{
					Item_Process(vanish_pos, heal_item);
				}

				//アニメーションの再生
				effect.Play();

				//敵を倒した時のSE
				enemy_kill_se[enemy_kill_index].Se_Play(false, true);
				enemy_kill_index++;
				//音のスタックが最大数になったら戻す処理
				if (enemy_kill_index >= SE_MAX)
				{
					enemy_kill_index = 0;
				}

				//敵を上に戻して横座標をランダムにする
				enemy.Pos_Init();
				//敵のHPをもとに戻す
				enemy.Hp_Init(e.hp);

				//合計が最大以下なら増やす
				if (soul_count < (int)SOUL_MAX)
				{
					//カウントを増やす
					count++;
					sum_count++;
				}
			}
			else
			{
				//敵と弾が当たった時のSE
				enemy_hit_se[enemy_hit_index].Se_Play(false,true);
				enemy_hit_index++;
				//音のスタックが最大数になったら戻す処理
				if (enemy_hit_index >= SE_MAX)
				{
					enemy_hit_index = 0;
				}
			}

			//攻撃を動かない状態に
			shot.mode_ = MODE_WAIT;
		}
	}
}

//ボスの攻撃とプレイヤーの当たり判定
void Boss_Attack_Player_Hit(Shot_Base& shot)
{
	//弾が動いている時
	if (shot.mode_ == MODE_MOVE)
	{
		//ボスの攻撃とプレイヤーの当たり判定(円と円の当たり判定)
		if (Boss_Attack_Player_Hit_Bool(shot))
		{
			//攻撃を動かない状態に
			shot.mode_ = MODE_WAIT;

			//プレイヤーのHPを減らす(-1)
			Player_HP_Reduce();

			//プレイヤーのHPがなくなったら
			if (player_hp_nam <= 0)
			{
				//リザルト画面へ
				next_scene = RESULT;
				transition_1.Move_On();
			}

			//当たり判定のカウントのリセット
			recast_time = 0;
		}
	}
}

//ボスとプレイヤー攻撃の当たり判定
void Player_Attack_Boss_Hit(Shot_Base& shot, Boss_Base& boss)
{
	//ボスとプレイヤー攻撃の当たり判定(円と円の当たり判定)
	if (Player_Attack_Boss_Hit_Bool(shot, boss))
	{
		//攻撃を動かない状態に
		shot.mode_ = MODE_WAIT;
		//ボスのHPを1減らす
		boss.hp_--;

		//敵と弾が当たった時のSE
		enemy_hit_se[enemy_hit_index].Se_Play(false, true);
		enemy_hit_index++;
		//音のスタックが最大数になったら戻す処理
		if (enemy_hit_index >= SE_MAX)
		{
			enemy_hit_index = 0;
		}

		//HPが0になったら
		if (boss.hp_ <= 0)
		{
			//スコアの加算
			score_count += boss.Point();

			//プレイヤーの初期化処理
			player.Init();
			//プレイヤーの座標をゲート座標にセット
			player.Set_Pos(Bg_W() / 2.0f, Bg_H() / 2.0f);

			//リザルト画面へ
			next_scene = GAME;
			transition_1.Move_On();
		}
	}
}

//ゲートとプレイヤーの当たり判定
void Player_Gate_Hit(Enemy_Base& enemy, int& count)
{
	//ゲートとプレイヤーの当たり判定(円と円の当たり判定)
	if (Player_Gate_Hit())
	{
		//集めたカウントを減らしてスコアに加算する処理
		if (count > 0)
		{
			//スコアに加算
			score_count += enemy.Point() * count;
			//カウントを減らす
			count = 0;
		}
	}
}

//プレイヤーとアイテムの当たり判定
void Player_Item_Hit(Item_Base& item)
{
	//アイテムが落ちてる状態なら
	if (item.Drop() == true)
	{
		//プレイヤーとアイテムが当たっていたら
		if (Player_Item_Hit_Bool(item))
		{
			//アイテムの効果を発動させる
			item.Item_Efficacy();
			//アイテムを描画しない状態にする
			item.Drop_Mode(false);
		}
	}
}


//アイテムの処理
void Item_Process(Float_Pos& enemy_pos, Item_Base* item)
{
	//アイテムの確率を設定
	item_probabil = GetRandomI(0,15);

	//アイテムの確率用変数が0なら
	if (item_probabil == 0)
	{
		//アイテムの座標を設定するモードに変更する
		item[item_index].Pos_Set(enemy_pos.x, enemy_pos.y);
	
		//描画するモードにする
		item[item_index].Drop_Mode(true);

		//アイテムの確率を変更
		item_probabil = 1;
	}

	//次のアイテムにする
	item_index++;

	//アイテムのインデックスがマックスになったら
	if (item_index >= ITEM_MAX)
	{
		//0に戻す
		item_index = 0;
	}

	//もしインデックス番目のアイテムが描画されている状態なら
	if (item[item_index].Drop() == true)
	{
		//次のインデックスにする
		item_index++;
	}
}

//---------------------------------------------------------------------------------
//	それぞれの当たり判定用のBOOL関数
//---------------------------------------------------------------------------------
//プレイヤーの攻撃と敵の当たり判定
bool Player_Attack_Enemy_Hit(Shot_Base& shot, Enemy_Base& enemy)
{
	if (CheckCircleHit(
		shot.Pos_X() + camera_x,
		shot.Pos_Y() + camera_y,
		shot.W() / 2.0f,
		enemy.Pos_X() + camera_x,
		enemy.Pos_Y() + camera_y + (enemy.H() / 2.0f) / (10.0f - enemy.Scale()),
		(enemy.W() / 2.0f) / (10.0f - enemy.Scale())))
	{
		return true;
	}
	return false;
}

//ボスの攻撃とプレイヤーの当たり判定
bool Boss_Attack_Player_Hit_Bool(Shot_Base& shot)
{
	if (CheckCircleHit(
		player.Pos_X() + camera_x,
		player.Pos_Y() + camera_y,
		player.R(),
		shot.Pos_X() + camera_x,
		shot.Pos_Y() + camera_y,
		shot.W() / 2.0f))
	{
		return true;
	}
	return false;
}

//ボスとプレイヤー攻撃の当たり判定
bool Player_Attack_Boss_Hit_Bool(Shot_Base& shot, Boss_Base& boss)
{
	//弾が動いている時
	if (shot.mode_ == MODE_MOVE)
	{
		if (CheckCircleHit(
			shot.Pos_X() + camera_x,
			shot.Pos_Y() + camera_y,
			shot.W() / 2.0f,
			boss.Pos_X() + camera_x,
			boss.Pos_Y() + camera_y,
			boss.W() / 2.0f * boss.Scale()))
		{
			return true;
		}
	}
	return false;
}


//プレイヤーとゲートの当たり判定
bool Player_Gate_Hit()
{
	if (CheckCircleHit(player.Pos_X() + camera_x, player.Pos_Y() + camera_y, player.R(), gate.Pos_X(), gate.Pos_Y(), gate.Radius()))
	{
		return true;
	}
	return false;
}

//プレイヤーとアイテムの当たり判定
bool Player_Item_Hit_Bool(Item_Base& item)
{
	if (CheckCircleHit(player.Pos_X() + camera_x, player.Pos_Y() + camera_y, player.R(), item.Pos_X() + camera_x, item.Pos_Y() + camera_y, item.R()))
	{
		return true;
	}
	return false;
}

//プレイヤーと敵の当たり判定の条件式
bool Player_Enemu_Hit(Enemy_Base& enemy)
{
	if (CheckCircleHit(
		player.Pos_X() + camera_x,
		player.Pos_Y() + camera_y,
		player.R(),
		enemy.Pos_X() + camera_x,
		enemy.Pos_Y() + camera_y + (enemy.W() / 2.0f) / (10.0f - enemy.Scale()),
		(enemy.H() / 2.0f) / (10.0f - enemy.Scale())))
	{
		return true;
	}
	return false;
}
