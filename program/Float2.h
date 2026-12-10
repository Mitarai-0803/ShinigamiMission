#pragma once
#include "Struct.h"

//---------------------------------------------------------------------------------
//	Float2 クラス
//---------------------------------------------------------------------------------
class Float2
{
public:
	float x;
	float y;

	void Clear();								//	ゼロ初期化
	void Set( float x, float y );				//	値のセット
	void Set( Float2 f2 );
};

//	２つの Float2 の距離を求める
float GetFloat2Distance( Float2 pos1, Float2 pos2 );
void Move_To_Goal(Float_Pos& my, Float2& start, Float2& goal, const float speed, bool& mode);

//---------------------------------------------------------------------------------
//	目標座標まで移動させる関数
//---------------------------------------------------------------------------------
//これ使うときに必要な変数や定数(テンプレートみたいなもの)
// 自由に名前を変更して使ってください
// //＊中心座標を想定しているので使うときは計算して半径を取ってください
// 
////半径
//const float RADIUS=	5.0f;
////動かす物の移動スピード
//const float PLAYER_SPEED = 3.0f;
////動かす物の座標
//Float2 player_pos;
////動かす物の移動量(移動ベクトル)
//Float2 player_mov;
////スタート座標
//Float2 start;
////ゴール座標
//Float2 goal;
////動く状態か true=動く　false=動かない
//bool my_mode;

//戻り値：なし
//引数：
//	動かす物の座標(x,y)
//	開始地点(x,y
//	目的座標(x,y)
//	速度
//	半径
//	動いてる状態かを決める

//構造体とかめんどい時はこれ使う
//void Move_To_Goal_R(float x, float y, float start_x, float start_y, float goal_x, float goal_y,float speed, float radius,bool mode);
void Move_To_Goal(Float2& my, Float2& start, Float2& goal, const float speed, bool& mode);
