#include "Function.h"
#include "Game.h"
#include "Item.h"
#include "Main.h"

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void Item_Base::Init()//初期化処理
{
	// 落ちている状態を初期化
	drop_ = false;
}

void Item_Base::Update()//更新処理
{
	//下に動かす
	pos_.y += ITEM_SPEED;
}

void Item_Base::Render()//描画処理
{
	//アイテムが落ちているなら
	if (drop_ == true)
	{
		//アイテムを描画
		DrawRotaGraphF(pos_.x + camera_x, pos_.y + camera_y, 1.0f, 0.0f, image_, true);
	}
}

void Item_Base::Item_Efficacy()//アイテムの効果(1回だけ呼ばれる処理)
{
}

void Item_Base::Item_Efficacy_Update()//アイテムの効果(更新処理)
{
}

void Item_Base::Item_Render()//アイテム毎の描画処理
{
}

Item_Base::~Item_Base()	//デストラクタ
{
	DeleteGraph(image_);
}

void Item_Base::Debug_Render()	//デバッグの描画
{
	//当たり判定の描画
	DrawCircle(pos_.x + camera_x, pos_.y + camera_y, r_, GetColor(255, 0, 0), false);
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------
//座標をセットする
void Item_Base::Pos_Set(float x, float y)//座標
{
	pos_.x = x;
	pos_.y = y;
}

void Item_Base::Drop_Mode(bool mode)//落ちている状態を設定するモードの変更
{
	drop_ = mode;
}

void Item_Base::Image_Load(const char* path)//画像の読み込み
{
	//画像の読み込み
	image_ = LoadGraph(path);
}

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
bool Item_Base::Drop()//ドロップの状態
{
	if (drop_ == true)
	{
		return true;
	}
	return false;
}

float Item_Base::Pos_X()//X座標
{
	return pos_.x;
}

float Item_Base::Pos_Y()//Y座標
{
	return pos_.y;
}

float Item_Base::R()//半径
{
	return r_;
}
