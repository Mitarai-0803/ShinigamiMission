#pragma once
#include "Struct.h"

//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
const int   IMAGE_MAX  = 3;		//画像の枚数
const float BOSS_SPEED = 3.0f;	//ボスの移動スピード
const float BOSS_LEFT  = 600.0f;//ボスの移動限界(左)
const float BOSS_RIGHT = 600.0f;//ボスの移動限界(右)

//動くモード
enum
{
	STOP,		//止まる	　=0
	LEFT_MOVE,	//左に移動	  =1
	RIGHT_MOVE,	//右に移動	  =2
	CENTER_MOVE,//中央に移動  =3
};

//---------------------------------------------------------------------------------
//	class
//---------------------------------------------------------------------------------
class Boss_Base
{
public:
	//メンバ関数
	void Init(int boss_hp, int point,float scale);//初期化処理
	void Update();								  //更新処理
	void Render();								  //描画処理
	virtual void Atttack();						  //攻撃処理(ボスによって変えるので仮想関数化)
	virtual void Atttack_Render();				  //攻撃の描画処理(ボスによって変えるので仮想関数化)

	//デストラクタ
	~Boss_Base();

	//値を代入するメンバ関数
	void Image_Load(const char* path); //画像の読み込み

	//値を返すメンバ関数
	int		  Mode(); //行動
	Float_Pos Pos();  //座標
	float	  Pos_X();//X座標
	float	  Pos_Y();//Y座標
	float	  W();    //幅
	float	  H();    //高さ
	float	  Rot();  //角度
	float	  Scale();//拡大率
	int Hp();	  //HP
	int Max_Hp(); //MAXHP
	int Point();  //ポイント
	int Handle();//画像番号
	int hp_;	  //ボスのHP

protected:
	//メンバ変数
	int	  image_;			//画像
	int	  move_mode_;		//動くモード
	int	  last_move_mode_;	//1つ前の動くモード
	int	  frame_;			//フレーム数
	int	  max_hp_;			//最大HP
	int	  point_;			//ポイント
	float move_rot_;		//上下に動かす用の角度
	float scale_;			//拡大率
	Float_Pos pos_;			//座標
	Float_Pos size_;		//画像の幅と高さ
};