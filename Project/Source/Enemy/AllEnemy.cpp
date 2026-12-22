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
#define ALL_ENEMY_ROTATION_SPEED	(0.05f)

#define ALL_ENEMY_LIFE				(1)

#define ALL_ENEMY_VIEWING_ANGLE	(2.5f)
#define ALL_ENEMY_FOV_RANGE		(800.0f)

// Chargeの設定
#define ALL_ENEMY_CHARGE_RANGE       (300.0f)
#define ALL_ENEMY_CHARGE_SPEED       (8.0f)
#define ALL_ENEMY_CHARGE_INTERVAL    (30)
#define ALL_ENEMY_CHARGE_COOLTIME    (90)

EnemyAllData g_AllEnemyData[ENEMY_ALL_MAX] = { 0 };

int g_AllEnemyHandle = 0;
int g_ShotEnemyHandle = 0;
int g_ChargeEnemyHandle = 0;
int g_ChargeEnemyHandle2 = 0;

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
	g_ChargeEnemyHandle2 = LoadGraph("Data/Enemy/Kapu2.png");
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

		//Chargeの処理
		if (All->type == ENEMY_TYPE_CHARGE)
		{
			if (!player.active)continue;

			VECTOR playerPos = VGet(player.body.pos.x + PLAYER_WIDTH / 2,
				player.body.pos.y + PLAYER_HEIGHT / 2, 0.0f);

			VECTOR playerVec = VecCreate(All->pos, playerPos);

			float distance = VecLong(playerVec);
			// 突進中
			if (All->isCharging)
			{
				// ロックした方向に直進
				All->pos.x += All->dir.x * ALL_ENEMY_CHARGE_SPEED;
				All->pos.y += All->dir.y * ALL_ENEMY_CHARGE_SPEED;

				// 突進時間を減らす
				All->chargeTimer--;

				// 突進終了
				if (All->chargeTimer <= 0)
				{
					All->isCharging = false;
					All->chargeCooldown = ALL_ENEMY_CHARGE_INTERVAL;
				}

				continue;
			}

			// クールタイム中
			if (All->chargeCooldown > 0)
			{
				All->chargeCooldown--;
				continue;
			}

			// 一定範囲内にPlayerが入ったら突進開始
			if (distance <= ALL_ENEMY_CHARGE_RANGE)
			{
				// Playerの方向を保存
				All->dir = VecNormalize(playerVec);

				// 画像の向き用に角度も更新
				All->angle = atan2f(All->dir.y, All->dir.x);

				// 突進開始
				All->isCharging = true;
				All->chargeTimer = ALL_ENEMY_CHARGE_INTERVAL;
			}

			continue;
		}

		//Charge2の処理
		if (All->type == ENEMY_TYPE_CHARGE2)
		{
			if (!player.active)continue;

			VECTOR playerPos = VGet(player.body.pos.x + PLAYER_WIDTH / 2,
				player.body.pos.y + PLAYER_HEIGHT / 2, 0.0f);

			VECTOR playerVec = VecCreate(All->pos, playerPos);

			float distance = VecLong(playerVec);
			// 突進中
			if (All->isCharging)
			{
				// ロックした方向に直進
				All->pos.x += All->dir.x * PLAYER_WIDTH;
				All->pos.y += All->dir.y * PLAYER_HEIGHT;

				continue;
			}

			// クールタイム中
			if (All->chargeCooldown > 0)
			{
				All->chargeCooldown--;
				continue;
			}

			// 一定範囲内にPlayerが入ったら突進開始
			if (distance <= ALL_ENEMY_CHARGE_RANGE)
			{
				// Playerの方向を保存
				All->dir = VecNormalize(playerVec);

				// 画像の向き用に角度も更新
				All->angle = atan2f(All->dir.y, All->dir.x);

				// 突進開始
				All->isCharging = true;
				All->chargeTimer = ALL_ENEMY_CHARGE_INTERVAL;
			}

			// 突進時間を減らす
			All->chargeTimer--;

			continue;
		}

		// Shot以外はここでは処理しない
		if (All->type != ENEMY_TYPE_SHOT) continue;

		// プレイヤーの中心座標
		VECTOR playerPos = VGet(
			player.body.pos.x + PLAYER_WIDTH / 2,
			player.body.pos.y + PLAYER_HEIGHT / 2,
			0.0f
		);

		// 敵からプレイヤーまでのベクトル
		VECTOR playerVec = VecCreate(All->pos, playerPos);

		// プレイヤーまでの距離
		float distance = VecLong(playerVec);

		// 射程範囲内ならプレイヤーの方向を向く
		if (player.active && distance <= ALL_ENEMY_FOV_RANGE)
		{
			// プレイヤーがいる方向の角度
			float targetAngle = atan2f(playerVec.y, playerVec.x);

			// 現在の角度との差
			float angleDiff = targetAngle - All->angle;

			// 角度差を -PI ～ PI に収める
			while (angleDiff > DX_PI_F)
				angleDiff -= DX_TWO_PI_F;

			while (angleDiff < -DX_PI_F)
				angleDiff += DX_TWO_PI_F;

			// 少しずつ回転
			if (angleDiff > ALL_ENEMY_ROTATION_SPEED)
			{
				All->angle += ALL_ENEMY_ROTATION_SPEED;
			}
			else if (angleDiff < -ALL_ENEMY_ROTATION_SPEED)
			{
				All->angle -= ALL_ENEMY_ROTATION_SPEED;
			}
			else
			{
				All->angle = targetAngle;
			}

			// 角度を0～2πに収める
			if (All->angle >= DX_TWO_PI_F)
				All->angle -= DX_TWO_PI_F;
			else if (All->angle < 0.0f)
				All->angle += DX_TWO_PI_F;
		}

		// 回転後の向きのベクトルを更新
		All->dir.x = cosf(All->angle);
		All->dir.y = sinf(All->angle);
		All->dir = VecNormalize(All->dir);

		// プレイヤーの方向を向いているか確認
		float targetAngle = atan2f(playerVec.y, playerVec.x);
		float angleDiff = targetAngle - All->angle;

		while (angleDiff > DX_PI_F)
			angleDiff -= DX_TWO_PI_F;

		while (angleDiff < -DX_PI_F)
			angleDiff += DX_TWO_PI_F;

		// プレイヤーが射程内かつ、ほぼ正面を向いていたら発射
		if (player.active &&
			distance <= ALL_ENEMY_FOV_RANGE &&
			fabsf(angleDiff) <= 0.1f)
		{
			if (All->bulletInterval <= 0)
			{
				VECTOR bulletMove = VecScale(
					All->dir,
					ALL_ENEMY_BULLET_SPEED
				);

				FireBulletData fireData = { 0 };
				fireData.life = ALL_ENEMY_BULLET_LIFE;
				fireData.pos = All->pos;
				fireData.move = bulletMove;

				FireBullet(
					BULLET_CATEGORY_STRAIGHT,
					(int)STRAIGHT_BULLET_TYPE_SHOT,
					fireData,
					BULLET_COLLISION_TAG_ENEMY
				);

				All->bulletInterval = ALL_ENEMY_BULLET_INTERVAL;
			}
			else
			{
				All->bulletInterval--;
			}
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

			All->isCharging = false;
			All->chargeTimer = 0;
			All->chargeCooldown = 0;

			if (type == ENEMY_TYPE_SHOT)
			{
				All->handle = g_ShotEnemyHandle;
			}
			if (type == ENEMY_TYPE_CHARGE)
			{
				All->handle = g_ChargeEnemyHandle;
			}
			if (type == ENEMY_TYPE_CHARGE2)
			{
				All->handle = g_ChargeEnemyHandle2;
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

	if (!allEnemys->active) return;

	allEnemys->hp--;

	if (g_AllEnemyData->hp <= 0)
	{
		allEnemys->active = false;
	}
}

void EnemyHitPlayerBullet(int index)
{
	EnemyAllData* allEnemys = &g_AllEnemyData[index];

	if (!allEnemys->active) return;

	allEnemys->hp--;

	if (allEnemys->hp <= 0)
	{
		allEnemys->active = false;
	}
}
