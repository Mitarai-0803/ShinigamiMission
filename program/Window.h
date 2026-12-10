#pragma once
#include "Struct.h"
//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
const float WINDOW_SPEED = 0.1f;	//ウィンドウサイズの大きくする速度

//今のウィンドウの状態
enum
{
	MODE_CLOSE,	//閉じている状態
	MODE_OPEN,	//開いている状態
};

//今のウィンドウのサイズ
enum
{
	MODE_MINIMUM,	//最小
	MODE_MAX,		//最大
};

//今のウィンドウの中身を描画するか
enum
{
	MODE_NO_DRAW,	//描画しない
	MODE_DRAW,		//描画する
};

//---------------------------------------------------------------------------------
//	class
//---------------------------------------------------------------------------------
class Window_Screen
{
public:
	//メンバ関数
	void Init(const char* path,float x,float y, float max_scale);//初期化処理
	void Update();												 //更新処理
	void Render(int alpha, int r, int g, int b);				 //描画処理

	//デストラクタ
	~Window_Screen();

	//値を代入するメンバ関数
	void Open();  //ウィンドウを開く
	void Close(); //ウィンドウを閉じる

	//値を返すメンバ関数
	bool Open_Mode();	//開いているかどうか
	bool Size_Mode();	//最大サイズになったか
	bool Drwa_Mode();	//描画するか(中)
	float Pos_X();		//X座標
	float Pos_Y();		//Y座標

private:
	//メンバ変数
	Float_Pos pos_;			  //座標
	int		  image_;	      //画像
	float	  max_scale_;	  //最大 拡大率
	float	  scale_;	      //拡大率
	bool	  window_mode_;	  //サイズが最大になったかどうか
	bool	  open_mode_;	  //ウィンドウを開くかどうか
	bool	  draw_mode_;	  //描画するかどうか
};


