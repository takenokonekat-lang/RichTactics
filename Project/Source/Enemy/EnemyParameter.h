#pragma once
#include "DxLib.h"
#include "AllEnemy.h"

enum EnemyType
{
	ENEMY_TYPE_CHARGE,
	ENEMY_TYPE_SHOT,
};

struct  EnemyParameter
{
};

#define ENEMY_ALL_MAX		(100)	// 最大出現数
#define ENEMY_ALL_RADIUS		(32.0f)	// 半径
#define ENEMY_ALL_WIDTH		(64.0f)	// 横幅
#define ENEMY_ALL_HEIGHT		(64.0f)	// 縦幅

struct  EnemyAllData
{
	VECTOR pos;
	VECTOR move;
	VECTOR dir;
	int active;
	int hp;
	int handle;
	int bulletInterval;
	float angle;
};

// 敵の出現データ
struct EnemySpawnData
{
	EnemyType type;
	int spawnTime;
	VECTOR pos;
	const EnemyParameter* param;
};