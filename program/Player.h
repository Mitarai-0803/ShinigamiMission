#pragma once
#include "Float2.h"
#include "Struct.h"

//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
const float PLAYER_MOV_SPEED	 = 10.0f;	//プレイヤーの移動スピード
const float PLAYER_ROT_SPEED	 = 5.0f;	//プレイヤーの回転スピード（度）
const float GOAL_RADIAS_SPEED    = 1.0f;	//ゴール円の半径の大きさを変えるスピード
const float PLAYER_IMAGE_SCALE   = 0.08f;	//画像の拡大率
const int   ROT_IMAGE			 = 9;		//回転時の画像枚数
const int   ROT_IMAGE_CHANGE	 = 45;		//画像を切り替える角度

//角度のモード
enum
{
	MODE_SE,//右下
	MODE_S,	//下
	MODE_SW,//左下
	MODE_W,	//左
	MODE_NW,//左上
	MODE_N,	//上
	MODE_NE,//右上
	MODE_E,	//右
};

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Player_Init();		//初期化処理
void Player_Update();	//更新処理
void Player_Render();	//描画処理
void Player_Exit();		//終了処理
void Player_ImageLoad();//画像の読み込み処理

// 値を代入する関数
void Player_Set_Pos(float pos_x, float pos_y);//座標の設定

//値を返す関数
Float_Pos Player_PosF();  //座標
float Player_Pos_X();	  //X座標
float Player_Pos_Y();	  //Y座標
int	  Player_W();		  //幅
int	  Player_H();		  //高さ
float Player_Rot();		  //角度(度)
float Player_R();		  //半径
int	  Player_Handle(int image_num);  //画像番号

//---------------------------------------------------------------------------------
//	Playerクラス
//	プレイヤーの操作や移動画像の描画をするクラス
//---------------------------------------------------------------------------------
class Player
{
public:
	//メンバー関数
	void Init();							//初期化処理
	void Update();							//更新処理
	void Render();							//描画処理
	void Image_Load(const char* path_str);	//画像の読み込み処理

	//デストラクタ
	~Player();

	// 値を代入するメンバ関数
	void Set_Pos(float x, float y);//座標

	//値を返すメンバ関数
	Float_Pos Pos() const;	  //座標
	float     Pos_X()const;	  //X座標
	float     Pos_Y()const;	  //Y座標
	int	      W() const;	  //幅
	int	      H() const;	  //高さ
	float     Rot()const;	  //角度(度)
	float     R()const;		  //半径
	int		  Handle(int image_num)const;  //画像番号

private:
	//メンバー変数
	Float_Pos pos_;				//座標
	int		  _image[ROT_IMAGE];//画像
	int		  _index	= 0;	//配列番号
	int		  _rot_mode	= 0;	//角度のモード
	float	  _w		= 0.0f;	//幅
	float	  _h		= 0.0f;	//高さ
	float	  _r		= 0.0f;	//半径
	float     _rot		= 0.0f;	//角度(度)

	//プレイヤー座標(現在座標)の取得
	Float2 _start_pos = { 0.0f };	//スタート座標
	Float2 _goal_pos  = { 0.0f };	//ゴール座標
	bool   _move_mode = false;		//移動させるか
	float  _goal_r    = 0.0f;		//ゴールの半径

	//メンバー関数
	void Player_Move();			//プレイヤーの移動処理
	void Player_Rot();			//プレイヤーの回転処理
};