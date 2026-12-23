#pragma once
#include "DxLib.h"

enum EnemyType
{
	ENEMY_TYPE_CHARGE,
	ENEMY_TYPE_CHARGE2,
	ENEMY_TYPE_SHOT,
	ENEMY_TYPE_MACHINE,
	ENEMY_TYPE_SNIP,
	ENEMY_TYPE_SHOTGUN,
	ENEMY_TYPE_MAX,
};

enum EnemyGunType
{
	ENEMY_GUN_REVOLVER,
	ENEMY_GUN_MACHINE,
	ENEMY_GUN_SNIP,
	ENEMY_GUN_SHOT,
};

enum EnemyAction
{
	ENEMY_STATE_SHOOT,
	ENEMY_STATE_MOVE,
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
#define ENEMY_ALL_MAX			(200)	// 最大出現数
#define ENEMY_ALL_RADIUS		(32.0f)	// 半径
#define ENEMY_ALL_WIDTH			(64.0f)	// 横幅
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
	EnemyType type;
	EnemyGunType gunType;
	EnemyAction actionState;
	int actionTimer;
	int shootCount;

	// Charge専用
	bool isCharging;
	int chargeTimer;
	int chargeCooldown;
};

//////////////////////////////////////////////

// 敵の出現データ
struct EnemySpawnData
{
	EnemyType type;
	EnemyGunType gunType;
	int spawnTime;
	VECTOR pos;
	const EnemyParameter* param;
};

const EnemySpawnData ENEMY_SPAWN_DATA[] =
{
	ENEMY_TYPE_SHOT, ENEMY_GUN_REVOLVER, 10, 1600.0f , 500.0f, 0.0f, & ENEMY_PARAMETER[0],

	ENEMY_TYPE_CHARGE, ENEMY_GUN_REVOLVER, 10, 1600.0f, 400.0f, 0.0f, & ENEMY_PARAMETER[0],

	ENEMY_TYPE_CHARGE2, ENEMY_GUN_REVOLVER, 10, 1600.0f, 300.0f , 0.0f, & ENEMY_PARAMETER[0],

	ENEMY_TYPE_MACHINE, ENEMY_GUN_MACHINE, 10, 1500.0f, 300.0f, 0.0f, & ENEMY_PARAMETER[0],

	ENEMY_TYPE_SNIP, ENEMY_GUN_SNIP, 10, 1700.0f, 400.0f, 0.0f, & ENEMY_PARAMETER[0],

	ENEMY_TYPE_SHOTGUN, ENEMY_GUN_SHOT, 10, 1500.0f, 600.0f, 0.0f, & ENEMY_PARAMETER[0],
};