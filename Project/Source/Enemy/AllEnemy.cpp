#include "AllEnemy.h"
#include "EnemyParameter.h"
#include "../Bullet/BulletManager.h"
#include "../Math/MyMath.h"
#include "../Player/Player.h"
#include "../Camera/Camera.h"
#include "../GameSetting/GameSetting.h"
#include <math.h>

#define ALL_ENEMY_BULLET_INTERVAL	(30)
#define ALL_ENEMY_BULLET_LIFE		(300)
#define ALL_ENEMY_BULLET_SPEED		(5.0f)
#define ALL_ENEMY_ROTATION_SPEED	(3.0f)

#define ALL_ENEMY_LIFE				(10)

#define ALL_ENEMY_VIEWING_ANGLE	(2.5f)
#define ALL_ENEMY_FOV_RANGE		(200.0f)

EnemyAllData g_AllEnemyData[ENEMY_ALL_MAX] = { 0 };

int g_AllEnemyHandle = 0;
int g_ShotEnemyHandle = 0;
int g_ChargeEnemyHandle = 0;

bool CheckFieldOfView(VECTOR targetPos, EnemyAllData* All);	// 視野判定

void InitAllEnemy()
{
	g_AllEnemyHandle = 0;

	EnemyAllData* All = g_AllEnemyData;
	for (int i = 0; i < ENEMY_ALL_MAX; i++, All++)
	{
		All->pos = VGet(0.0f, 0.0f, 0.0f);
		All->move = VGet(0.0f, 0.0f, 0.0f);
		All->dir = VGet(0.0f, 0.0f, 0.0f);
		All->active = false;
		All->handle = 0;
		All->bulletInterval = 0;
		All->angle = 0.0f;
		All->hp = 0;
		All->type = ENEMY_TYPE_CHARGE;
		All->type = ENEMY_TYPE_SHOT;
	}
}

void LoadAllEnemy()
{
	g_ShotEnemyHandle = LoadGraph("Data/Enemy/SightMachine.png");
	g_ChargeEnemyHandle = LoadGraph("Data/Enemy/Kapu.png");
}

void StartAllEnemy()
{
	EnemyAllData* All = g_AllEnemyData;
	for (int i = 0; i < ENEMY_ALL_MAX; i++, All++)
	{
		//死んでいたら処理しない
		if (!All->active)continue;

		All->bulletInterval = ALL_ENEMY_BULLET_INTERVAL;
		All->angle = 0.0f;
	}

	All->bulletInterval--;
}

void StepAllEnemy()
{
	// プレイヤーの情報を取得
	PlayerData player = GetPlayer();
	EnemyAllData* All = g_AllEnemyData;

	for (int i = 0; i < ENEMY_ALL_MAX; i++, All++)
	{
		//死んでいたら処理しない
		if (!All->active)continue;

		// 現在向いている向きを計算
		All->dir.x = cosf(All->angle);
		All->dir.y = sinf(All->angle);

		// 向きのベクトルは常に正規化しておく
		All->dir = VecNormalize(All->dir);

		// 視野範囲にプレイヤーがいたら回転する
		if (CheckFieldOfView(player.body.pos, All))
		{
			// エネミーからプレイヤーまでのベクトルを作る
			VECTOR playerVec = VecCreate(All->pos, player.body.pos);

			// プレイヤーまでのベクトルと向きのベクトルの外積を求める
			float cross = VecCross2D(playerVec, All->dir);

			// 計算結果がプラスなら反時計回り
			if (cross >= 0.0f)
			{
				All->angle -= ALL_ENEMY_ROTATION_SPEED;
			}
			// 計算結果がマイナスなら時計回り
			else
			{
				All->angle += ALL_ENEMY_ROTATION_SPEED;
			}

			// 回転値を0～2πに収める
			if (All->angle > DX_TWO_PI_F)
			{
				All->angle -= DX_TWO_PI_F;
			}
			else if (All->angle < 0.0f)
			{
				All->angle += DX_TWO_PI_F;
			}
		}

		// インターバルが0になったらバレット発射
		if (All->bulletInterval <= 0)
		{
			// 向いている方向にバレットを発射する
			VECTOR bulletMove = VecScale(All->dir, ALL_ENEMY_BULLET_SPEED);

			// バレット発射データ作成
			FireBulletData fireData = { 0 };
			fireData.life = ALL_ENEMY_BULLET_LIFE;
			fireData.pos = All->pos;
			fireData.move = bulletMove;

			// バレット発射
			FireBullet(BULLET_CATEGORY_STRAIGHT, (int)STRAIGHT_BULLET_TYPE_SHOT, fireData, BULLET_COLLISION_TAG_ENEMY);

			// インターバルをリセット
			All->bulletInterval = ALL_ENEMY_BULLET_INTERVAL;
		}
		else
		{
			// インターバルをカウントダウン
			All->bulletInterval--;
		}
	}
}

