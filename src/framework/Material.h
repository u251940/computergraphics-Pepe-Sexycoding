#pragma once

#include "main/includes.h"
#include "framework.h"
#include "Light.h"
#include "shader.h"

struct sLight {
    Vector3 position;
    float intensity;
};

struct sUniformData {
    Matrix44 model_matrix;
    Matrix44 viewProjectionMatrix;
    Vector3 camera_pos;
    float ambientLight;
    sLight sceneLight;
};



class Material {
public:
    Shader* shader;
    Texture* texture;

    Vector3 colorComponents;
    Vector3 kCoefficients;
    float shininess;

    
    Material(Shader* shader, Texture* texture, Vector3 colorComponents, float shininess);
    Material();


    void Enable(const sUniformData& uniform);
    void Disable();
};
