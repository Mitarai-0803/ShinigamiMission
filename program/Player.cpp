#include "Main.h"
#include "Game.h"
#include "Player.h"
#include "Function.h"
#include "Font.h"
#include "Float2.h"
#include "Background.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern int		  recast_time;	//無敵時間
extern int		  next_scene;	//シーンモード

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
Player player;//プレイヤー

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Player_Init()//初期化処理
{
	//プレイヤーの初期化処理
	player.Init();
}

void Player_Update()//更新処理
{
	//プレイヤーの更新処理
	player.Update();
}

void Player_Render()//描画処理
{
	//プレイヤーの描画処理
	player.Render();
}

void Player_Exit()//終了処理
{
	//デストラクタの呼び出し
	player.~Player();
}

void Player_ImageLoad()//画像の読み込み処理
{
	//プレイヤーの画像読み込み処理
	player.Image_Load("Image/PLayer/player%d.png");
}

void Player_Set_Pos(float pos_x, float pos_y)//座標の設定
{
	return player.Set_Pos(pos_x, pos_y);
}

Float_Pos Player_PosF()	//座標を返す
{
	return player.Pos();
}

float Player_Pos_X() //Ｘ座標を返す
{
	return player.Pos_X();
}

float Player_Pos_Y() //Ｙ座標を返す
{
	return player.Pos_Y();
}

int Player_W() //画像の幅を返す
{
	return player.W();
}

int Player_H() //画像の高さを返す
{
	return player.H();
}

float Player_Rot() //角度を返す
{
	return player.Rot();
}

float Player_R() //半径を返す
{
	return player.R();
}

int Player_Handle(int image_num) //画像番号を返す
{
	return player.Handle(image_num);
}

//---------------------------------------------------------------------------------
//	メンバー関数
//---------------------------------------------------------------------------------
void Player::Init()	//初期化処理
{
	Set_Pos(Bg_W() / 2.0f, Bg_H() / 2.0f);
	GetGraphSizeF(_image[0], &_w, &_h);//背景の画像の幅の取得
	_rot = 0.0f; //角度(度)
	_r   = 30.0f;//半径

	//スタート座標
	_start_pos.x = pos_.x;
	_start_pos.y = pos_.y;
	//ゴール座標
	_goal_pos.x = pos_.x;
	_goal_pos.y = pos_.y;
	//移動させるか
	_move_mode = false;
	//ゴールの半径
	_goal_r = 0.0f;
}

void Player::Update() //更新処理
{
	//プレイヤーの移動処理
	Player_Move();

	//プレイヤーの回転処理
	Player_Rot();
}

void Player::Render() //描画処理
{
	//プレイヤーとゴール地点をつなぐ線の描画
	DrawLineAA(pos_.x + camera_x, pos_.y + camera_y, _goal_pos.x + camera_x, _goal_pos.y + camera_y, GetColor(0, 255, 255), 3.0f);

	//プレイヤーの行く先の地点の描画(円)
	DrawCircleAA(_goal_pos.x + camera_x, _goal_pos.y + camera_y, _goal_r, 30.0f, GetColor(0, 255, 255), true);

	//点滅処理
	if (recast_time%5 == 0)
	{
		//プレイヤーの描画
		DrawRotaGraphF(pos_.x + camera_x, pos_.y + camera_y, PLAYER_IMAGE_SCALE, 0.0f, _image[_index - 1], TRUE);
	}
}

void Player::Image_Load(const char* pat_hstr)
{
	//プレイヤーの初期化
	for (int i = 0; i < ROT_IMAGE; i++)
	{
		//パスの文字列を入れるローカル変数
		char path[255];
		sprintf_s(path, pat_hstr, i + 1); //パスの作成
		_image[i] = LoadGraph(path);      //画像の読み込み
	}
}

Player::~Player()	//デストラクタ
{
	for (int i = 0; i < ROT_IMAGE; i++)
	{
		//グラフィックハンドルの削除
		DeleteGraph(_image[i]);//プレイヤー
	}
}

