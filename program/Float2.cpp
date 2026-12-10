#include "Main.h"
#include "Game.h"
#include "Float2.h"
#include "Struct.h"

//---------------------------------------------------------------------------------
//	ゼロ初期化
//---------------------------------------------------------------------------------
void Float2::Clear()
{
	x = 0.0f;
	y = 0.0f;
}
//---------------------------------------------------------------------------------
//	値のセット
//---------------------------------------------------------------------------------
void Float2::Set( float x, float y )
{
	this->x = x;
	this->y = y;
}
//---------------------------------------------------------------------------------
//	値のセット
//---------------------------------------------------------------------------------
void Float2::Set( Float2 f2 )
{
	x = f2.x;
	y = f2.y;
}

//---------------------------------------------------------------------------------
//	２つの Float2 の距離を求める
//---------------------------------------------------------------------------------
float GetFloat2Distance( Float2 pos1, Float2 pos2 )
{
	float x = pos1.x - pos2.x;
	float y = pos1.y - pos2.y;
	float distance = sqrtf( x * x + y * y );
	return distance;
}

//---------------------------------------------------------------------------------
//	目標座標まで移動させる関数
//---------------------------------------------------------------------------------
void Move_To_Goal(Float2& my, Float2& start, Float2& goal, const float speed, bool& mode)
{
	if (mode)
	{
		//１：プレイヤーから見てゴール座標がどっちの方向にあるかのベクトルを作成
		Float2 dir;
		dir.x = goal.x - my.x;
		dir.y = goal.y - my.y;

		//２：このベクトルの長さをPLAYER_SPEED(3.0f)にしたい
		//２－１：dirの長さを取得(プレイヤー座標からゴールまでの長さ)
		float distance = GetFloat2Distance(my, goal);
		//２－２：dirのXYそれぞれの求めた長さで割る(長さで割ったdir_1は長さが1.0fのベクトル)
		Float2 dir_1;
		//長さがある時は
		if (distance > 0.0f)
		{
			dir_1.x = dir.x / distance;
			dir_1.y = dir.y / distance;
		}
		else//長さがないときはXYを0.0fにする
		{
			dir_1.Clear();
		}

		//２－３：このXYをPLAYER_SPEED倍する
		Float2 dir_speed;
		dir_speed.x = dir_1.x * speed;
		dir_speed.y = dir_1.y * speed;

		//dir_speedこれが移動ベクトルです

		//３：移動ベクトル分座標移動させる
		my.x += dir_speed.x;
		my.y += dir_speed.y;

		if (my.x >= goal.x && my.y >= goal.y)
		{
			//動かない状態にする
			mode = false;
		}
	}

	if (mode == false)
	{
		//スタート座標をゴール座標の値にして
		start.Set(goal);
	}
}

void Move_To_Goal(Float_Pos& my, Float2& start, Float2& goal, const float speed, bool& mode)
{
	if (mode)
	{
		// プレイヤーからゴール座標へのベクトル
		Float2 dir;
		dir.x = goal.x - my.x;
		dir.y = goal.y - my.y;

		// プレイヤーからゴールまでの距離
		float x = my.x - goal.x;
		float y = my.y - goal.y;
		float distance = sqrtf(x * x + y * y);

		// ベクトルの正規化
		Float2 dir_1;
		if (distance > 0.0f)
		{
			dir_1.x = dir.x / distance;
			dir_1.y = dir.y / distance;
		}
		else
		{
			dir_1.Clear();
		}

		// プレイヤーの移動ベクトルを計算
		Float2 dir_speed;
		dir_speed.x = dir_1.x * speed;
		dir_speed.y = dir_1.y * speed;

		// プレイヤーを移動させる
		my.x += dir_speed.x;
		my.y += dir_speed.y;

		// ゴールに到達したかどうかを距離で判定
		if (distance < speed)
		{
			mode = false;  // 目標に到達したら移動を停止
		}
	}
	else
	{
		// ゴールに到達したらスタート座標に設定
		start.Set(goal);
	}
}