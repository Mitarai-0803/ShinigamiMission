#include "Main.h"
#include "Game.h"
#include "Struct.h"
#include "Background.h"
#include "Player.h"

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
//ゲームシーン
Background bg[BG_MAX];				//背景
Background bg_lantern_1[BG_MAX];	//ランタン1
Background bg_lantern_2[BG_MAX];	//ランタン2
Background bg_cloud[BG_MAX];		//雲

//ランキングシーン
Background bg_Ranking;//ランキングの背景

//名前入力シーン
Background bg_name;	//名前の入力の背景

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Bg_ImageLoad()//背景の画像の読み込み処理
{
	for (int i = 0; i < BG_MAX; i++)
	{
		//パスを渡して初期化
		bg[i].Init("Image/Background/bg.png");
		bg_lantern_1[i].Init("Image/Background/bg1.png");
		bg_lantern_2[i].Init("Image/Background/bg2.png");
		bg_cloud[i].Init("Image/Background/bg_cloud.png");
	}
}

void Bg_Init()//初期化処理
{
	for (int i = 0; i < BG_MAX; i++)
	{
		//iが0なら
		if (i == 0)
		{
			//初期座標の設定
			bg[i].Set_Pos(0.0f, 0.0f);
			bg_lantern_1[i].Set_Pos(0.0f, 0.0f);
			bg_lantern_2[i].Set_Pos(0.0f, 0.0f);
			bg_cloud[i].Set_Pos(0.0f, 0.0f);
		}
		else//iが0じゃないなら座標を高さ分上に設定する処理
		{
			bg[i].Set_Pos(0.0f, -bg[i].H());
			bg_lantern_1[i].Set_Pos(0.0f, -bg_lantern_1[i].H());
			bg_lantern_2[i].Set_Pos(0.0f, -bg_lantern_2[i].H());
			bg_cloud[i].Set_Pos(0.0f, -bg_cloud[i].H());
		}
	}
}

void Bg_Update()//更新処理
{
	for (int i = 0; i < BG_MAX; i++)
	{
		//更新処理
		bg[i].Update();
		bg_lantern_1[i].Update();
		bg_lantern_2[i].Update();
		bg_cloud[i].Update();
	}
}

void Bg_Render()//描画処理
{
	for (int i = 0; i < BG_MAX; i++)
	{
		//描画処理
		bg[i].Render(1.0f, false, true, 100.0f);
		bg_lantern_2[i].Render(1.0f, false, true, 10.0f);
		bg_lantern_1[i].Render(1.0f, false, true, 5.0f);
		bg_cloud[i].Render(1.0f, false, true, 40.0f);
	}
}

void Bg_Exit()//終了処理
{
	for (int i = 0; i < BG_MAX; i++)
	{
		bg[i]		   .~Background();
		bg_lantern_2[i].~Background();
		bg_lantern_1[i].~Background();
		bg_cloud[i]    .~Background();
	}
}

void Bg_Set_Pos(float x, float y)//座標を設定
{
	return bg[0].Set_Pos(x, y);
}

Float_Pos Bg_Pos() //座標を返す
{
	return bg[0].Pos();
}

float Bg_Pos_X() //X座標を返す
{
	return bg[0].Pos_X();
}

float Bg_Pos_Y() //Y座標を返す
{
	return bg[0].Pos_Y();
}

float Bg_W() //画像の幅を返す
{
	return bg[0].W();
}

float Bg_H() //画像の高さを座標を返す
{
	return bg[0].H();
}




//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void Background::Init(const char* path_str)//初期化処理
{
	//背景の初期設定
	pos_.y = 0.0f;

	//背景の初期設定
	image_ = LoadGraph(path_str);
	GetGraphSizeF(image_, &w_, &h_);//背景の画像の幅の取得
	pos_.x = (SCREEN_W / 2.0f);
	pos_.y = (SCREEN_H / 2.0f);
}

void Background::Update()//更新処理
{
	//下に移動する処理
	pos_.y += BG_SPEED;

	//画面の外に消えたら上に戻す処理
	if (pos_.y >= h_)
	{
		pos_.y = -h_;
	}
}

void Background::Render(float size, bool center, bool camera_mode, float camera)//描画処理
{
	//中心座標
	if (center == true)
	{
		if (camera_mode == true)
		{
			//背景の描画
			DrawRotaGraphF(pos_.x + camera_x, pos_.y + camera_y, size, 0.0f, image_, TRUE);
		}
		else
		{
			//背景の描画
			DrawRotaGraphF(pos_.x, pos_.y, size, 0.0f, image_, TRUE);
		}
	}

	//左上座標
	else if (center == false)
	{
		if (camera_mode == true)
		{
			//背景の描画
			DrawGraphF(pos_.x + camera_x + (Player_Pos_X() / camera), pos_.y + camera_y + (Player_Pos_Y() / camera), image_, TRUE);
		}
		else
		{
			//背景の描画
			DrawGraphF(pos_.x, pos_.y, image_, TRUE);
		}
	}
}

Background::~Background()//終了処理
{
	DeleteGraph(image_);
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------
void Background::Set_Pos(float x, float y)
{
	pos_.x = x;
	pos_.y = y;
}

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
Float_Pos Background::Pos() const
{
	return pos_;
}

float Background::Pos_X() const
{
	return pos_.x;
}

float Background::Pos_Y() const
{
	return pos_.y;
}

float Background::W() const
{
	return w_;
}

float Background::H() const
{
	return h_;
}
