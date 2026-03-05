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
    Texture * texture;
    Texture * normal;
    
    Shader* shader = nullptr;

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
    Matrix44 modelMatrix;
    Material * material;
    
    
    Entity(const char* filenameMesh);
    Entity(const char* filenameMesh, const char* filenameTexture);

    Entity(const char* filenameMesh, const char* filenameTexture, Material &terial);

    void Render(Image* framebuffer, Camera* camera, const Color& c, FloatImage* zbuffer);
    void Update(float seconds_elapsed);

    void Update2(Matrix44 m);
    void Render(struct sUniformData& uniformData);
    void Render(Camera * camera);

};

#endif // ENTITY_H
