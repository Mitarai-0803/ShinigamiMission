#pragma once
#include "Struct.h"

//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
const int PLAYER_HP_MAX = 3;//HPの最大数

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Player_HP_Init();		//プレイヤーのHPの初期化処理
void Player_HP_Update();	//プレイヤーのHPの更新処理
void Player_HP_Render();	//プレイヤーのHPの描画処理
//値を代入するメンバ関数
int Player_HP();			//現在のプレイヤーのHP
void Player_HP_Add();		//現在のプレイヤーのHPを増やす
void Player_HP_Reduce();	//現在のプレイヤーのHPを減らす
//---------------------------------------------------------------------------------
//	class
//---------------------------------------------------------------------------------
class Player_Hp
{
public:
	//メンバー関数
	void Init(const char* path_str,float x, float y);//プレイヤーのHPの初期化処理
	void Update();	//プレイヤーのHPの更新処理
	void Render();	//プレイヤーのHPの描画処理
	
	//デストラクタ
	~Player_Hp();

	//値を代入するメンバ関数
	void Set_Pos(float x, float y);//座標の設定

	//値を返すメンバ関数
	Float_Pos Pos() const; //プレイヤーのHP座標
	float Pos_X() const;   //X座標
	float Pos_Y() const;   //Y座標

private:
	//メンバー変数
	Float_Pos pos_		   = { 0.0f }; 	//座標
	int	      image_	   = 0;			//画像
	int	      w_		   = 0;			//幅
	int	      h_		   = 0;			//高さ
	int       hp_		   = 0;			//現在のHP値
	float	  center_pos_y_= 0; 		//動かす中心(Y座標)
	float	  move_rot_    = 0; 		//動かす角度
};