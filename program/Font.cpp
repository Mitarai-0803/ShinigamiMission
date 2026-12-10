#include "Main.h"
#include "Game.h"
#include "Font.h"

//---------------------------------------------------------------------------------
//	変数の宣言
//---------------------------------------------------------------------------------
namespace
{
	//フォントのハンドル
	int font_handle[FONT_MAX];
}

//---------------------------------------------------------------------------------
//	初期化処理
//---------------------------------------------------------------------------------
void Font_Init()
{
	//大
	font_handle[0] = LoadFontDataToHandle("Font/FOT-ラグランパンチ Std UB_70.dft");
	font_handle[1] = LoadFontDataToHandle("Font/FOT-ラグランパンチ Std UB_50.dft");
	font_handle[2] = LoadFontDataToHandle("Font/FOT-ラグランパンチ Std UB_40.dft");
	font_handle[3] = LoadFontDataToHandle("Font/FOT-ラグランパンチ Std UB_30.dft");
	font_handle[4] = LoadFontDataToHandle("Font/FOT-ラグランパンチ Std UB_25.dft");
	font_handle[5] = LoadFontDataToHandle("Font/FOT-ラグランパンチ Std UB_10.dft");
	//小
}

//---------------------------------------------------------------------------------
//	終了処理
//---------------------------------------------------------------------------------
void Font_Exit()
{
	//フォントデータの削除
	for (int i = 0; i < FONT_MAX; i++)
	{
		DeleteFontToHandle(font_handle[i]);
	}
}

//---------------------------------------------------------------------------------
//	値を返す関数
//---------------------------------------------------------------------------------
int Font_Handle(int index)//フォントのハンドル
{
	//配列番号が範囲内か
	if (index >= 0 || index <= FONT_MAX - 1)
	{
		//範囲内なら返す
		return font_handle[index];
	}
	else
	{
		return -1;
	}
}
