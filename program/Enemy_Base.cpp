#include "Main.h"
#include "Game.h"
#include "Enemy_Base.h"
#include "Background.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern int next_scene;			//シーンの変更

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Enemy_Base::Init(const Info_E& e)//初期化処理
{
	//メンバ変数
	Pos_Init();							//座標
	scale_		= e.scale;				//サイズ
	rot_		= e.rot;				//角度(度)
	speed_		= e.speed;				//速度
	index_max_  = e.index_max;			//最大数
	max_hp_		= e.hp;					//最大HP
	hp_			= max_hp_;				//HP
	point_		= e.point;				//得点
	time_count_ = 0;					//時間
	index_nam_	= 0;					//配列番号
	GetGraphSizeF(image_[0], &w_, &h_);	//画像の幅と高さの取得
}

void Enemy_Base::Same_Update()//敵の共通更新処理
{
	//敵を下に移動させる
	pos_.y += speed_;

	//画面(背景)の下に行ったら
	if (pos_.y > Bg_H())
	{
		//敵の座標の初期化
		Pos_Init();
		//HPの初期化
		hp_ = max_hp_;
	}

	//アニメーションの更新処理
	Play_Animation(10);

	//更新処理
	Update();
}

void Enemy_Base::Update()//更新処理
{
}

void Enemy_Base::Render(int r, int g, int b) //	描画処理
{
	//輝度(色)の変更
	SetDrawBright(r, g, b);

	//敵の描画
	DrawRotaGraphF(pos_.x + camera_x, pos_.y + camera_y, scale_, TO_RADIAN(0.0f), image_[index_nam_], true);

	//輝度(色)の変更を元に戻す
	SetDrawBright(255, 255, 255);
}

void Enemy_Base::Image_Load(const char* path_str)
{
	Load_Animation(path_str);//アニメーションの読み込み
}

//---------------------------------------------------------------------------------
//	デストラクタ
//---------------------------------------------------------------------------------
Enemy_Base::~Enemy_Base()
{
	for (int i = 0; i < ANIMATION_MAX; i++)
	{
		DeleteGraph(image_[i]);
	}
}
//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
//HPの描画
void Enemy_Base::Hp_Render()
{
	//敵のHPの描画
	DrawFormatStringF((pos_.x + camera_x) - 20, (pos_.y + camera_y) + 80, GetColor(255, 255, 255), "HP:%d", Hp());
}

//アニメーションの読み込み 
//引数：ファイルのパス(文字列)を渡す
void Enemy_Base::Load_Animation(const char* path_str)
{
	//アニメーションの読み込み
	for (int i = 0; i < ANIMATION_MAX; i++)//画像の数
	{
		//パスの作成
		sprintf_s(path_, path_str, i + 1);

		//そのパスを代入
		image_[i] = LoadGraph(path_);//画像番号の取得
	}
}

//アニメーションの更新処理
void Enemy_Base::Play_Animation(int time)
{
	//時間のカウント
	time_count_++;

	//アニメーション
	//3秒たったら
	if (time_count_ >= time)
	{
		//次の配列番号にする
		index_nam_++;
		//時間のカウントをリセット
		time_count_ = 0;
	}
	//パスの最後まで行ったら
	if (index_nam_ >= ANIMATION_MAX - 1)
	{
		//0番目に戻す
		index_nam_ = 0;
	}
}

//カメラの座標なしバージョンの描画
void Enemy_Base::Single_Pos_Render(int r, int g, int b)
{
	//輝度(色)の変更
	SetDrawBright(r, g, b);

	//敵の描画
	DrawRotaGraphF(pos_.x, pos_.y, scale_, TO_RADIAN(rot_), image_[index_nam_], true);

	//輝度(色)の変更を元に戻す
	SetDrawBright(255, 255, 255);
}
//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
//X座標
float Enemy_Base::Pos_X() const
{
	return pos_.x;
}

//Y座標
float Enemy_Base::Pos_Y() const
{
	return pos_.y;
}

//幅
float Enemy_Base::W() const
{
	return w_;
}

//高さ
float Enemy_Base::H() const
{
	return h_;
}

//HP
int Enemy_Base::Hp() const
{
	return hp_;
}

//サイズ
float Enemy_Base::Scale() const
{
	return scale_;
}

//得点
int Enemy_Base::Point() const
{
	return point_;
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------
//HPの初期化
void Enemy_Base::Hp_Init(int e)
{
	hp_ = e;
}

//座標の設定
void Enemy_Base::Pos_Set(float x, float y)
{
	pos_.x = x;
	pos_.y = y;
}

//HPを減らす
void Enemy_Base::Hp_Down()
{
	hp_--;
}

//座標の初期化
void Enemy_Base::Pos_Init()
{
	pos_.x = (float)GetRand(Bg_W());
	pos_.y = (float)GetRand(Bg_H()) - Bg_H();
}

//---------------------------------------------------------------------------------
//	デバッグ描画関数
//---------------------------------------------------------------------------------
void Enemy_Base::Debug_Render() const
{
	DrawCircle(pos_.x + camera_x, pos_.y + camera_y + (h_ / 2.0f) / (10.0f - scale_), (w_ / 2.0f) / (10.0f - scale_), GetColor(255, 0, 0), FALSE);
}