#include "Game.h"
#include "PhysicsLibrary.h"

Game::Game()
{
    //Creates an SFML window at a desired resolution.
    sf::RenderWindow newWindow(sf::VideoMode(1280, 720), "SFML and Box2D");
    window = &newWindow;
    window->setFramerateLimit(60);

    //Create Our Chick Sprite
    sf::Texture chickTexture;
    chickTexture.loadFromFile("Sprites/chick.png");
    chickSprite.setTexture(chickTexture);
    textures.push_back(chickTexture);

    sf::Texture pipeTexture;
    pipeTexture.loadFromFile("Sprites/pipe.png");
    pipeSprite.setTexture(pipeTexture);
    textures.push_back(pipeTexture);

    //Create Box2D world
    box2DWorld = new b2World(g_gravity);

    //Create Chick Object (box)
    PhysicsObject* chickObject = new PhysicsObject
    (
        b2Shape::e_polygon,
        &chickSprite,
        b2Vec2(1, 1),
        b2Vec2(2, 2),
        40,
        b2BodyType::b2_dynamicBody,
        box2DWorld
    );

    //Create a pipe object
    PhysicsObject* pipeObject = new PhysicsObject
    (
        b2Shape::e_polygon,
        &pipeSprite,
        b2Vec2(0.5, 3),
        b2Vec2(5, 2),
        0,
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
    physicsObjects.push_back(pipeObject);
    physicsObjects.push_back(groundObject);
}

void Game::StartGame()
{
    //This is the drawing section for SFML.
    while (window->isOpen())
    {
        Process();
    }

    for (PhysicsObject* obj : physicsObjects)
    {
        delete obj;
    }

    delete box2DWorld;
    box2DWorld = nullptr;

}

void Game::Process()
{
    box2DWorld->Step(g_timeStep, 8, 3);

    //Clear the previous window. If we don't do this, we will draw on top of previous stuff.
    window->clear();

    //Window events:
    sf::Event event;
    while (window->pollEvent(event))
    {
        if (event.type == sf::Event::Resized)
        {
            // update the view to the new size of the window
            sf::FloatRect visibleArea(0, 0, event.size.width, event.size.height);
            window->setView(sf::View(visibleArea));
        }
        else if (event.type == sf::Event::Closed)
        {
            window->close();
        }
        else if (event.type == sf::Event::MouseButtonPressed)
        {
            //Check If Mouse Location Is Within A Body
            sf::Vector2i mousePos = sf::Mouse::getPosition(*window);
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

    if (mouseJoint != nullptr)
    {
        sf::Vector2i mousePos = sf::Mouse::getPosition(*window);
        b2Vec2 mousePoint(mousePos.x / g_sizeScale, mousePos.y / g_sizeScale);

        mouseJoint->SetTarget(mousePoint);
    }

    for (int i = 0; i < physicsObjects.size(); i++)
    {
        physicsObjects[i]->Draw(*window);
    }

    //Finally, display the window.
    window->display();
}


void Game::CreatePipe(b2Vec2 _position, float _rotation)
{
    PhysicsObject* pipeObject = new PhysicsObject
    (
        b2Shape::e_polygon,
        &pipeSprite,
        b2Vec2(0.5, 3),
        b2Vec2(5, 2),
        0,
        b2BodyType::b2_dynamicBody,
        box2DWorld
    );
}