#include "Volume_Bar.h"
#include "Main.h"
#include "Function.h"
#include "Font.h"
#include "Game.h"

//---------------------------------------------------------------------------------
// 外部参照
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
// ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	int volume;	  //BGM音量
	int se_volume;//SE音量
}

//---------------------------------------------------------------------------------
// インスタンスの生成
//---------------------------------------------------------------------------------
Volume_Bar bgm;//BGM
Volume_Bar se; //SE

//---------------------------------------------------------------------------------
// 関数
//---------------------------------------------------------------------------------
void Volume_Init()//初期化処理
{
	//音量
	volume    = 0;//BGM
	se_volume = 0;//SE

	//バーの初期化
	bgm.Init(SCREEN_W / 2.0f + 130.0f, SCREEN_H / 2.0f - 50.0f);
	se.Init (SCREEN_W / 2.0f + 130.0f, SCREEN_H / 2.0f + 50.0f);
}

void Volume_Update()//更新処理
{
	//バーの更新処理
	bgm.Update(volume);
	se.Update(se_volume);
}

void Volume_Render()//描画処理
{
	//フォントを指定して音量バーの描画
	bgm.Render(Font_Handle(1));
	se.Render(Font_Handle(1));
}

//---------------------------------------------------------------------------------
// メンバ関数
//---------------------------------------------------------------------------------
void Volume_Bar::Init(float x, float y)//音量設定用のバーの初期化処理
{
	//線の座標
	pos_ = { x , y };
	size_ = { pos_.x + 255.0f, pos_.y };

	//円の座標
	circle_pos_ = { pos_.x ,pos_.y };

	//音量の初期設定
	volume_ = 0;
}

void Volume_Bar::Update(int volume)//音量設定用のバーの更新処理
{
	//マウスの座標の取得
	Float_Pos mouse = { GetMouseX(),GetMouseY() };

	//音量設定ボタン(円)を押す
	if (CheckPointCircleHit(mouse.x, mouse.y, circle_pos_.x, circle_pos_.y, VOLUME_CIRCLE_RADIUS))
	{
		//クリックされているなら
		if (CheckMouseInput(MOUSE_INPUT_LEFT))
		{
			//座標(X座標)を代入し続ける
			circle_pos_.x = mouse.x;

			//左(最小値)を超えないようにする
			if (circle_pos_.x <= pos_.x)
			{
				circle_pos_.x = pos_.x;
			}
			//右(最大値)を超えないようにする
			if (circle_pos_.x >= size_.x)
			{
				circle_pos_.x = size_.x;
			}
		}
	}

	//描画用の音量の設定(0～100)
	volume_ = ((circle_pos_.x - pos_.x) / 255.0f) * 100.0f;
}

void Volume_Bar::Render(int font)//音量設定用のバーの描画
{
	//ボリュームの描画(デバッグ用)
	DrawFormatStringToHandle(pos_.x - 150.0f, pos_.y - 20.0f, GetColor(255, 255, 255), font, "%d", volume_);

	//ボリューム設定用の描画
	DrawLineAA(pos_.x, pos_.y, size_.x, size_.y, GetColor(255, 255, 255), 10.0f);//線
	DrawLineAA(pos_.x, pos_.y, circle_pos_.x, circle_pos_.y, GetColor(volume_ * 2, 150, 100), 8.0f);//線(中)

	//DrawLineAA(pos_.x, pos_.y, size_.x, size_.y, GetColor(255, 255, 255), 10.0f);//線
	//DrawLineAA(pos_.x+10.0f, pos_.y+ 10.0f, size_.x- 10.0f, size_.y- 10.0f, GetColor(volume_*2, 150, 100), 10.0f);//線(中)

	DrawCircle(circle_pos_.x, circle_pos_.y, VOLUME_CIRCLE_RADIUS, GetColor(255, 255, 255));//円
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------
void Volume_Bar::SetVolume(int volume)//音量の設定
{
	//最小・最大音量を超えないようにする
	if (volume >= 255)
	{
		volume = 255;
	}
	else if (volume <= 0)
	{
		volume = 0;
	}
}

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
int Volume_Bar::Volume()
{
	return volume_;//音量
}