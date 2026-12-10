#include "Font.h"
#include "Main.h"
#include "Player.h"
#include "Player_Hp.h"
#include "Random.h"

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
//現在のHPの数
int player_hp_nam;

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
Player_Hp player_hp[PLAYER_HP_MAX];//プレイヤーHP

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Player_HP_Init()//プレイヤーのHPの初期化処理
{
	//HPをMaxから始める
	player_hp_nam = PLAYER_HP_MAX;
	
	//HPの初期化
	for (int i = 0; i < PLAYER_HP_MAX; i++)
	{
		player_hp[i].Init("Image/Ui/hp.png", 130.0f+(70.0f *i), 50.0f);
	}
}

void Player_HP_Update()//プレイヤーのHPの更新処理
{
	//HPの更新処理
	for (int i = 0; i < PLAYER_HP_MAX; i++)
	{
		player_hp[i].Update();
	}

	//HPがMAX以上にならないようにする処理
	if (player_hp_nam >= PLAYER_HP_MAX)
	{
		player_hp_nam = PLAYER_HP_MAX;
	}
}

void Player_HP_Render()//プレイヤーのHPの描画処理
{
	for (int i = 0; i < player_hp_nam; i++)
	{
		//HPの文字の描画
		DrawFormatStringToHandle(10 ,20, GetColor(255, 255, 255), Font_Handle(1), "HP：");
		//HPの描画
		player_hp[i].Render();
	}
}

int Player_HP()//現在のプレイヤーのHP
{
	return player_hp_nam;
}

void Player_HP_Add()//現在のプレイヤーのHPを増やす
{
	player_hp_nam++;
}

void Player_HP_Reduce()//現在のプレイヤーのHPを減らす
{
	player_hp_nam--;
}

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void Player_Hp::Init(const char* path_str,float x,float y)//プレイヤーのHPの初期化
{
	//画像の読み込み
	image_ = LoadGraph(path_str);
	//高さと幅の取得
	GetGraphSize(image_, &w_, &h_);
	//座標の初期設定
	pos_.x = x;
	pos_.y = y;
	//座標の取得
	center_pos_y_ = pos_.y;
}

void Player_Hp::Update()//プレイヤーのHPの更新処理
{
	//HPを上下させる処理
	//角度を足していく
	move_rot_ += GetRandomF(2.0f, 4.0f);

	//左右に揺らす処理
	pos_.y = center_pos_y_ + 10.0f * GetLength_RotMukai(TO_RADIAN(move_rot_));
}

void Player_Hp::Render()//プレイヤーのHPの描画
{
	//プレイヤーのHPの描画
	DrawRotaGraph(pos_.x + 50.0f, pos_.y, 1.0f, 0.0f, image_, true);

	////中の円の描画
	//DrawCircle(pos_.x + 50.0f, pos_.y, 20, GetColor(255, 0, 0), true);
	////外枠の円の描画
	//DrawCircle(pos_.x + 50.0f, pos_.y, 20, GetColor(255, 255, 255), false);
}

Player_Hp::~Player_Hp()//デストラクタ
{
	DeleteGraph(image_);
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------
void Player_Hp::Set_Pos(float x,float y)//座標の設定
{
	pos_.x = x;
	pos_.y = y;
}

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
Float_Pos Player_Hp::Pos()const
{
	return pos_;
}

float Player_Hp::Pos_Y() const
{
	return pos_.y;
}

float Player_Hp::Pos_X() const
{
	return pos_.x;
}