#include "Game.h"
#include "Image.h"
#include "Main.h"
#include "Player.h"
#include "Random.h"
#include "Shot_Base.h"
#include "Function.h"

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
Shot_Base shot[SHOT_MAX];//弾

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void Shot_Base::Init(float x, float y)//初期化処理
{
	//座標の初期化
	pos_.x = x;
	pos_.y = y;
	//角度の初期化
	rot_ = 0.0f;
	//拡大率の初期化
	scale_ = 1.0f;
	//弾の状態の初期化
	mode_ = MODE_WAIT;	//飛んでいない状態から開始
	//画像の幅と高さの取得
	GetGraphSizeF(image_[0], &size_.x, &size_.y);
}

void Shot_Base::Update(float pos_x, float pos_y, float size_x, float size_y, const float speed)//更新処理
{
	//攻撃の移動処理（飛んでいる時）
	if (mode_ == MODE_MOVE)
	{
		//向いている方向に移動
		pos_.x += speed * GetLength_RotSotte(TO_RADIAN(rot_));//X方向
		pos_.y += speed * GetLength_RotMukai(TO_RADIAN(rot_));//Y方向

		//画面の外に行ったら飛ばない状態にする
		Float_Pos pos = { pos_x - camera_x , pos_y - camera_y };
		Float_Pos size = { (pos_x + size_x) - camera_x ,(pos_y + size_y) - camera_y };
		if (CheckPointBoxHit_F(pos_, pos, size) == false)
		{
			mode_ = MODE_WAIT;
		}
	}
}

void Shot_Base::Render(int image_index)//描画処理
{
	//動いている状態なら
	if (mode_ == MODE_MOVE)
	{
		//描画する
		DrawRotaGraphF(pos_.x + camera_x, pos_.y + camera_y, scale_, 0.0f, image_[image_index - 1], true);
	}
}

void Shot_Base::Image_Load(const char* path, const int path_max)
{
	//画像の最大数の取得
	image_max_ = path_max;

	//画像の読み込み
	for (int i = 0; i < path_max; i++)
	{
		char new_path[120];
		//パスの作成
		sprintf_s(new_path, path, i + 1);
		//弾の初期化
		image_[i] = LoadGraph(new_path);
	}
}

Shot_Base::~Shot_Base()//デストラクタ
{
	for (int i = 0; i < image_max_; i++)
	{
		DeleteGraph(image_[i]);
	}
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------
void Shot_Base::Set_Pos_Rot(float x, float y, float rot)//座標と角度
{
	//座標の設定
	pos_.x = x;
	pos_.y = y;
	//角度の設定
	rot_ = rot;
}

void Shot_Base::Set_Scale(float scale)//拡大率
{
	scale_ = scale;
}

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
float Shot_Base::Pos_X()//X座標
{
	return pos_.x;
}

float Shot_Base::Pos_Y()//Y座標
{
	return pos_.y;
}
float Shot_Base::W()//幅
{
	return size_.x;
}

float Shot_Base::H()//高さ
{
	return size_.y;
}