#pragma once

namespace XYZEngine
{
	class ColliderComponent;
	struct Trigger
	{
	public:

		Trigger (ColliderComponent* newFirst, ColliderComponent* newSecond) : first (newFirst), second (newSecond) 	
		{
		};

		ColliderComponent* getCollider();
		ColliderComponent* getCollidee();

		//void setFirst();
		//void setSecond();

	private:
		ColliderComponent* first;
		ColliderComponent* second;

		
	};
}