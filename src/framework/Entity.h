//
//  Entity.h
//  
//
//  Created by Maximilian Joseph Vohmann Barril on 26/1/26.
//
#include "mesh.h"
#include "image.h"
#include "rendermodes.h"

#ifndef ENTITY_H
#define ENTITY_H

class Entity {
public:
    Mesh * mesh = new Mesh();
    Image * texture = new Image();
    Matrix44 model_matrix;
    bool isFilled;
    eRenderMode1 mode1;
    eRenderMode2 mode2;
    eRenderMode3 mode3;
    
    
    Entity(const char* filenameMesh);
    Entity(const char* filenameMesh, const char* filenameTexture);
    void Render(Image* framebuffer, Camera* camera, const Color& c, FloatImage* zbuffer);
    void Update(Matrix44 m);
};

#endif // ENTITY_H
