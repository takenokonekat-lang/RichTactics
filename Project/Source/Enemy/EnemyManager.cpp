#include "EnemyManager.h"
#include "AllEnemy.h"

int g_EnemySpawnTimer = 0;

void InitEnemy()
{
	g_EnemySpawnTimer = 0;

	InitAllEnemy();
}

void LoadEnemy()
{
	LoadAllEnemy();
}

void StepEnemy()
{
	StepAllEnemy();
}

void UpdateEnemy()
{
	UpdateAllEnemy();
}

void DrawEnemy()
{
	DrawAllEnemy();
}

void FinEnemy()
{
	FinAllEnemy();
}

void SpawnEnemy(const EnemySpawnData* spawnData)
{
	switch (spawnData->type)
	{
	case ENEMY_TYPE_SHOT:
		CreatAllEnemy(spawnData->pos, spawnData->param, spawnData->type, spawnData->gunType);
		break;
	case ENEMY_TYPE_CHARGE:
		CreatAllEnemy(spawnData->pos, spawnData->param, spawnData->type, spawnData->gunType);
		break;
	case ENEMY_TYPE_CHARGE2:
		CreatAllEnemy(spawnData->pos, spawnData->param, spawnData->type, spawnData->gunType);
		break;
	case ENEMY_TYPE_MACHINE:
		CreatAllEnemy(spawnData->pos, spawnData->param, spawnData->type, spawnData->gunType);
		break;
	case ENEMY_TYPE_SNIP:
		CreatAllEnemy(spawnData->pos, spawnData->param, spawnData->type, spawnData->gunType);
		break;
	case ENEMY_TYPE_SHOTGUN:
		CreatAllEnemy(spawnData->pos, spawnData->param, spawnData->type, spawnData->gunType);
		break;
	}
}

void StepEnemySpawnSystem()
{
	// 配列サイズをその配列の型のサイズで割り算すると件数を算出できる
	int spawnDataNum = sizeof(ENEMY_SPAWN_DATA) / sizeof(EnemySpawnData);

	// 出現データをチェック
	const EnemySpawnData* spawn = ENEMY_SPAWN_DATA;
	for (int i = 0; i < spawnDataNum; i++, spawn++)
	{
		// タイマーが一致したら出現させる
		if (spawn->spawnTime == g_EnemySpawnTimer)
		{
			SpawnEnemy(spawn);
		}
	}

	// 出現タイマーを進める
	g_EnemySpawnTimer++;
}

int GetEnemyDestroyNum(EnemyType type)
{
	return 0;
}