//プレイヤーの移動処理
void Player::Player_Move()
{
	//幅と高さを拡大率で計算
	int w = (unsigned int)(_w * PLAYER_IMAGE_SCALE / 2.0f);
	int h = (unsigned int)(_h * PLAYER_IMAGE_SCALE / 2.0f);

	if (PushMouseInput(MOUSE_INPUT_LEFT) && !_move_mode)
	{
		// マウス座標の取得
		Float_Pos mouse = { (float)GetMouseX() - camera_x ,(float)GetMouseY() - camera_y };
		//クリックの範囲の取得
		Float_Pos pos   = { ((_w * PLAYER_IMAGE_SCALE) / 2.0f),((_h * PLAYER_IMAGE_SCALE) / 2.0f) };
		Float_Pos size  = { Bg_W() - (pos.x * 2.0f) ,Bg_H() - (pos.y * 2.0f) };

		//画面内(行動範囲内)なら
		//左右上下
		if (CheckPointBoxHit_F(mouse, pos, size) == true)
		{
			//ゴール座標の設定
			_goal_pos.x = mouse.x;
			_goal_pos.y = mouse.y;

			// 動かすモードに変更
			_move_mode = true;
		}
	}

	//ゴール座標についている状態なら
	if (_move_mode == false)
	{
		//ゴールの円の半径を大きくする
		_goal_r -= GOAL_RADIAS_SPEED;

		//0以下になったら0で固定
		if (_goal_r <= 0)
		{
			_goal_r = 0;
		}
	}
	else if (_move_mode == true)
	{
		//ゴールの円の半径を小さくする
		_goal_r += GOAL_RADIAS_SPEED;

		//10以上になったら10で固定
		if (_goal_r >= 10.0f)
		{
			_goal_r = 10.0f;
		}
	}

	// 目標座標まで移動させる
	Move_To_Goal(pos_, _start_pos, _goal_pos, PLAYER_MOV_SPEED, _move_mode);

	// 画面の外に行かないようにする
	fRota_Clamp_image(pos_, w, h, Bg_Pos(), Bg_W(), Bg_H());
}

//プレイヤーの回転処理
void Player::Player_Rot()
{
	// プレイヤーの位置を取得
	float playe_rx = pos_.x + camera_x;  // プレイヤーのX座標を取得
	float playe_ry = pos_.y + camera_y;  // プレイヤーのY座標を取得

	// マウス座標の取得
	Float_Pos mouse;
	mouse.x = (float)GetMouseX();
	mouse.y = (float)GetMouseY();

	// プレイヤーとマウスの相対位置を計算
	float delta_x = mouse.x - playe_rx;
	float delta_y = mouse.y - playe_ry;

	// 相対位置から角度を計算
	float radian = atan2f(delta_y, delta_x);  // プレイヤーから見た角度

	// ラジアンを度に変換
	_rot = TO_DEGREE(radian);

	// 角度を0〜360度の範囲に収める
	if (_rot >= 360.0f)
	{
		_rot -= 360.0f;
	}
	if (_rot < 0.0f)
	{
		_rot += 360.0f;
	}

	//プレイヤーの回転した時の画像の設定
	switch (_rot_mode)
	{
	case MODE_N://上
		_index = 2;
		break;

	case MODE_NE://右上
		_index = 3;
		break;

	case MODE_E://右
		_index = 6;
		break;

	case MODE_SE://右下
		_index = 9;
		break;

	case MODE_S://下
		_index = 8;
		break;

	case MODE_SW://左下
		_index = 7;
		break;

	case MODE_W://左
		_index = 4;
		break;

	case MODE_NW://左上
		_index = 1;

		break;
	}

	int nam_1 = 0;
	int nam_2 = 1;
	//角度によって画像を変える処理
	while (true)
	{
		//この角度の時に
		if (_rot >= (ROT_IMAGE_CHANGE * nam_1)+ ROT_IMAGE_CHANGE /2.0f && _rot <= (ROT_IMAGE_CHANGE * nam_2)+ ROT_IMAGE_CHANGE / 2.0f)//0~45
		{
			//その角度の画像に変更する
			_rot_mode = nam_1;
		}

		//次の角度にする
		nam_1++;
		nam_2++;

		//分割数以上になったら
		if (nam_2 >= 9)
		{
			//ループを抜けて初期化
			break;
		}
	}
}

//---------------------------------------------------------------------------------
// 値を代入するメンバ関数
//---------------------------------------------------------------------------------
void Player::Set_Pos(float x, float y)//座標
{
	//座標のセット
	pos_ = { x,y };
}

//---------------------------------------------------------------------------------
// 値を返すメンバ関数
//---------------------------------------------------------------------------------
Float_Pos Player::Pos()const
{
	return pos_;
}
float Player::Pos_X()const
{
	return pos_.x;
}
float Player::Pos_Y()const
{
	return pos_.y;
}
int Player::W()const
{
	return _w;
}
int Player::H()const
{
	return _h;
}
float Player::Rot() const
{
	return _rot;
}

float Player::R() const
{
	return _r;
}

int Player::Handle(int image_num) const
{
	return _image[image_num];
}