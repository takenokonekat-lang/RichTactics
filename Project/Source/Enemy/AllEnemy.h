#pragma once
#include "EnemyParameter.h"

void InitAllEnemy();
void LoadAllEnemy();
void StartAllEnemy();
void StepAllEnemy();
void UpdateAllEnemy();
void DrawAllEnemy();
void FinAllEnemy();

void CreatAllEnemy(VECTOR pos, const EnemyParameter* param, EnemyType type, EnemyGunType gunType);

EnemyAllData* GetAllEnemy();

void EnemyHitPlayer(int index);

void EnemyHitPlayerBullet(int index);