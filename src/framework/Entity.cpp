//
//  Entity.cpp
//  
//
//  Created by Maximilian Joseph Vohmann Barril on 26/1/26.
//
#include "Entity.h"

void Entity::Init(const char* filename){
    mesh->LoadOBJ(filename);
    model_matrix.SetIdentity();
};
