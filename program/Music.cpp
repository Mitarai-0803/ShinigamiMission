#include "Animation.h"
#include "Font.h"
#include "Function.h"
#include "Game.h"
#include "Main.h"
#include "Music.h"
#include "Tutorial.h"
#include "Volume_Bar.h"

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern int scene_mode;		//シーン用変数
extern int mouse_wheel; 	//マウスのホイール
extern int page_index;		//ページ数
extern Volume_Bar bgm;		//BGM
extern Volume_Bar se;		//SE
//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	int click_index;//何番目のクリック音か
	int wheel_index;//何番目のホイール音か
}

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
Music title_bgm;	 //タイトル
Music game_bgm;		 //ゲーム
Music tutorial_bgm;  //チュートリアル
Music ranking_bgm;	 //ランキング
Music result_bgm;	 //リザルト
Music name_bgm;		 //名前の入力
Music boss_bgm;		 //ボス
Music setting_bgm;	 //設定
//SE
Music botton_se;			//ボタン
Music click_se[SE_MAX];		//クリック
Music wheel_se[SE_MAX];		//ホイール
Music enemy_hit_se[SE_MAX];	//敵と弾が当たった時
Music enemy_kill_se[SE_MAX];//敵を倒した時

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Music_Init()
{
	//BGM
	title_bgm.Init("BGM/Title/Mystery_Questioning.mp3");			   //タイトル
	game_bgm.Init("BGM/Game/Funny_Phony_Honey.mp3");				   //ゲーム
	tutorial_bgm.Init("BGM/Tutoriale/Ruined-Witch-Forest.mp3");		   //チュートリアル
	ranking_bgm.Init("BGM/Ranking/connect_.mp3");					   //ランキング
	result_bgm.Init("BGM/Result/胡散臭いキャラのご登場曲.mp3");		   //リザルト
	name_bgm.Init("BGM/Name/Radiobeat.mp3");						   //名前の入力
	boss_bgm.Init("BGM/Boss/Psycho.mp3");							   //ボス
	setting_bgm.Init("BGM/Title/Mystery_Questioning.mp3");			   //設定

	//SE
	botton_se.Init("SE/Botton/ゲームのボタン音_2.mp3");						//ボタン
	for (int i = 0; i < SE_MAX; i++)
	{
		click_se[i].Init("SE/Click/mouse_click.mp3");						//クリック
		wheel_se[i].Init("SE/Wheel/紙のページをめくる音.mp3");				//ホイール
		enemy_hit_se[i].Init("SE/Enemy/Hit/Onoma-Pop04-3(Low-Dry).mp3");	//敵と弾が当たった時
		enemy_kill_se[i].Init("SE/Enemy/Kill/Finger_Cymbals03-2(Long).mp3");//敵を倒した時
		//enemy_kill_se[i].Init("SE/Enemy/Kill/Onoma-Fired_Up03-2(Short).mp3");//敵を倒した時
	}
}

void Music_Update()
{
	//音量設定
	//BGM
	title_bgm.Set_Volume(bgm.Volume());   //タイトル
	game_bgm.Set_Volume(bgm.Volume());	  //ゲーム
	tutorial_bgm.Set_Volume(bgm.Volume());//チュートリアル
	ranking_bgm.Set_Volume(bgm.Volume()); //ランキング
	result_bgm.Set_Volume(bgm.Volume());  //リザルト
	name_bgm.Set_Volume(bgm.Volume());    //名前の入力
	boss_bgm.Set_Volume(bgm.Volume());    //ボス
	setting_bgm.Set_Volume(bgm.Volume()); //設定

	//SE
	botton_se.Set_Volume(se.Volume());    //ボタン
	for (int i = 0; i < CLICK_MAX; i++)
	{
		click_se[i].Set_Volume(se.Volume());	  //クリック
		wheel_se[i].Set_Volume(se.Volume());	  //ホイール
		enemy_hit_se[i].Set_Volume(se.Volume());  //敵と弾が当たった時
		enemy_kill_se[i].Set_Volume(se.Volume()); //敵を倒した時
	}

	title_bgm.Play(true, true, scene_mode, TITLE);		//タイトル
	game_bgm.Play(true, true, scene_mode, GAME);		//ゲーム
	tutorial_bgm.Play(true, true, scene_mode, TUTORIAL);//チュートリアル
	ranking_bgm.Play(true, true, scene_mode, RANKING);	//ランキング
	result_bgm.Play(true, true, scene_mode, RESULT);	//リザルト
	name_bgm.Play(true, true, scene_mode, ENTER_NAME);	//名前の入力
	boss_bgm.Play(true, true, scene_mode, BOSS);		//ボス
	setting_bgm.Play(true, true, scene_mode, SETTING);	//設定

	//SE
	//クリック
	if (PushMouseInput(MOUSE_INPUT_LEFT))
	{
		//クリックのSEの再生
		click_se[click_index].Se_Play(false, true);

		click_index++;

		if (click_index >= SE_MAX)
		{
			click_index = 0;
		}
	}

	//ホイール
	if (scene_mode == TUTORIAL && page_index != 0 && page_index != PAGE_MAX - 1)
	{
		if (mouse_wheel == 1 || mouse_wheel == -1)
		{
			//ホイールのSEの再生
			wheel_se[wheel_index].Se_Play(false, true);

			wheel_index++;

			if (wheel_index >= SE_MAX)
			{
				wheel_index = 0;
			}
		}
	}
}

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void Music::Play(bool loop, bool start_center, int play_scene, int scene_mode)//音楽の再生
{
	//現在のシーンと流すシーンが同じなら
	if (scene_mode == play_scene)
	{
		//再生されていない時だけ時のみながす
		if (CheckSoundMem(music_) == 0)
		{
			//ループする(＋先頭から流すか)
			if (loop == true)
			{
				PlaySoundMem(music_, DX_PLAYTYPE_LOOP, start_center);
			}
			//ループしない(＋先頭から流すか)
			else if (loop == false)
			{
				PlaySoundMem(music_, DX_PLAYTYPE_BACK, start_center);
			}
		}
	}
	else
	{
		//音楽を止める
		Stop();
	}
}

void Music::Se_Play(bool loop, bool start_center)//音楽の再生(SE)
{
	//現在のシーンと流すシーンが同じなら
	//再生されていない時のみながす
	if (CheckSoundMem(music_) == false)
	{
		//ループする(＋先頭から流すか)
		if (loop == true)
		{
			PlaySoundMem(music_, DX_PLAYTYPE_LOOP, start_center);
		}
		//ループしない(＋先頭から流すか)
		else if (loop == false)
		{
			PlaySoundMem(music_, DX_PLAYTYPE_BACK, start_center);
		}
	}
}

void Music::Init(const char* path)
{
	//音楽の読み込み
	music_ = LoadSoundMem(path);
}

void Music::Stop()//音楽の停止
{
	//音楽が流れているなら
	if (CheckSoundMem(music_) == true)
	{
		//音楽を止める
		StopSoundMem(music_);
	}
}

void Music::Set_Volume(int volume)//音楽の音量設定
{
	//音量設定
	ChangeVolumeSoundMem(volume, music_);
}

Music::~Music()//デストラクタ
{
	//読み込んだ音楽の消去
	DeleteSoundMem(music_);
}
