#pragma once

#include <SFML/Graphics.hpp>
#include "PhysicsObject.h"

class Game
{
protected:
	sf::RenderWindow* window;

	sf::Sprite chickSprite;
	sf::Sprite pipeSprite;

	b2World* box2DWorld;

	std::vector<PhysicsObject*> physicsObjects;
	std::vector<sf::Texture> textures;

	PhysicsObject* groundObject = nullptr;

	float timer = 0.0f;

	b2MouseJoint* mouseJoint = nullptr;

public:
	Game();
	
	void StartGame();
	void Process();
	void CreatePipe(b2Vec2 _position, float _rotation);
};

