#pragma once
#include "Command.hpp"

class InputHandler {
private:
	char keys_[256] = { 0 };
	char preKeys_[256] = { 0 };

	Selector* selector_ = nullptr;
	Unit* selectedUnit_ = nullptr;
public:
	InputHandler() = default;
	void UpdateKeyState() {
		memcpy(preKeys_, keys_, 256);
		Novice::GetHitKeyStateAll(keys_);
	}

	ICommand* SelectorHandleInput(Selector * selector) {

		selector_ = selector;

		int x = 0;
		int y = 0;
		if (keys_[DIK_A] && !preKeys_[DIK_A]) {
			x += -1;
		}
		else if (keys_[DIK_D] && !preKeys_[DIK_D]) {
			x += 1;
		}
		else if (keys_[DIK_W] && !preKeys_[DIK_W]) {
			y += -1;
		}
		else if (keys_[DIK_S] && !preKeys_[DIK_S]) {
			y += 1;
		}
		if (x != 0 || y != 0) return new SelectorMoveCommand(selector, x, y);
		
		if (keys_[DIK_SPACE] && !preKeys_[DIK_SPACE]) {
			return new SelectUnitCommand(selector);
		}
		
		return nullptr;
	}

	ICommand* UnitHandleInput(Unit * unit) {
		selectedUnit_ = unit;

		int x = 0;
		int y = 0;
		if (keys_[DIK_A] && !preKeys_[DIK_A]) {
			x += -1;
		}
		else if (keys_[DIK_D] && !preKeys_[DIK_D]) {
			x += 1;
		}
		else if (keys_[DIK_W] && !preKeys_[DIK_W]) {
			y += -1;
		}
		else if (keys_[DIK_S] && !preKeys_[DIK_S]) {
			y += 1;
		}
		if (x != 0 || y != 0)return new UnitMoveCommand(unit, x, y);

		if (keys_[DIK_SPACE] && !preKeys_[DIK_SPACE]) {
			return new UnitMoveEndCommand(unit, selector_);
		}

		return nullptr;
	}

	bool undoed_ = false;

	bool CheckUndoStatus() {
		if(keys_[DIK_Z] && keys_[DIK_LCONTROL] && !undoed_) {
			undoed_ = true;
			return true;
		}

		if ((!keys_[DIK_Z] || !keys_[DIK_LCONTROL]) && undoed_) {
			undoed_ = false;
		}

		return false;
	}


};