#pragma once
#include "InputHandler.hpp"

class StageScene {
private:
	InputHandler* inputHandler_ = nullptr;
	ICommand* command_ = nullptr;
	Player* player_ = nullptr;

public:
	void Initialize() {
		player_ = new Player();
		player_->Initialize();

		inputHandler_ = new InputHandler();
		inputHandler_->AssignMoveLeftCommand2PressKeyA();
		inputHandler_->AssignMoveRightCommand2PressKeyD();
	}

	void Update() {
		command_ = inputHandler_->HandleInput();
		if (command_ != nullptr) {
			command_->Execute(*player_);
		}
		player_->Update();
	}
	
	void Draw() {
		player_->Draw();
	}

	~StageScene() {
		delete inputHandler_;
		delete player_;
	}
};