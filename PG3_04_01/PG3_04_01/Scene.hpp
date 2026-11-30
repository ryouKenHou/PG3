#pragma once
#include <Novice.h>
#include <algorithm>

struct Input {
	const char* key;
	const char* preKeys;
};

enum SCENE {
	NONE = -1,
	TITLE,
	GAME,
	CLEAR,
};

class IScene {
protected:
	static int sceneNo;

public:
	virtual void Initialize() = 0;
	virtual void Update(const Input& input) = 0;
	virtual void Draw() = 0;

	virtual ~IScene() {};

	static int GetSceneNo() { return sceneNo; }

};

inline int IScene::sceneNo = SCENE::TITLE;

class TitleScene : public IScene {
	void Initialize() override {
		sceneNo = SCENE::TITLE;
	}

	void Update(const Input& input) override {
		if (input.key[DIK_SPACE] && !input.preKeys[DIK_SPACE]) {
			sceneNo = SCENE::GAME;
		}
	}

	void Draw() override {
		Novice::ScreenPrintf(600, 300, "Title Scene");
		Novice::ScreenPrintf(600, 320, "Press SPACE to start the game");
	}
};

class GameScene : public IScene {
private:
	struct Player {
		int x;
		int y;
		int speed;
	};

	struct Enemy {
		int size = 30;
		int x;
		int y;
		int speed;
		bool isActive;
	};

	struct Bullet {
		int size = 20;
		int x;
		int y;
		int speed;
		bool isActive;
	};

	Player player;
	Enemy enemy;
	Bullet bullet;

public:
	void Initialize() override {
		sceneNo = SCENE::GAME;
		player.x = 640;
		player.y = 640;
		player.speed = 5;

		enemy.x = 640;
		enemy.y = 100;
		enemy.speed = 1;
		enemy.isActive = true;

		bullet.x = -110;
		bullet.y = -110;
		bullet.speed = 15;
		bullet.isActive = false;
	}

	void Update(const Input& input) override {
		if (input.key[DIK_SPACE] && !input.preKeys[DIK_SPACE]) {
			if (!bullet.isActive) {
				bullet.isActive = true;
				bullet.x = player.x;
				bullet.y = player.y;
			}
		}

		if (bullet.isActive) {
			bullet.y -= bullet.speed;

			int dx = bullet.x - enemy.x;
			int dy = bullet.y - enemy.y;
			bool isColliding = (dx * dx + dy * dy) < ((bullet.size + enemy.size) * (bullet.size + enemy.size ));

			if (isColliding) {
				enemy.isActive = false;
				bullet.isActive = false;
			}

			if (bullet.y < 0) {
				bullet.isActive = false;
			}

		}

		if (input.key[DIK_A]) {
			player.x -= player.speed;
		}
		if (input.key[DIK_D]) {
			player.x += player.speed;
		}

		player.x = std::clamp(player.x, 0, 1280);

		enemy.x += enemy.speed;
		if (enemy.x < 0 || enemy.x > 1280) {
			enemy.speed *= -1;
		}

		if (!enemy.isActive) {
			sceneNo = SCENE::CLEAR;
		}
		

	}

	void Draw() override {
		Novice::ScreenPrintf(0, 0, "game Scene");
		Novice::ScreenPrintf(0, 20, "Press SPACE to shoot. A/D to move");

		Novice::DrawEllipse(player.x, player.y, 40, 40, 0.0f, WHITE, kFillModeSolid);
		Novice::DrawEllipse(enemy.x, enemy.y, enemy.size, enemy.size, 0.0f, RED, kFillModeSolid);
		if (bullet.isActive) {
			Novice::DrawEllipse(bullet.x, bullet.y, bullet.size, bullet.size, 0.0f,0xFFFF00FF, kFillModeSolid);
		}
	}
};

class ClearScene : public IScene {
	void Initialize() override {
		sceneNo = SCENE::CLEAR;
	}

	void Update(const Input& input) override {
		if (input.key[DIK_SPACE] && !input.preKeys[DIK_SPACE]) {
			sceneNo = SCENE::TITLE;
		}
	}

	void Draw() override {
		Novice::ScreenPrintf(600, 300, "Title Scene");
		Novice::ScreenPrintf(600, 320, "Press SPACE to start the title");
	}
};



