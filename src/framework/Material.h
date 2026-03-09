#pragma once

#include "main/includes.h"
#include "framework.h"
#include "Light.h"
#include "shader.h"

struct sLight {
    Vector3 position;
    float intensity;
};

#define MAX_LIGHTS 8

struct sUniformData {
    Matrix44 model_matrix;
    Matrix44 viewProjectionMatrix;
    Vector3 camera_pos;
    float ambientLight;
    sLight lights[MAX_LIGHTS];
    int numLights;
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
    
    std::vector<std::string> lightUniformNames;
    std::vector<std::string> lightIntensityNames;
};
