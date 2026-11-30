#pragma once
#include "Scene.hpp"
#include <memory>

class SceneManager {
private:
	std::unique_ptr<IScene> SceneArr_[3];

	int currentSceneNo_;
	int previousSceneNo_;
public:
	SceneManager() {
		SceneArr_[SCENE::TITLE] = std::make_unique<TitleScene>();
		SceneArr_[SCENE::GAME] = std::make_unique<GameScene>();
		SceneArr_[SCENE::CLEAR] = std::make_unique<ClearScene>();
		currentSceneNo_ = IScene::GetSceneNo();
		previousSceneNo_ = SCENE::NONE;
	}
	~SceneManager() = default;

	int Run(const Input& input) {
		currentSceneNo_ = IScene::GetSceneNo();
		if (currentSceneNo_ != previousSceneNo_) {
			SceneArr_[currentSceneNo_]->Initialize();
			previousSceneNo_ = currentSceneNo_;
		}
		SceneArr_[currentSceneNo_]->Update(input);
		SceneArr_[currentSceneNo_]->Draw();
		return currentSceneNo_;
	}

};