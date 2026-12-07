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


	default:
		break;
	}
}

void StepEnemySpawnSystem()
{

}

int GetEnemyDestroyNum(EnemyType type)
{
	return 0;
}
