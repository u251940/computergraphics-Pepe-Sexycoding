#pragma once

#include "main/includes.h"
#include "framework.h"
#include "Light.h"
#include "shader.h"

typedef struct {
	Vector3 position;
	float intensity;
} sLight;

typedef struct {
	Matrix44 model_matrix;
	Matrix44 viewProjectionMatrix;
	float ambientLight;
	sLight sceneLight;
	Material material;
} sUniformData;


class Material {
	//Attributes
	Shader* shader;
	Texture* texture;

	Vector3 colorComponents;

	Vector3 kCoefficients;

	float shininess;

	//sLight struct


	sLight sLight;

	//sUniformData


public:
	sUniformData uniformData;

	//Methods
	Material(Shader* shader, Texture* texture, Vector3 colorComponents, float shininess);

	void Enable(const sUniformData& uniformData);

	void Disable();

	void setLight(Vector3 position, float intensity);


};