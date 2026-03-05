#pragma once

#include "main/includes.h"
#include "framework.h"
#include "shader.h"




class Material {
	//Attributes
	Shader* shader;
	Texture* texture;

	Vector3 colorComponents;

	Vector3 kCoefficients;

	float shininess;

	//sLight struct
	typedef struct {
		Vector3 position;
		float intensity;
	} sLight;

	sLight sLight;

	



	//Methods
	Material(Shader* shader, Texture* texture, Vector3 colorComponents, float shininess);

	void Enable();

	void Disable();

	void setLight(Vector3 position, float intensity);


};