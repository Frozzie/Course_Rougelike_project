
#include "Enemy.h"
#include "Player.h"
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

	Enemy::Enemy(const XYZEngine::Vector2Df& position)
	{
		gameObject = XYZEngine::GameWorld::Instance()->CreateGameObject("Enemy");
		auto transform = gameObject->GetComponent<XYZEngine::TransformComponent>();
		transform->SetWorldPosition(position);

		auto renderer = gameObject->AddComponent<XYZEngine::SpriteRendererComponent>();
		renderer->SetTexture(*XYZEngine::ResourceSystem::Instance()->GetTextureMapElementShared("enemy", 0));
		renderer->SetPixelSize(100, 100);

		auto input = gameObject->AddComponent<XYZEngine::InputComponent>();

		auto movement = gameObject->AddComponent<XYZEngine::MovementComponent>();
		movement->SetSpeed(250.f);

		auto spriteDirection = gameObject->AddComponent<XYZEngine::SpriteDirectionComponent>();

		auto rigidbody = gameObject->AddComponent<XYZEngine::RigidbodyComponent>();
		rigidbody->SetKinematic(false);

		auto collider = gameObject->AddComponent<XYZEngine::SpriteColliderComponent>();

		auto animator = gameObject->AddComponent<XYZEngine::SpriteMovementAnimationComponent>();
		animator->Initialize("enemy", 6.f);

		auto HP = gameObject->AddComponent<XYZEngine::HealthManager>();

		HP->Health_set(100);
		HP->Armor_set(0);
	}

	Enemy::Enemy()
	{
		gameObject = XYZEngine::GameWorld::Instance()->CreateGameObject("Enemy");
		auto transform = gameObject->GetComponent<XYZEngine::TransformComponent>();
		transform->SetWorldPosition({ 15 / 3 * 128.f, 15 / 2 * 128.f });

		auto renderer = gameObject->AddComponent<XYZEngine::SpriteRendererComponent>();
		renderer->SetTexture(*XYZEngine::ResourceSystem::Instance()->GetTextureMapElementShared("enemy", 0));
		renderer->SetPixelSize(100, 100);

		auto input = gameObject->AddComponent<XYZEngine::InputComponent>();

		auto movement = gameObject->AddComponent<XYZEngine::MovementComponent>();
		movement->SetSpeed(250.f);

		auto spriteDirection = gameObject->AddComponent<XYZEngine::SpriteDirectionComponent>();

		auto rigidbody = gameObject->AddComponent<XYZEngine::RigidbodyComponent>();
		rigidbody->SetKinematic(false);

		auto collider = gameObject->AddComponent<XYZEngine::SpriteColliderComponent>();

		auto animator = gameObject->AddComponent<XYZEngine::SpriteMovementAnimationComponent>();
		animator->Initialize("enemy", 6.f);

		auto HP = gameObject->AddComponent<XYZEngine::HealthManager>();

		HP->Health_set(100);
		HP->Armor_set(0);
	}

	void Enemy::Attack()
	{
		gameObject = XYZEngine::GameWorld::Instance()->CreateGameObject("Attack");
		auto collider = gameObject->AddComponent<XYZEngine::SpriteColliderComponent>();
		std::function<void(XYZEngine::Trigger)> hit;
		
		hit = [](XYZEngine::Trigger trigger) {
			bool flag = true;
			if (flag = true)
			{
				//trigger.getCollidee()->GetGameObject()->GetComponent<XYZEngine::HealthManager>()->Health_down(10);
				flag = false;
			}
		};

		collider->SetTrigger(true);
		collider->SubscribeTriggerEnter(hit); 
		//collider->GetGameObject<>();
	}

	XYZEngine::GameObject* Enemy::GetGameObject()
	{
		return gameObject;
	}

	// Enemy_atk functions

	Enemy_atk::Enemy_atk()
	{
		gameObject = XYZEngine::GameWorld::Instance()->CreateGameObject("Attack");
		auto collider = gameObject->AddComponent<XYZEngine::SpriteColliderComponent>();
		std::function<void(XYZEngine::Trigger)> hit;

		hit = [](XYZEngine::Trigger trigger) {
			bool flag = true;
			if (flag = true)
			{
				//trigger.getCollidee()->GetGameObject()->GetComponent<XYZEngine::HealthManager>()->Health_down(10);
				flag = false;
			}
			};

		collider->SetTrigger(true);
		collider->SubscribeTriggerEnter(hit);
		//collider->GetGameObject<>();
	}


	void Enemy_atk::Update(float DeltaTime)
	{

	}

	void Enemy_atk::Render()
	{

	}


}