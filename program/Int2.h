#pragma once

//---------------------------------------------------------------------------------
//	Int2 クラス
//---------------------------------------------------------------------------------
class Int2
{
public:
	int x;
	int y;

	void Clear();							//	ゼロ初期化
	void Set( int x, int y );				//	値のセット
	void Set( Int2 i2 );
};

//	２つの Int2 の距離を求める
float GetInt2Distance( Int2 pos1, Int2 pos2 );
