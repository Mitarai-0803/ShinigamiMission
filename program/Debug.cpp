#include "Player_Attack.h"
#include "Debug.h"
#include "Enemy.h"
#include "Game.h"
#include "Gate.h"
#include "Hit.h"
#include "Main.h"
#include "Player.h"
#include "Shot_Base.h"
#include "Struct.h"
#include "Load.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern Enemy_1 enemy_1[ENEMY_MAX_1];//敵1
extern Enemy_2 enemy_2[ENEMY_MAX_2];//敵2
extern Enemy_3 enemy_3[ENEMY_MAX_1];//敵3
extern Shot_Base shot[SHOT_MAX]; 	 //攻撃１の座標,角度,モード
extern int soul_count;				 //魂ゲージ
extern Gate gate;					 //ゲート
extern int score_count;				 //スコア
extern int player_hp_nam;			 //現在のHP値
extern int seconds_count;			 //時間(秒)
extern int minutes_count;			 //時間(分)
extern int scene_mode;				 //シーン切り替え用変数
extern int next_scene;				 //次のシーン用変数
extern int recast_time;				 //無敵時間
extern Time_Item time_item[ITEM_MAX];//時間延長アイテム
extern Heal_Item heal_item[ITEM_MAX];//回復アイテム
//---------------------------------------------------------------------------------
//	グローバル変数
//---------------------------------------------------------------------------------
bool debug_mode;//デバッグ状態かどうか

//---------------------------------------------------------------------------------
//	初期化処理
//---------------------------------------------------------------------------------
void DebugInit()
{

}

//---------------------------------------------------------------------------------
//	更新処理
//---------------------------------------------------------------------------------
void DebugUpdate()
{
	//デバッグモードのオンオフ
	if (PushHitKey(KEY_INPUT_J))
	{
		debug_mode = true;
	}
	if (PushHitKey(KEY_INPUT_K))
	{
		debug_mode = false;
	}

	//デバッグモードがオンなら
	if (debug_mode)
	{
		//プレイヤーのHPをなくす
		if (PushHitKey(KEY_INPUT_H))
		{
			//プレイヤーのHPを全て減らす
			player_hp_nam -= 3;
			//プレイヤーのHPがなくなったら
			if (player_hp_nam <= 0)
			{
				//リザルト画面へ
				next_scene = RESULT;
				transition_1.Move_On();
			}
		}

		//シーンの切り替え
		if (PushHitKey(KEY_INPUT_W))
		{
			next_scene++;
		}
		if (PushHitKey(KEY_INPUT_S))
		{
			next_scene--;
		}
	}
}

//---------------------------------------------------------------------------------
//	描画処理
//---------------------------------------------------------------------------------
void DebugRender()  //デバッグの描画処理
{
	//デバッグモードがオンなら
	if (debug_mode)
	{
		//プレイヤーの当たり判定の描画
		DrawCircleAA((Player_Pos_X() + camera_x), (Player_Pos_Y() + camera_y), Player_R(), 30, GetColor(255, 0, 0), FALSE);

		//敵の当たり判定の描画
		for (int i = 0; i < ENEMY_MAX_1; i++)
		{
			enemy_1[i].Debug_Render();

			if (i <= ENEMY_MAX_2)
			{
				enemy_2[i].Debug_Render();
			}
			if (i <= ENEMY_MAX_1 / 3)
			{
				enemy_3[i].Debug_Render();
			}
		}

		//ゲートの描画
		DrawCircleAA(gate.Pos_X(), gate.Pos_Y(), gate.Radius(), GetColor(255, 255, 255), FALSE);

		//アイテムの当たり判定の描画
		for (int i = 0; i < ITEM_MAX; i++)
		{
			time_item[i].Debug_Render();
			heal_item[i].Debug_Render();
		}

		//ーーーーーー文字のデバッグ描画ーーーーーー
		//フォントタイプの変更
		ChangeFontType(DX_FONTTYPE_EDGE);
		//集めた魂の数の描画
		DrawFormatString(0, 70, GetColor(200, 200, 200), "プレイヤーのHP ：%d", player_hp_nam);
		//集めた魂の数の描画
		DrawFormatString(0, 90, GetColor(200, 200, 200), "ソウルのカウント：%d", soul_count);
		//スコアの描画
		DrawFormatString(0, 110, GetColor(200, 200, 200), "スコアのカウント：%d", score_count);
		//時間の描画
		//DrawFormatString(0, 130, GetColor(200, 200, 200), "%02d分　%02d秒　%02dフレーム", minutes_count, seconds_count, frame_count);
		//現在のシーンの描画
		DrawFormatString(0, 150, GetColor(200, 200, 200), "現在のシーン：%d", next_scene);
		//当たり判定の描画
		DrawFormatString(0, 170, GetColor(200, 200, 200), "当たり判定のリキャスト：%d", recast_time / 60);
		//フォントタイプを元に戻す
		ChangeFontType(DX_FONTTYPE_NORMAL);
	}
}

//---------------------------------------------------------------------------------
//	終了処理
//---------------------------------------------------------------------------------
void DebugExit()	//デバッグの終了処理
{

}