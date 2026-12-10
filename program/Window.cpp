#include "Window.h"
#include "Game.h"
#include "Main.h"
#include "Font.h"

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
Window_Screen setting_window;//設定画面
Window_Screen pause_window;  //ポーズ画面
Window_Screen boss_window;   //ボス戦選択画面

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void Window_Screen::Init(const char* path, float x, float y, float max_scale)//初期化処理
{
	//画像の読み込み
	image_ = LoadGraph(path);

	//ウィンドウの初期座標
	pos_ = { x,y };

	//拡大率の最大
	max_scale_ = max_scale;

	//拡大率の初期設定
	scale_ = 0.0f;

	//ウィンドウを開くかどうか
	open_mode_ = MODE_CLOSE;

	//サイズがMaxになったかどうか
	window_mode_ = MODE_MINIMUM;
}

void Window_Screen::Update()//更新処理
{
	//ウィンドウを開く
	if (open_mode_ == MODE_OPEN)
	{
		//サイズを大きくする
		scale_ += WINDOW_SPEED;

		//サイズが最大まで行ったら
		if (scale_ >= max_scale_)
		{
			//サイズの固定
			scale_ = max_scale_;
		
			//サイズモードを最大状態にする
			window_mode_ = MODE_MAX;

			//描画するモードにする
			draw_mode_ = MODE_DRAW;
		}
	}
	
	//ウィンドウを閉じる
	if (open_mode_ == MODE_CLOSE)
	{
		//描画しないモードにする
		draw_mode_ = MODE_NO_DRAW;

		//サイズを小さくする
		scale_ -= WINDOW_SPEED;

		//サイズが最小まで行ったら
		if (scale_ <= 0.0f)
		{
			//サイズの固定
			scale_ = 0.0f;

			//サイズモードを最小状態にする
			window_mode_ = MODE_MINIMUM;
		}
	}
}

void Window_Screen::Render(int alpha, int r, int g, int b)//描画処理
{
	//ブレンドモードの変更
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
	//四角の描画
	DrawRotaGraph(pos_.x, pos_.y, scale_, 0.0f, image_, true);
	//ブレンドモードを元に戻す
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, alpha);
}

Window_Screen::~Window_Screen()//デストラクタ
{
	DeleteGraph(image_);
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------
void Window_Screen::Open()//開くモードにする
{
	open_mode_ = MODE_OPEN;
}

void Window_Screen::Close()//閉じるモードにする
{
	open_mode_ = MODE_CLOSE;
}

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
bool Window_Screen::Open_Mode()//開いているか
{
	return open_mode_;
}

bool Window_Screen::Size_Mode()//最大サイズになったか
{
	return window_mode_;
}

bool Window_Screen::Drwa_Mode()//描画するか
{
	return draw_mode_;
}

float Window_Screen::Pos_X()//X座標
{
	return pos_.x;
}

float Window_Screen::Pos_Y()//Y座標
{
	return pos_.y;
}
