#pragma once
#include "Struct.h"
//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
const int ENEMY_MAX_1 = 20;			  //敵1の数
const int ENEMY_MAX_2 = ENEMY_MAX_1/2;//敵2の数
const int ENEMY_MAX_3 = ENEMY_MAX_1/3;//敵3の数

const int   ENEMY_POINT = 10;	//敵の得点
const float ENEMY_SPEED = 3.0f;	//敵の速さ
const float ENEMY_SIZE  = 0.15f;//敵のサイズ

const int   STRUNG_MAX    = 100;	//パス(文字)の数
const int   ANIMATION_MAX = 19 + 1;//アニメーションの画像枚数

//---------------------------------------------------------------------------------
//	Enemeyの初期化用
//---------------------------------------------------------------------------------
struct Info_E
{
	int	  hp        = 5;			//HP
	int	  index_max = ENEMY_MAX_1;	//数
	int	  point		= 1;			//得点
	float scale		= 1.0f;			//サイズ
	float speed		= ENEMY_SPEED;	//速度
	float rot		= 0.0f;			//角度
};
//---------------------------------------------------------------------------------
//	class
//---------------------------------------------------------------------------------
//基底クラス
class Enemy_Base
{
public:
	//メンバ関数
	void Init(const Info_E& e);				//敵の初期化
	void Same_Update();						//敵の共通更新処理
	virtual void Update();					//敵の更新処理
	void Render(int r, int g, int b);		//敵の描画処理
	void Image_Load(const char* path_str);	//敵の画像読み込み

	virtual void Pos_Init();					//敵の座標の初期化
	void Hp_Down();								//HPを減らす
	void Hp_Render();							//HPを描画
	void Single_Pos_Render(int r, int g, int b);//カメラの座標なしバージョン
	void Play_Animation(int time);				//アニメーション再生(更新処理)

	//デストラクタ
	~Enemy_Base();

	//値を代入するメンバ関数
	void Hp_Init(int e);			//HPの初期化
	void Pos_Set(float x, float y);	//座標の設定

	//値を返すメンバ関数
	float Scale() const; //サイズ
	float Pos_X() const; //X座標
	float Pos_Y() const; //Y座標
	float W() const;	 //幅
	float H() const;	 //高さ
	int	  Hp() const;	 //HP
	int	  Point() const; //得点

	//デバッグの描画
	void Debug_Render() const;

protected:
	//メンバ変数
	Float_Pos pos_					= { 0.0f};	 //座標
	float	  rot_					= 0.0f;		 //角度(度)
	float	  scale_				= 0.0f;		 //サイズ
	float	  speed_				= 0.0f;		 //速度
	float	  w_					= 0;		 //幅
	float	  h_					= 0;		 //高さ
	int		  hp_					= 0;		 //HP
	int		  max_hp_				= 0;		 //最大HP
	int		  point_				= 0;		 //得点
	int		  index_max_			= 0;		 //最大数
	int		  image_[ANIMATION_MAX] = { 0 };	 //画像番号
	char	  path_[STRUNG_MAX]		= "";		 //作成したパス
	int		  time_count_			= 0;		 //時間
	int		  index_nam_			= 0;		 //配列番号

	//メンバ関数
	void Load_Animation(const char* path_str);	//連番ファイルパスを順番に読み込む
};
