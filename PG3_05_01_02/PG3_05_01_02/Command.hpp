#pragma once
#include "Selector.hpp"

class ICommand {
public:
	virtual ~ICommand() = default;
	virtual void Execute() = 0;
};

class SelectorMoveCommand : public ICommand {
private:
	Selector* selector_;
	int dx_;
	int dy_;
public:
	SelectorMoveCommand(Selector* selector, int dx, int dy) : selector_(selector), dx_(dx), dy_(dy) {
	}
	void Execute() override {
		selector_->Move(dx_, dy_);
	}
};

class SelectUnitCommand : public ICommand {
private:
	Selector* selector_;
public:
	SelectUnitCommand(Selector* selector) : selector_(selector) {
	}
	void Execute() override {
		selector_->SelectUnit();
	}
};

class UnitMoveCommand : public ICommand {
private:
	Unit* unit_;
	int dx_;
	int dy_;
public:
	UnitMoveCommand(Unit* unit, int dx, int dy) : unit_(unit), dx_(dx), dy_(dy) {
	}
	void Execute() override {
		unit_->Move(dx_, dy_);
		dx_ = -dx_;
		dy_ = -dy_;
	}
};

class UnitMoveEndCommand : public ICommand {
private:
	Unit* unit_;
	Selector* selector_;
public:
	UnitMoveEndCommand(Unit* unit, Selector* selector) : unit_(unit), selector_(selector) {
	}
	void Execute() override {
		unit_->MoveEnd(selector_);
	}
};