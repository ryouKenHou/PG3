#pragma once
#include "Command.hpp"

class InputHandler {
public:
	ICommand* HandleInput() {
		if(Novice::CheckHitKey(DIK_A)) {
			return pressKeyA_;
		}
		else if(Novice::CheckHitKey(DIK_D)) {
			return pressKeyD_;
		}

		return nullptr;
	}

	void AssignMoveLeftCommand2PressKeyA() {
		pressKeyA_ = new MoveLeftCommand();
	}
	void AssignMoveRightCommand2PressKeyD() {
		pressKeyD_ = new MoveRightCommand();
	}

	private:
		ICommand* pressKeyA_;
		ICommand* pressKeyD_;
};