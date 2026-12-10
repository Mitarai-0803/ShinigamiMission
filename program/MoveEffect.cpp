#include "Main.h"
#include "MoveEffect.h"
#include "Game.h"


//アニメーションを読み込む
void MoveEffect::Load(const char* path_str,int sheet_nam,bool play)
{
	// エフェクト用の画像読み込み処理
	effect1_img_ = LoadGraph(path_str);								 // 画像の読み込み
	GetGraphSizeF(effect1_img_, &effect1_size_.x, &effect1_size_.y); // 画像全体のサイズの取得
	effect1_div_size_ = {											 // 画像の分割後のサイズ
		effect1_size_.x / sheet_nam,								 // 画像全体サイズ ÷ 分割数で1つの大きさを求める
		effect1_size_.y												 // 横方向（X）分割の画像のみしか扱わないので、縦方向のサイズは同じ
	};

	// エフェクトの再生速度の設定
	effect1_speed_ = 5;

	// エフェクト再生に必要な変数を0に戻す
	effect1_frame_ = 0;
	effect1_src_x_ = 0;
	effect1_is_play_ = false;

	// エフェクトの描画位置の設定
	effect1_pos_ = { SCREEN_W/2, SCREEN_W / 2 };

	//ループ再生をするかしないか
	effect1_is_loop_ = play;
}

//アニメーションの更新処理
void MoveEffect::Update()
{
	// エフェクトの更新処理
	if (effect1_is_play_ == true)
	{
		// effect1_speedフレームに1回、画像の切り抜き範囲を移動する
		++effect1_frame_;
		effect1_frame_ %= effect1_speed_;
		if (effect1_frame_ == 0)
		{
			effect1_src_x_ += effect1_div_size_.x;
			if (effect1_src_x_ > effect1_size_.x)
			{
				effect1_is_play_ = false;
			}
		}
	}
	if (effect1_is_play_ == false)
	{
		// エフェクト再生に必要な変数を0に戻す
		effect1_frame_ = 0;
		effect1_src_x_ = 0;
		//ループフラグがtrueなら
		if (effect1_is_loop_ == true)
		{
			effect1_is_play_ = true;
		}
		else
		{
			effect1_is_play_ = false;
		}
	}
}

//アニメーションを再生
void MoveEffect::Play()
{
	effect1_is_play_ = true;
}

//アニメーションを描画
void MoveEffect::Draw(const int rate)
{
	if (effect1_is_play_ == true)
	{
		DrawRectRotaGraph(effect1_pos_.x, effect1_pos_.y,	// 描画位置
			effect1_src_x_, 0,								// 画像切り抜き位置
			effect1_div_size_.x, effect1_div_size_.y,		// 画像ひとつのサイズ
			rate, 0, effect1_img_, TRUE);
	}
}

//終了処理
void MoveEffect::Exit()
{
	DeleteGraph(effect1_img_);
}

//座標の取得
void MoveEffect::Pos_Set(float x,float y)
{
	effect1_pos_.x = x;
	effect1_pos_.y = y;
}
