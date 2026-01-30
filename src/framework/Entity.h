//
//  Entity.h
//  
//
//  Created by Maximilian Joseph Vohmann Barril on 26/1/26.
//
#include "mesh.h"
#include "image.h"

class Entity {
public:
    Mesh * mesh = new Mesh();
    Matrix44 model_matrix;
    
    void Init(const char* filename);
    void Render(Image* framebuffer, Camera* camera, const Color& c);
};
