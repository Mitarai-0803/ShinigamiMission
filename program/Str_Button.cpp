#include "Str_Button.h"
#include "Game.h"
#include "Font.h"
#include "Main.h"
#include "Function.h"
#include "Title.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern int next_scene;//シーンモード

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
Str_Button title_button[TITLE_BUTTON_MAX];	//タイトルのボタン
Str_Button name_button[NAME_BUTTON_MAX];	//名前の入力ボタン
Str_Button boss_button[BOSS_BUTTON_MAX];	//ボス戦用UIのボタン

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void Str_Button::Init(const char* str, float x, float y, int handle)//初期化処理
{
	//座標の初期化
	pos_.x = x;
	pos_.y = y;
	//フォントハンドルの取得
	font_handle_ = handle;
	//文字列の幅を取得
	Get_String_Hitbox(str);
}

void Str_Button::Update()//更新処理
{
	//マウスの座標の取得
	Float_Pos mouse = { GetMouseX(),GetMouseY() };

	//マウスと文字(四角)が当たっていたら
	if (CheckPointBoxHit_F(mouse, pos_, size_))
	{
		//色を変える(緑色)
		color_ = { 54 ,167  ,167 };
		//color_ = { 119 , 136 , 153 };

		//クリックしたら
		if (PushMouseInput(MOUSE_INPUT_LEFT))
		{
			//1回も押されていない状態の時
			if (!mode_)
			{
				//クリックされたモードに変更
				mode_ = true;
			}
		}
		//クリックされていない
		else if (PushMouseInput(MOUSE_INPUT_LEFT) == false)
		{
			//クリックの状態をリセット
			mode_ = false;
		}
	}
	else
	{
		//色を変える(白色)
		color_ = { 255,255,255 };
		//クリックの状態をリセット
		mode_ = false;
	}
}

void Str_Button::Render(const char* str)//描画処理
{
	//文字列の描画
	DrawFormatStringToHandle(pos_.x, pos_.y, GetColor(color_.r, color_.g, color_.b), font_handle_, str);
	//当たり判定の描画
	//DrawLineBox(pos_.x, pos_.y, pos_.x+size_.x, pos_.y +size_.y, GetColor(color_.r, color_.g, color_.b));
}

void Str_Button::Get_String_Hitbox(const char* str)//当たり判定を文字列から取得(四角)
{
	//文字の幅を取得
	size_.x = GetDrawStringWidthToHandle(str, -1, font_handle_);
	size_.y = 50;
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------
void Str_Button::Set_Pos(float x, float y)//座標
{
	//座標の代入
	pos_.x = x;
	pos_.y = y;
}

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
bool Str_Button::Click_Mode()//クリックの状態
{
	//クリックされた状態なら
	if (mode_ == true)
	{
		return true;
	}
	else
	{
		return false;
	}
}
