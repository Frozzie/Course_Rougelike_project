
#pragma once

#include "GameWorld.h"
#include "GameObject.h"
#include "CameraComponent.h"
#include <ResourceSystem.h>
#include <SpriteColliderComponent.h>
#include <MovementComponent.h>
#include <SpriteDirectionComponent.h>
#include <SpriteMovementAnimationComponent.h>
#include <HealthManagerComponent.h>

namespace XYZRoguelike
{
	class Player
	{
	public:

		Player(const XYZEngine::Vector2Df& position);

		XYZEngine::GameObject* GetGameObject();

	private:

		XYZEngine::GameObject* gameObject;
	};
}