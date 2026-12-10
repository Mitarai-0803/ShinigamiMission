#pragma once
#include "Enemy_Base.h"
#include "Struct.h"
//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void EnemyInit();		   //敵の初期化処理
void EnemyUpdate();		   //敵の更新処理
void EnemyRender();		   //敵の描画処理
void EnemyExit();		   //敵の終了処理
void Enemy_Image_Load();   //敵の読み込み処理

//---------------------------------------------------------------------------------
//	class(派生クラス=>基底クラス:Enemy_Base)
//---------------------------------------------------------------------------------
class Enemy_1:
	public Enemy_Base
{
public: //パブリック
private://プライベート
};

class Enemy_2:
	public Enemy_Base
{
public://パブリック
	void Pos_Init()override;//敵の座標の初期化
	void Get_Pos_X();		//敵の座標を取得する
	void Update()override;	//敵の更新処理

private://プライベート
	float center_pos_x = 0.0f;//動かす中心座標
	float dir_x_	   = 0.0f;//動かすふり幅
};

class Enemy_3:
	public Enemy_Base
{
public://パブリック	
private://プライベート
};