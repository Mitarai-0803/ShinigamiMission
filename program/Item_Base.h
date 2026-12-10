#pragma once
#include "Struct.h"

//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
const float ITEM_SPEED = 1.0f;//動かすスピード
const float ITEM_R     = 16.0f;//アイテムの当たり判定の半径

//---------------------------------------------------------------------------------
//	class
//---------------------------------------------------------------------------------
class Item_Base
{
public:
	//メンバ関数
	void Init();					//初期化処理
	void Update();					//更新処理
	void Render();					//描画処理
	void Image_Load(const char* path);//画像の読み込み処理
	virtual void Item_Efficacy();	//アイテムの効果(1回だけ呼ばれる処理)
	virtual void Item_Efficacy_Update();//アイテムの効果(更新処理)
	virtual void Item_Render();	//アイテム毎の描画処理

	//デストラクタ
	~Item_Base();

	//値を代入するメンバ関数
	void Pos_Set(float x, float y);			//座標
	void Drop_Mode(bool mode);				//描画

	//値を返すメンバ関数
	bool Drop();  //ドロップの状態
	float Pos_X();//X座標
	float Pos_Y();//Y座標
	float R();	  //半径

	//デバッグの描画
	void Debug_Render();

private:
	// 座標
	Float_Pos pos_ = { 0.0f, 0.0f };

	// 使用画像
	int image_ = 0;

	// 当たり判定の半径
	float r_ = ITEM_R;

	// 落ちている状態かどうか
	bool drop_ = false;
};
