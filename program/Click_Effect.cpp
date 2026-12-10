#include "Click_Effect.h"
#include "Main.h"
#include "Random.h"

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void Click_Effect::Init(const char* path)//初期化処理
{
	image_	   = LoadGraph(path);	//画像
	alpha_	   = 255;				//透明度
	scale_	   = 0.0f;				//拡大率
	angle_	   = 0.0f;				//角度
	click_pos_ = { 0 };				//クリック座標
}

void Click_Effect::Update()//更新処理
{
	//クリックされている状態なら
	if (mode_ == true)
	{
		//角度をランダムに変える
		angle_ = GetRandomF(360.0f);
		//サイズを大きくする
		scale_ += SCALE_SPEED;
		//不透明にする
		alpha_ = 255;
		//0.5のサイズになったら
		if (scale_ >= 0.5f)
		{
			//クリックされていないモードにする
			mode_ = false;
		}
	}
	else if (mode_ == false)
	{
		//座標の取得
		click_pos_ = { GetMouseX(),GetMouseY() };

		//サイズを小さくする(0以下にしない)
		scale_ -= SCALE_SPEED;

		if (scale_ <= 0.0f)
		{
			scale_ = 0.0f;
		}
		
		//透明にする(0以下にしない)
		alpha_ -= ALPHA_SPEED;
		if (alpha_ >= 0)
		{
			alpha_ = 0;
		}
	}
}

void Click_Effect::Render()//描画処理
{
	//ブレンドモードの変更
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha_);
	//画像の描画
	DrawRotaGraph(click_pos_.x, click_pos_.y, scale_, angle_, image_, true);
	//ブレンドモードの変更を戻す
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

Click_Effect::~Click_Effect()//デストラクタ
{
	//画像の消去
	DeleteGraph(image_);
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------
void Click_Effect::Mode_On()
{
	//クリックされたモードにする
	mode_ = true;
}