void UpdateAllEnemy()
{
}

void DrawAllEnemy()
{
	EnemyAllData* All = g_AllEnemyData;
	CameraData camera = GetCamera();

	for (int i = 0; i < ENEMY_ALL_MAX; i++, All++)
	{
		//死んでいたら処理しない
		if (!All->active)continue;

		bool isTurn = false;

		DrawRotaGraph((int)(All->pos.x - camera.pos.x), (int)(All->pos.y - camera.pos.y), 1.0, All->angle, All->handle, TRUE);
	}
}

void FinAllEnemy()
{
	EnemyAllData* All = g_AllEnemyData;
	for (int i = 0; i < ENEMY_ALL_MAX; i++, All++)
	{
		//死んでいたら処理しない
		if (!All->active)continue;

		DeleteGraph(All->handle);
	}
}

bool CheckFieldOfView(VECTOR targetPos, EnemyAllData* All)
{
	// ① エネミーからターゲットまでのベクトルを作る
	VECTOR targetVec = VecCreate(All->pos, targetPos);

	// ② ターゲットまでの距離を求める
	float targetDistance = VecLong(targetVec);

	// ③ ターゲットまでの距離が視野範囲よりも近いか判定
	if (targetDistance <= ALL_ENEMY_FOV_RANGE)
	{
		// ④ ①のベクトルを正規化する
		VECTOR targetNormal = VecNormalize(targetVec);

		// ⑤ ターゲットまでのベクトルと向きのベクトルの内積を計算する
		float dottarget = VecDot(targetNormal, All->dir);

		// ⑥ 視野の淵に沿ったベクトルと向きのベクトルの内積を計算する
		//    淵に沿ったベクトルは計算できないので
		//    ||A|| * ||B|| * cosθ の方法で内積を計算する
		float dotFov = cosf(ALL_ENEMY_VIEWING_ANGLE / 2.0f);

		// ⑦ ⑤ >= ⑥ であれば視野範囲にターゲットがいる
		if (dottarget >= dotFov)
		{
			return true;
		}
	}

	return false;
}

void CreatAllEnemy(VECTOR pos, const EnemyParameter* param, EnemyType type)
{
	EnemyAllData* All = g_AllEnemyData;
	for (int i = 0; i < ENEMY_ALL_MAX; i++, All++)
	{
		//未使用の敵を探す
		if (!All->active)
		{
			//生存フラグを立てる
			All->active = true;

			// ★生成位置を設定
			All->pos = pos;

			// 初期移動方向
			All->move = VGet(0.0f, 0.0f, 0.0f);

			// 初期角度
			All->angle = 0.0f;


			//バレットタイマーを設定
			All->bulletInterval = ALL_ENEMY_BULLET_INTERVAL;

			// HP
			All->hp = ALL_ENEMY_LIFE;

			All->type = type;

			if (type == ENEMY_TYPE_SHOT)
			{
				All->handle = g_ShotEnemyHandle;
			}
			else if (type == ENEMY_TYPE_CHARGE)
			{
				All->handle = g_ChargeEnemyHandle;
			}

			break;
		}
	}
}

EnemyAllData* GetAllEnemy()
{
	return g_AllEnemyData;
}

void EnemyHitPlayer(int index)
{
	EnemyAllData* allEnemys = &g_AllEnemyData[index];
}

void EnemyHitPlayerBullet(int index)
{
	EnemyAllData* enemys = &g_AllEnemyData[index];

	enemys->active = false;
}
