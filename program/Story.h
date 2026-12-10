#pragma once
#include "Game.h"
#include "Image.h"
#include "One_Line_Char_Draw.h"
#include "Struct.h"

//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
//文字列の行数
const int LINE_MAX = 3;

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	ストーリーclass
//	テキストボックスや喋っているキャラのアイコンを出すクラス
//---------------------------------------------------------------------------------
class Story
{
public:
	//メンバ関数
	void Init(const char* str[LINE_MAX], int icon_image);    //初期化処理
	void Update();  //更新処理
	void Render(float y);  //描画処理

	//デストラクタ
	~Story();

	//値を代入するメンバ関数
	void Icon_Text_Change(const char* str[LINE_MAX], int icon_image);//描画するテキストとアイコンの変更

	//値を返すメンバ関数
	bool Draw_Text_Max();//描画テキストが全て出たか

private:
	//メンバ変数
	//テキストボックスの座標
	Int_Pos _text_box_pos_1;//左上
	Int_Pos _text_box_pos_2;//右下
	int		_radias;		//半径

	//アイコン
	int	  _icon_image;//画像
	Int_Pos _icon_pos;//座標

	//テキストボックスの三角
	int	  _triangle_image;		 //画像
	int	  _triangle_swing_width; //画像のふり幅
	Int_Pos _triangle_pos;		 //座標

	//1文字ずつ描画するテキスト(3行)
	One_Line_Char_Draw _text[LINE_MAX];	//テキスト
	int _text_line_index;				//描画テキストの行数(配列番号)
	bool _drwa_text_max;				//描画テキストが全て出たか
};