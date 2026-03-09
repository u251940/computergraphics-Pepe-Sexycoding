#pragma once
#include "main/includes.h"
#include "framework.h"

class Light {
public:
	Vector3 position;
	float intensity;

	Light(Vector3 position, float intensity);
};