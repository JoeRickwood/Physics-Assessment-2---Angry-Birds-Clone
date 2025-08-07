#include "PhysicsObject.h"
#include "PhysicsLibrary.h"

#include <iostream>
#include <vector>
#include <windows.h>

using namespace std;

int main()
{
    //Creates an SFML window at a desired resolution.
    sf::RenderWindow window(sf::VideoMode(1280, 720), "SFML and Box2D");
    window.setFramerateLimit(60);     
    
    //Create Our Chick Sprite
    sf::Texture chickTexture;
    chickTexture.loadFromFile("Sprites/chick.png");

    sf::Sprite chickSprite;
    chickSprite.setTexture(chickTexture);

    //Create Box2D world
    b2World* box2DWorld = new b2World(g_gravity);
    vector<PhysicsObject*> physicsObjects;

    //Create Chick Object (box)
    PhysicsObject* chickObject = new PhysicsObject
    (
        b2Shape::e_polygon,
        &chickSprite,
        b2Vec2(1, 1),
        b2Vec2(5, 2),
        40,
        b2BodyType::b2_dynamicBody,
        box2DWorld
    );

    PhysicsObject* groundObject = new PhysicsObject(
        b2Shape::e_polygon,
        &chickSprite,
        b2Vec2(10, 1),
        b2Vec2(5, 7),
        0,
        b2BodyType::b2_staticBody,
        box2DWorld
    );

    physicsObjects.push_back(chickObject);
    physicsObjects.push_back(groundObject);

    float deltaTime = 1.0f / 60.0f;
    float timer = 0.0f;

    b2MouseJoint* mouseJoint = nullptr;

    //This is the drawing section for SFML.
    while (window.isOpen())
    {
        //Clear the previous window. If we don't do this, we will draw on top of previous stuff.
        window.clear();

        //Window events:
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            else if (event.type == sf::Event::MouseButtonPressed) 
            {
                //Check If Mouse Location Is Within A Body
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                b2Vec2 mousePoint(mousePos.x / g_sizeScale, mousePos.y / g_sizeScale);

                for (b2Body* bodyIterator = box2DWorld->GetBodyList(); bodyIterator != nullptr; bodyIterator = bodyIterator->GetNext())
                {
                    if (bodyIterator->GetType() != b2BodyType::b2_dynamicBody) 
                    {
                        continue;
                    }

                    b2Transform transform = bodyIterator->GetTransform();

                    if (bodyIterator->GetFixtureList()->GetShape()->TestPoint(transform, mousePoint)) //Found Body
                    {
                        b2MouseJointDef mouseJointDef;
                        mouseJointDef.bodyA = groundObject->GetBody();
                        mouseJointDef.bodyB = bodyIterator;
                        mouseJointDef.target = mousePoint;
                        mouseJointDef.collideConnected = true;
                        mouseJointDef.maxForce = 1000.0f * bodyIterator->GetMass();
                        mouseJointDef.damping = 10.0f;
                        mouseJointDef.stiffness = 500.0f;

                        mouseJoint = (b2MouseJoint*)box2DWorld->CreateJoint(&mouseJointDef);
                        mouseJoint->SetTarget(mousePoint);
                        break;
                    }
                }
            }
            else if (event.type == sf::Event::MouseButtonReleased) 
            {
                if (mouseJoint != nullptr) 
                {
                    box2DWorld->DestroyJoint(mouseJoint);
                    mouseJoint = nullptr;
                }
            }
        }

        box2DWorld->Step(1.0f / 60.0f, 8, 3);

        if (mouseJoint != nullptr)
        {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            b2Vec2 mousePoint(mousePos.x / g_sizeScale, mousePos.y / g_sizeScale);

            mouseJoint->SetTarget(mousePoint);
        }

        for (int i = 0; i < physicsObjects.size(); i++)
        {
            physicsObjects[i]->Draw(window);
        }

        //Finally, display the window.
        window.display();
    }

    for (PhysicsObject* obj : physicsObjects)
    {
        delete obj;
    }

    delete box2DWorld;
    box2DWorld = nullptr;

    return 0;
}