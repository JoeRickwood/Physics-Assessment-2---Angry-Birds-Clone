#include "PhysicsObject.h"
#include "PhysicsLibrary.h"

PhysicsObject::PhysicsObject(b2Shape::Type _shapeType, sf::Sprite* _sprite, b2Vec2 _size, b2Vec2 _position, float _rotation, b2BodyType _bodyType, b2World* _world)
{
	size = _size;
	sprite = _sprite;
	world = _world;

	b2BodyDef bodyDef;
	bodyDef.position = _position;
	bodyDef.type = _bodyType;
	bodyDef.angle = DegToRad(_rotation);
	
	body = world->CreateBody(&bodyDef);

	b2FixtureDef fixtureDef;
	b2PolygonShape polyShape;
	b2CircleShape circleShape;

	switch (_shapeType)
	{
	case b2Shape::e_circle:
		circleShape.m_radius = size.x / 2.0f;
		fixtureDef.shape = &circleShape;
		break;
	case b2Shape::e_edge: //Goon

		break;
	case b2Shape::e_polygon:
		polyShape.SetAsBox(size.x / 2.0f, size.y / 2.0f);
		fixtureDef.shape = &polyShape;
		break;
	case b2Shape::e_chain:

		break;
	default:
		break;
	}

	fixtureDef.friction = 0.5f;
	fixtureDef.density = 1.0f;
	fixtureDef.restitution = 0.3f;
	body->CreateFixture(&fixtureDef);
}

PhysicsObject::~PhysicsObject()
{
	world->DestroyBody(body);
}

b2Body* PhysicsObject::GetBody() const 
{
	return body;
}

void PhysicsObject::Draw(sf::RenderWindow& _window) 
{
	sf::Vector2f spriteScale(size.x / sprite->getTexture()->getSize().x * g_sizeScale,
		size.y / sprite->getTexture()->getSize().y * g_sizeScale);

	sprite->setScale(spriteScale);
	sprite->setOrigin(sprite->getTexture()->getSize().x / 2.0f, sprite->getTexture()->getSize().y / 2.0f);
	sprite->setPosition(body->GetPosition().x * g_sizeScale, body->GetPosition().y * g_sizeScale);
	sprite->setRotation(RadToDeg(body->GetAngle()));

	_window.draw(*sprite);
}
