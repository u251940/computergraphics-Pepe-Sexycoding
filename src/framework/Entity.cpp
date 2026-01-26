//
//  Entity.cpp
//  
//
//  Created by Maximilian Joseph Vohmann Barril on 26/1/26.
//
#include "Entity.h"
#include "vector"


Entity::Entity(const char* filename){
    mesh->LoadOBJ(filename);
    model_matrix.SetIdentity();
};

/*void Entity::Render(Image* framebuffer, Camera* camera, const Color& c) {

    vector<Vector3> vertices = this->mesh->GetVertices();

    for (int i = 0; i < sizeof(vertices){
        //Checking vectors lie inside the -1,1 cube
        if (vertices.x > -1 && vertices.x < 1 && vertices.y > -1 && vertices.y < 1) {
            vertices[i] = camera.ProjectVector(Vector3(camera.eye, camera.up, camera.center) * vertices[i];
            vertices[i] = camera->GetViewProjectionMatrix() * vertices[i];
        }
    }
};

*/