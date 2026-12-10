#include "Main.h"
#include "Boss_Base.h"
#include "Random.h"
#include "Game.h"
#include "Background.h"
#include "Boss_Shot.h"
#include "Enemy_Base.h"
#include "Load.h"
#include "Hit.h"
#include "Player.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern int		  scene_mode;				//シーン番号
extern int		  next_scene;			    //次のシーン番号
extern int        score_count;				//スコア
extern int        recast_time;				//無敵時間のリキャスト
extern Boss_Shot  boss_shot[BOSS_SHOT_MAX];	//ボス1の弾

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void Boss_Base::Init( int boss_hp, int point, float scale)//初期化処理
{
	//動くモードの初期化
	move_mode_ = STOP;

	//1つ前のモード
	last_move_mode_ = CENTER_MOVE;

	//フレーム数
	frame_ = 0;

	//座標の初期化
	pos_ = { (Bg_W() / 2.0f), 150.0f };

	//HP
	hp_ = boss_hp;

	//最大HP
	max_hp_ = boss_hp;

	//上下に動かす用の角度
	move_rot_ = 0.0f;

	//大きさ
	scale_ = scale;

	//ポイント
	point_ = point;
}

void Boss_Base::Update()//更新処理
{
	//ボスの行動パターン
	switch (move_mode_)
	{
	case STOP://止まる
		frame_++;

		//5秒以上になったら
		if (frame_ >= (60 * 5))
		{
			//前の行動と同じだったらループし続ける
			while (true)
			{
				//次の行動をランダムに
				move_mode_ = GetRandomI(LEFT_MOVE, CENTER_MOVE);

				//前の行動と違うならループを抜ける
				if (last_move_mode_ != move_mode_)
				{
					break;
				}
			}
		}
		break;

	case LEFT_MOVE://左に移動
		frame_ = 0;

		pos_.x -= BOSS_SPEED;

		//右に一定数移動したらそこで固定
		if (pos_.x <= (Bg_W() / 2.0f) - BOSS_RIGHT)
		{
			//1つ前のモードに設定
			last_move_mode_ = LEFT_MOVE;

			//止まるモードに変更
			move_mode_ = STOP;
		}
		break;

	case RIGHT_MOVE://右に移動
		frame_ = 0;

		pos_.x += BOSS_SPEED;

		//左に一定数移動したらそこで固定
		if (pos_.x >= (Bg_W() / 2.0f) + BOSS_LEFT)
		{
			//1つ前のモードに設定
			last_move_mode_ = RIGHT_MOVE;

			//止まるモードに変更
			move_mode_ = STOP;
		}
		break;

	case CENTER_MOVE://中央に移動
		frame_ = 0;

		//左だったら
		if (last_move_mode_ == RIGHT_MOVE)
		{
			pos_.x -= BOSS_SPEED;

			//右に一定数移動したらそこで固定
			if (pos_.x <= (Bg_W() / 2.0f))
			{
				//1つ前のモードに設定
				last_move_mode_ = CENTER_MOVE;

				//止まるモードに変更
				move_mode_ = STOP;
			}
		}
		//右だったら
		else if (last_move_mode_ == LEFT_MOVE)
		{
			pos_.x += BOSS_SPEED;

			//右に一定数移動したらそこで固定
			if (pos_.x >= (Bg_W() / 2.0f))
			{
				//1つ前のモードに設定
				last_move_mode_ = CENTER_MOVE;

				//止まるモードに変更
				move_mode_ = STOP;
			}
		}
		else
		{
			//1つ前のモードに設定
			last_move_mode_ = CENTER_MOVE;

			//止まるモードに変更
			move_mode_ = STOP;
		}
		break;
	}

	//上下させる処理
	move_rot_ += 1.5f;
	pos_.y = 150.0f + 30.0f * sinf(TO_RADIAN(move_rot_));

	//攻撃処理
	Atttack();

	//HPが無くなったらシーンを変更する処理
	if (hp_ <= 0)
	{
		//HPを0で固定する処理
		hp_ = max_hp_;

		//無敵時間の初期化
		recast_time = 0;
		
		// シーンの変更をする
		next_scene = GAME;
		transition_1.Move_On();
	}
}

void Boss_Base::Render()//描画処理
{
	//攻撃の描画処理
	Atttack_Render();

	//ボスの描画
	DrawRotaGraphF(pos_.x + camera_x, pos_.y + camera_y, scale_, 0.0f, image_, true);
}

void Boss_Base::Atttack()//攻撃処理(ボスによって変えるので仮想関数化)
{
}

void Boss_Base::Atttack_Render()//攻撃の描画処理(ボスによって変えるので仮想関数化)
{
}

Boss_Base::~Boss_Base()//デストラクタ
{
	DeleteGraph(image_);
}

void Boss_Base::Image_Load(const char* path)//画像の読み込み
{
	//画像の読み込み
	image_ = LoadGraph(path);

	//画像の幅と高さ
	GetGraphSizeF(image_, &size_.x, &size_.y);
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
int Boss_Base::Mode()//行動
{
	return move_mode_;
}

Float_Pos Boss_Base::Pos()//座標
{
	return pos_;
}

float Boss_Base::Pos_X()//X座標
{
	return pos_.x;
}

float Boss_Base::Pos_Y()//Y座標
{
	return pos_.y;
}

float Boss_Base::W()//幅
{
	return size_.x;
}

float Boss_Base::H()//高さ
{
	return size_.y;
}

float Boss_Base::Rot()//角度
{
	return move_rot_;
}

float Boss_Base::Scale()//拡大率
{
	return scale_;
}

int Boss_Base::Hp()//HP
{
	return hp_;
}

int Boss_Base::Max_Hp()//最大HP
{
	return max_hp_;
}

int Boss_Base::Point()//ポイント
{
	return point_;
}

int Boss_Base::Handle()//画像番号
{
	return image_;
}