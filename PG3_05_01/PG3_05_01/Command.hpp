#pragma once
#include "Player.hpp"

class ICommand {
public:
	virtual ~ICommand() = default;
	virtual void Execute(Player& player) = 0;
};

class MoveLeftCommand : public ICommand {
	public:
	void Execute(Player& player) override {
		player.MoveLeft();
	}
};

class MoveRightCommand : public ICommand {
	public:
	void Execute(Player& player) override {
		player.MoveRight();
	}
};