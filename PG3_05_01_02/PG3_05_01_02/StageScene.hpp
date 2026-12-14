#pragma once
#include "InputHandler.hpp"
#include <list>

class StageScene {
private:
	InputHandler* inputHandler_ = nullptr;
	ICommand* command_ = nullptr;
	Selector* selector_ = nullptr;
	Unit units_[3];

	std::list<ICommand*> commandHistory_;
	std::list<ICommand*>::iterator commandHistoryIterator_;
public:
	void Initialize() {
		selector_ = new Selector();
		selector_->Initialize();

		inputHandler_ = new InputHandler();

		units_[0] = Unit(8, 2, 0);
		units_[1] = Unit(2, 2, 1);
		units_[2] = Unit(4, 4, 2);

		selector_->SetUnit(units_, 3);

		commandHistory_.clear();
		commandHistoryIterator_ = commandHistory_.end();
	}

	void Update() {
		inputHandler_->UpdateKeyState();

		int mode = selector_->GetSelectMode();		

		if (inputHandler_->CheckUndoStatus()) {
			if (commandHistoryIterator_ != commandHistory_.begin()) {
				commandHistoryIterator_--;
				(*commandHistoryIterator_)->Execute();
				delete* commandHistoryIterator_;
				commandHistory_.erase(commandHistoryIterator_++);				
			}
		}

		if (selector_->GetSelectMode() == 0) {
			for(auto command : commandHistory_) {
				delete command;
			}
			commandHistory_.clear();
			commandHistoryIterator_ = commandHistory_.end();
			command_ = inputHandler_->SelectorHandleInput(selector_);
		}
		else {
			command_ = inputHandler_->UnitHandleInput(selector_->GetSelectedUnit());
		}

		if (command_ != nullptr) {
			command_->Execute();

			if (mode == 1 && selector_->GetSelectMode()==1) {
				if (commandHistory_.empty()) {
					commandHistory_.push_back(command_);
					commandHistoryIterator_ = commandHistory_.end();
				}
				else if (commandHistoryIterator_ == commandHistory_.end()) {
					commandHistory_.push_back(command_);
					commandHistoryIterator_ = commandHistory_.end();
				}
				else {
					delete* commandHistoryIterator_;
					*commandHistoryIterator_ = command_;
					commandHistoryIterator_++;
				}
			}else {
				delete command_;
			}
		}
		selector_->Update();
	}

	void Draw() {
		selector_->Draw();

		Novice::ScreenPrintf(20, 620, "you have %d undo available", commandHistory_.size());
		Novice::DrawBox(0, 600, 1280, 720, 0.0f, 0x000000FF, kFillModeSolid);
	}

	~StageScene() {
		delete inputHandler_;
		delete selector_;
	}
};