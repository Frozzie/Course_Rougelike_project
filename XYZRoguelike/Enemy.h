#pragma once

#include "Component.h"

namespace XYZRoguelike
{
	class Enemy
	{
	public:

		Enemy(const XYZEngine::Vector2Df& position);
		Enemy();

		XYZEngine::GameObject* GetGameObject();

		void Attack();

	private:

		XYZEngine::GameObject* gameObject;

	};

	class Enemy_atk : public Enemy, public Component
	{
	public:

		Enemy_atk();

		void Update(float DeltaTime);
		void Render();

	private:

		XYZEngine::GameObject* gameObject;

	};
}