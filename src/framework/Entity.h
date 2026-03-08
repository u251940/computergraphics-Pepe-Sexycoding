//
//  Entity.h
//  
//
//  Created by Maximilian Joseph Vohmann Barril on 26/1/26.
//
#include "mesh.h"
#include "image.h"
#include "rendermodes.h"
#include "shader.h"
#include "Material.h"

#ifndef ENTITY_H
#define ENTITY_H

class Entity {
public:
    Mesh * mesh;
    
    Matrix44 model_matrix;

    bool isFilled;
    eRenderMode1 mode1;
    eRenderMode2 mode2;
    eRenderMode3 mode3;

    //Animation variables
    bool uRotation;
    bool uTranslation;
    bool uSize;

    float totalTime = 0;
    Matrix44 base_model_matrix;
    bool baseSaved = false;


    //Lab5 Attributes
    Material * material;
    
    Entity(const char* filenameMesh, Material * mat);
    Entity(const char* filenameMesh);
    Entity(const char* filenameMesh, const char* filenameTexture);


    //void Render(Image* framebuffer, Camera* camera, const Color& c, FloatImage* zbuffer);
    //void Update(float seconds_elapsed);

    //void Update2(Matrix44 m);
    void Render(struct sUniformData& uniformData);
    //void Render(Camera * camera);

    void setMaterial(Vector3 colorCompoments, Vector3 kCoefficients, float shininess);
};

#endif // ENTITY_H
