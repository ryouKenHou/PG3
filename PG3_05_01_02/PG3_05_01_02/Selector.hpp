#pragma once
#include <Novice.h>
class Selector;

class Unit {
private:
	int mapX_ = 0;
	int mapY_ = 0;
	int mapSize_ = 32;
	int id_ = 0;
	bool isSelected_= false;
public:
	Unit() = default;	
	Unit(int mapX, int mapY, int id) : mapX_(mapX), mapY_(mapY), id_(id) {
	}
	void Initialize(int id) {
		id_ = id;
	}

	void Update() {
	}

	void Draw() {
		int x = mapX_ * (mapSize_);
		int y = mapY_ * (mapSize_);
		Novice::DrawBox(x+4, y+4, mapSize_-8, mapSize_-8, 0.0f, 0xFFFFFFFF, kFillModeSolid);
		if (isSelected_) {
			Novice::DrawBox(x+4, y+4, mapSize_-8, mapSize_-8, 0.0f, 0xFF4400FF, kFillModeSolid);
		}
	}

	void Move(int x, int y) {
		mapX_ += x;
		mapY_ += y;
	}

	void MoveEnd(Selector* selector);

	void SetMapPosition(int x, int y) {
		mapX_ = x;
		mapY_ = y;
	}

	void SetSelected(bool isSelected) {
		isSelected_ = isSelected;
	}

	int GetMapX() const {
		return mapX_;
	}

	int GetMapY() const {
		return mapY_;
	}
};

class Selector {
private:
	int mapX_;
	int mapY_;
	int mapSize_;

	int selectMode_;

	Unit* unit_ = nullptr; // unit array
	int unitCount_ = 0; // number of units
	Unit* selectedUnit_ = nullptr;

public:
	Selector() = default;

	void Initialize() {
		mapX_ = 0;
		mapY_ = 0;
		mapSize_ = 32;
		selectMode_ = 0;
	}

	void Update() {}

	void Draw() {
		for (int i = 0; i < 720; i += mapSize_) {
			Novice::DrawLine(0, i, 1280, i, 0xFFFFFFFF);
		}
		for (int i = 0; i < 1280; i += mapSize_) {
			Novice::DrawLine(i, 0, i, 720, 0xFFFFFFFF);
		}

		if(selectMode_ == 0) {
			int x = (int)mapX_ * mapSize_;
			int y = (int)mapY_ * mapSize_;
			Novice::DrawBox(x, y, mapSize_, mapSize_, 0.0f, 0xFF0000FF, kFillModeWireFrame);
		}

		for (size_t i = 0; i < unitCount_; ++i) {
			unit_[i].Draw();
		}
		
	}
	void Move(int x, int y) {
		mapX_ += x;
		mapY_ += y;
	}

	void SelectUnit() {
		if (selectedUnit_ != nullptr) {
			selectedUnit_->SetSelected(false);
		}
		selectedUnit_ = nullptr;

		size_t arraySize = unitCount_;
		for (size_t i = 0; i < arraySize; ++i) {
			if (unit_[i].GetMapX() == mapX_ && unit_[i].GetMapY() == mapY_) {
				selectedUnit_ = &unit_[i];
				selectedUnit_->SetSelected(true);
				selectMode_ = 1;
				return;
			}
		}

		selectMode_ = 0;
	}	

	void SetUnit(Unit* unit, int unitCount) {
		unit_ = unit;
		unitCount_ = unitCount;
	}

	void MoveSelectedUnit(int x, int y) {
		if (selectedUnit_ != nullptr) {
			selectedUnit_->Move(x, y);
		}
	}

	void SetSelectMode(int mode) {
		selectMode_ = mode;
	}

	void SetPosition(int x, int y) {
		mapX_ = x;
		mapY_ = y;
	}

	int GetSelectMode() const {
		return selectMode_;
	}

	Unit* GetSelectedUnit() const {
		return selectedUnit_;
	}

};

void Unit::MoveEnd(Selector* selector) {
	isSelected_ = false;
	if (selector == nullptr) {
		return;
	}
	selector->SetSelectMode(0);
	selector->SetPosition(mapX_, mapY_);
}