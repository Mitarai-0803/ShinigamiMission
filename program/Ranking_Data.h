#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm> // ソート用

//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
// 構造体
//---------------------------------------------------------------------------------
// プレイヤー情報を格納する構造体
struct Player_Score_Data {
	std::string name = {""};//名前
	int score=0;			//スコア
	int kill_sum=0;			//倒した数

	// コンストラクタ
	Player_Score_Data(std::string name, int score, int kill_sum)
		: name(name), score(score), kill_sum(kill_sum) {};
};

//---------------------------------------------------------------------------------
// class
//---------------------------------------------------------------------------------
class Ranking_Data {
public:
	void AddRecord(const std::string& name, int score, int kill_sum);  // 新しいデータを追加する
	void SortAndSave(const std::string& filename);                     // スコア順にソートして結果をテキストファイルに追記する
	void Load_Data(const std::string& filename, std::string* name, int* score, int* kill,const int index); // テキストファイルにあるデータを読み込む

	bool save_mode_ = false;//データを1回でも保存されているかどうか
private:
	std::vector<Player_Score_Data> data_; // プレイヤーデータのコンテナ
};