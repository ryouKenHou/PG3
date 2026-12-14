#pragma once
#include <Novice.h>

struct Vector2 {
	float x;
	float y;
};

class Player {
private:
	Vector2 position;

public:
	void Update() {
	}

	void Draw() {
		Novice::DrawBox(static_cast<int>(position.x)-25, static_cast<int>(position.y)-25, 50, 50, 0.0f, 0xFFFFFFFF, kFillModeSolid);
	}

	void Initialize() {
		position = { 200.0f, 200.0f };
	}

	void MoveLeft() {
		position.x -= 5.0f; 
	}

	void MoveRight() {
		position.x += 5.0f;
	}
};