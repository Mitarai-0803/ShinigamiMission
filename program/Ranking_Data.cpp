#include "Main.h"
#include "Game.h"
#include "Ranking_Data.h"
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	ローカル変数
//---------------------------------------------------------------------------------
namespace
{

}

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------
Ranking_Data score_data;

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
// 新しいデータを追加する
void Ranking_Data::AddRecord(const std::string& name, int score, int kill_sum)
{
	//初期化
	data_.clear();

	//コンテナの最後にデータを追加
	data_.emplace_back(name, score, kill_sum);
}

// スコア順にソート(既存のファイル内も)して結果をテキストファイルに書き出す
void Ranking_Data::SortAndSave(const std::string& filename)
{	
	// ファイルを開く
	std::ifstream ofile(filename);

	//開けたら
	if (ofile)
	{
		//ファイルを読み込む
		//何単語目かのカウント
		int i = 0;
		//配列のインデックス
		int j = 0;
		//読み込んだ文字列を格納する
		std::string str;

		//一時値取得場所
		std::string name;//名前
		int score;	//スコア
		int kill;	//キル数
		
		// stringstream型の入力文字列をカンマ｢,｣区切り分割しstrに格納
		while (getline(ofile, str,','))
		{
			//改行を削除する
			str.erase(std::remove(str.begin(), str.end(), '\n'), str.end());

			if (i == 0)// 分割した最初の文字列に対する処理
			{
				name = str;
			}
			else if (i == 1)// 分割した2番目の文字列に対する処理
			{
				//スコアを取得
				score = stoi(str);
			}
			else if (i == 2)// 分割した3番目の文字列に対する処理
			{
				//倒した数を取得
				kill = stoi(str);
			}

			//次のカウントにする
			i++;

			//３またはそれ以上の値になったら
			if (i >= 3)
			{
				//名前,スコア,倒した数をコンテナに追加(最後に追加)
				data_.emplace_back(name, score, kill);

				//名前の取得に戻りたいので０にリセットする
				i = 0;
			}
		}

		// スコア降順でソートする(降順)
		std::sort(data_.begin(), data_.end(), [](const Player_Score_Data& a, const Player_Score_Data& b) {return a.score > b.score;});

		//ファイルを閉じる
		ofile.close();
	}

	// ファイルを開く(上書き保存)
	std::ofstream write_ofile(filename, std::ofstream::trunc);

	if (write_ofile)
	{
		// ソート結果をファイルに書き込む
		for (const auto& save_data_ : data_)
		{
			write_ofile << save_data_.name << "," << save_data_.score << "," << save_data_.kill_sum << "," << std::endl;
		}

		//初期化
		
		//ファイルを閉じる
		write_ofile.close();
	}
}

// テキストファイルにあるデータを読み込む(すべて読み込む)
void Ranking_Data::Load_Data(const std::string& filename, std::string* name, int* score, int* kill, const int index)
{
	//初期化
	for (int i = 0; i<index;i++)
	{
		name [i] = "";
		score[i] = 0;
		kill [i] = 0;
	}

	// ファイルを開く
	std::ifstream ofile(filename);

	//読み込んだデータの保存場所
	std::string str;

	//開けたら
	if (ofile)
	{
		//何単語目かのカウント
		int i = 0;
		//配列のインデックス
		int j = 0;

		// stringstream型の入力文字列をカンマ｢,｣区切り分割しstrに格納
		while (getline(ofile, str, ','))
		{
			//改行を削除する
			str.erase(std::remove(str.begin(), str.end(), '\n'), str.end());

			if (i == 0)// 分割した最初の文字列に対する処理
			{
				//名前を取得
				name[j] = str;
			}
			else if (i == 1)// 分割した2番目の文字列に対する処理
			{
				//スコアを取得
				score[j] = stoi(str);
			}
			else if (i == 2)// 分割した3番目の文字列に対する処理
			{
				//倒した数を取得
				kill[j] = stoi(str);

				//次のインデックスにする
				j++;
			}

			//次のカウントにする
			i++;

			//３またはそれ以上の値になったら
			if (i >= 3)
			{
				//名前の取得に戻りたいので０にリセットする
				i = 0;
			}

			//インデックスのマックスまで行ったら
			if (j >= index)
			{
				break;
			}
		}
		//ファイルを閉じる
		ofile.close();
	}
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------

