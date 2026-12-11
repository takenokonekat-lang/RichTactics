#pragma once
#include "DxLib.h"

enum EnemyType
{
	ENEMY_TYPE_CHARGE,
	ENEMY_TYPE_SHOT,
};

struct  EnemyParameter
{
	float moveChangePos;
};

const EnemyParameter ENEMY_PARAMETER[] =
{
	1000.0f,
};

//////////////////////////////////////////////
#define ENEMY_ALL_MAX			(200)	// ç≈ëÂèoåªêî
#define ENEMY_ALL_RADIUS		(32.0f)	// îºåa
#define ENEMY_ALL_WIDTH			(64.0f)	// â°ïù
#define ENEMY_ALL_HEIGHT		(64.0f)	// ècïù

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
	EnemyType type;
};

//////////////////////////////////////////////

// ìGÇÃèoåªÉfÅ[É^
struct EnemySpawnData
{
	EnemyType type;
	int spawnTime;
	VECTOR pos;
	const EnemyParameter* param;
};

const EnemySpawnData ENEMY_SPAWN_DATA[] =
{
	ENEMY_TYPE_SHOT,10,1600.0f,500.0f,0.0f,& ENEMY_PARAMETER[0],

	ENEMY_TYPE_CHARGE,10,1600.0f,400.0f,0.0f,& ENEMY_PARAMETER[0],
};