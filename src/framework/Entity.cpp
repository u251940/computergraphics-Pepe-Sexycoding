//
//  Entity.cpp
//  
//
//  Created by Maximilian Joseph Vohmann Barril on 26/1/26.
//
#include "Entity.h"

Entity::Entity(const char* filename){
    mesh->loadOBJ(filename);
    model_matrix.setIdentity();
};
