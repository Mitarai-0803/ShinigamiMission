#pragma once
#include "Struct.h"

//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
const int GATE_IMAGE_MAX = 8;//画像枚数

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Gate_Init();		 //ゲートの初期化処理
void Gate_Update();		 //ゲートの更新処理
void Gate_Render();		 //ゲートの描画処理
void Gate_Image_Load();  //ゲートの画像の読み込み処理

//値を返すメンバ関数
Float_Pos Gate_Pos();	 //座標
float	  Gate_Pos_X();	 //X座標
float	  Gate_Pos_Y();	 //Y座標
float	  Gate_Radius(); //半径

//---------------------------------------------------------------------------------
//	class
//---------------------------------------------------------------------------------
class Gate
{
public:
	//メンバ関数
	void Init( float x, float y);				  //初期化処理
	void Update(float x, float y);				  //更新処理
	void Render();								  //描画処理

	//デストラクタ
	~Gate();

	//値を代入するメンバ関数
	void Image_Load(const char* path);//画像の読み込み処理

	//値を返すメンバ関数
	Float_Pos Pos();   //座標
	float	  Pos_X(); //X座標
	float	  Pos_Y(); //Y座標
	float	  Radius();//半径

private:
	//メンバ変数
	Float_Pos pos_;						//座標
	float	  radius_;					//半径
	int	      image_[GATE_IMAGE_MAX];	//画像
	int	      index_;					//画像の番号
	int	      frame_;					//フレーム数
};


