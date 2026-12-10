#pragma once
#include "Struct.h"
#include <string>

//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
const float STR_SPEED = 3.0f; //文字の動かす速度
const int ATRING_MAX  = 2;	  //文字列を動かす座標数
const int STRING_MAX  = 150;  //最大文字数

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void ResultInit();		//初期化処理
void ResultUpdate();	//更新処理
void ResultRender();	//描画処理
void ResultExit();		//終了処理

//文字列を1文字づつ出す関数
void Draw_One_String(const int STR_DRAW_TIME, const int STRING_MAX, RGB* rgb, Float_Pos* pos, int* flame,char* str);