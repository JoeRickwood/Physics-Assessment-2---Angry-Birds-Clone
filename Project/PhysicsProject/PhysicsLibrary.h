#pragma once
#include "box2d/box2d.h"

const inline float g_sizeScale = 100.0f;
const inline b2Vec2 g_gravity(0.0f, 9.81f);

inline float DegToRad(float _degrees) 
{
	return _degrees * (b2_pi / 180.0f);
}

inline float RadToDeg(float _radians) 
{
	return _radians * (180.0f / b2_pi);
}