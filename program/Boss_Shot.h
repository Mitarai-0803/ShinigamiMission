#pragma once
#include "Shot_Base.h"
#include "Boss.h"

//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
const int   BOSS_SHOT_MAX	    = 300;	//攻撃の数
const int   BOSS_SHOT_IMAGE_MAX = 4;	//攻撃の画像の数
const float BOSS_SHOT_SPEED     = 1.0f; //攻撃のスピード
const float BOSS_SHOT_ROT_SPEED = 5.0f; //攻撃の角度のスピード

//弾の方向
enum 
{
	LEFT,	//左
	RIGHT,	//右
};

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Boss_Shot_Init();						 //初期化処理
void Boss_Shot_Upddate();					 //更新処理
void Boss_Shot_Render(Boss_Base& boss_momde);//描画処理
void Boss_Shot_Exit();						 //終了処理

void Star_Shot_Update_1();     //ボス1の攻撃1の処理
void Star_Shot_Update_2();     //ボス1の攻撃2の処理
void Star_Shot_Update_3();     //ボス1の攻撃3の処理
void Star_Shot_Update_4();     //ボス1の攻撃4の処理

void Love_Shot_Update_1();	   //ボス2の攻撃1の処理
void Love_Shot_Update_2();	   //ボス2の攻撃2の処理
void Love_Shot_Update_3();	   //ボス2の攻撃3の処理
void Love_Shot_Update_4();	   //ボス2の攻撃4の処理

void Circle_Shot_Update_1();   //ボス3の攻撃1の処理
void Circle_Shot_Update_2();   //ボス3の攻撃2の処理
void Circle_Shot_Update_3();   //ボス3の攻撃3の処理
void Circle_Shot_Update_4();   //ボス3の攻撃4の処理

void King_Shot_Update_1();	   //ボス4の攻撃1の処理
void King_Shot_Update_2();	   //ボス4の攻撃2の処理
void King_Shot_Update_3();	   //ボス4の攻撃3の処理
void King_Shot_Update_4();	   //ボス4の攻撃4の処理

void Penaltty_Shot_Update_1(); //ボス5の攻撃1の処理
void Penaltty_Shot_Update_2(); //ボス5の攻撃2の処理
void Penaltty_Shot_Update_3(); //ボス5の攻撃3の処理
void Penaltty_Shot_Update_4(); //ボス5の攻撃4の処理

//---------------------------------------------------------------------------------
//	class(派生クラス=>基底クラス:Shot_Base)
//---------------------------------------------------------------------------------
class Boss_Shot:
	public Shot_Base
{
public:
	//メンバ関数

	//値を代入するメンバ関数
	
	//値を返すメンバ関数

private:
	//メンバ変数
	int image_[BOSS_SHOT_IMAGE_MAX];//画像
};