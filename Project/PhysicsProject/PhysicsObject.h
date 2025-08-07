#pragma once
#include "SFML/Graphics.hpp"
#include "box2d\box2D.h"

class PhysicsObject
{
protected:
	sf::Sprite* sprite = nullptr;
	b2Body* body = nullptr;
	b2Vec2 size = b2Vec2(0.0f, 0.0f);
	b2World* world = nullptr;

	//Size 
public:
	//Rotation Is Measured In Degrees
	PhysicsObject(b2Shape::Type _shapeType, sf::Sprite* _sprite, b2Vec2 _size, b2Vec2 _position, float _rotation, b2BodyType _bodyType, b2World* _world);
	~PhysicsObject();
	
	b2Body* GetBody() const;
	void Draw(sf::RenderWindow& _window);
};

