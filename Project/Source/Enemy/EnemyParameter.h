#pragma once
#include "DxLib.h"
#include "ChargeEnemy.h"
#include "ShotEnemy.h"

enum EnemyType
{
	ENEMY_TYPE_CHARGE,
	ENEMY_TYPE_SHOT,
};

struct  EnemyParameter
{
};

#define ENEMY_CHARGE_MAX		(100)	// ç≈ëÂèoåªêî
#define ENEMY_CHARGE_RADIUS		(32.0f)	// îºåa
#define ENEMY_CHARGE_WIDTH		(64.0f)	// â°ïù
#define ENEMY_CHARGE_HEIGHT		(64.0f)	// ècïù

struct  EnemyChargeData
{
	VECTOR pos;
	VECTOR dir;
	int handle;
	int interval;
	float angle;
};