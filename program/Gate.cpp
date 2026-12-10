#include "Game.h"
#include "Main.h"
#include "Gate.h"
#include "Hit.h"
#include "Struct.h"
#include "Window.h"
#include "Background.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern int			 scene_mode;	//シーン用変数
extern int			 score_count;	//スコア
extern Window_Screen boss_window;	//ボス戦選択画面

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	int  hint;			//ヒント画像
	bool boss_ui_draw;	//ボス戦用UIの表示モード
}

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
Gate gate;	  //ゲート
Gate hit_gate;//当たっている時のゲート

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Gate_Init()//ゲートの初期化処理
{
	//ゲート画像の読み込みと座標設定
	gate.Init( Bg_W() / 2 + camera_x, Bg_H() / 2 + camera_y);
	hit_gate.Init( Bg_W() / 2 + camera_x, Bg_H() / 2 + camera_y);
}

void Gate_Update()//ゲートの更新処理
{
	gate.Update(Bg_W() / 2 + camera_x, Bg_H() / 2 + camera_y);
	hit_gate.Update(Bg_W() / 2 + camera_x, Bg_H() / 2 + camera_y);

	//ゲートにプレイヤーが当たっている
	if (Player_Gate_Hit())
	{
		//右クリックされたら
		if (PushMouseInput(MOUSE_INPUT_RIGHT))
		{
			//スコアが500以上なら
			if (score_count >= 500)
			{
				//ウィンドウを開く
				boss_window.Open();

				//ボス戦用UIの表示するシーンに変更
				scene_mode = BOSS_UI;
			}
		}
	}
}

void Gate_Render()//ゲートの描画処理
{
	//ゲートの描画
	gate.Render();

	//スコアが500以上かつゲートにプレイヤーが当たっているなら
	if (score_count >= 500&& Player_Gate_Hit())
	{
		//ゲートの描画
		hit_gate.Render();
		//ヒント画像の描画
		DrawGraph(Bg_W() / 2 + camera_x - 22, Bg_H() / 2 + camera_y - 160, hint, true);
	}
}

void Gate_Image_Load()//ゲートの画像の読み込み処理
{
	//ゲート画像の読み込み
	gate.Image_Load("Image/Gate/gate (%d).png");
	//当たった時のゲート画像の読み込み
	hit_gate.Image_Load("Image/Gate/Hit_Gate/gate (%d).png");
	//ヒント画像の読み込み
	hint = LoadGraph("Image/Gate/Hint/hint.png");
}


Float_Pos Gate_Pos()//座標
{
	return gate.Pos();
}

float Gate_Pos_X()//X座標
{
	return gate.Pos_X();
}

float Gate_Pos_Y()//Y座標
{
	return gate.Pos_Y();
}

float Gate_Radius()//半径
{
	return gate.Radius();
}

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void Gate::Init( float x, float y)//初期化処理
{
	//座標
	pos_.x = x;
	pos_.y = y;
	//半径
	radius_ = 30.0f;
}

void Gate::Update(float x, float y)//更新処理
{
	//カメラの位置が常に変わるので座標を常に更新
	pos_.x = x;
	pos_.y = y;

	//フレームが10になったら次の画像にする処理
	frame_++;
	if (frame_ % 10 == 0)
	{
		index_++;
		//もし画像番号が最大なら0番目に戻す
		if (index_ >= GATE_IMAGE_MAX - 1)
		{
			index_ = 0;
		}
		frame_ = 0;
	}
}

void Gate::Render()//描画処理
{
	//ゲート画像の描画
	DrawRotaGraph(pos_.x, pos_.y, 0.15f, 0.0f, image_[index_], true);
}


Gate::~Gate()//デストラクタ
{
	//画像ハンドルの削除
	for (int i = 0; i < GATE_IMAGE_MAX; i++)
	{
		DeleteGraph(image_[i]);
	}
}

//---------------------------------------------------------------------------------
// 値を代入するメンバ関数
//---------------------------------------------------------------------------------
void Gate::Image_Load(const char* path)//画像の読み込み処理
{
	//画像の読み込み
	for (int i = 0; i < GATE_IMAGE_MAX; i++)
	{
		//作成したパス用
		char new_path[100];

		//パスの作成
		sprintf_s(new_path, path, i + 1);

		image_[i] = LoadGraph(new_path);
	}
}

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
Float_Pos Gate::Pos()
{
	return pos_;
}
float Gate::Pos_X()
{
	return pos_.x;
}
float Gate::Pos_Y()
{
	return pos_.y;
}
float Gate::Radius()
{
	return radius_;
}
