#include "Entity.h"
#include "Material.h"
#include <vector> // Correct header
#include <iostream>



Entity::Entity(const char* filenameMesh){
    mesh = new Mesh();
    mesh->LoadOBJ(filenameMesh);
    model_matrix.SetIdentity();
    isFilled = false;
};


Entity::Entity(const char* filenameMesh, const char* filenameTexture) {
    mesh = new Mesh();
    mesh->LoadOBJ(filenameMesh);
    model_matrix.SetIdentity();
    isFilled = false;

};


Entity::Entity(const char* filenameMesh, Material * mat) {
    mesh = new Mesh();
    mesh->LoadOBJ(filenameMesh);
    model_matrix.SetIdentity();
    isFilled = false;

        this->material = mat;
};

void Entity::Render(struct sUniformData& uniformData){
    uniformData.model_matrix = this->model_matrix;

    this->material->Enable(uniformData);
    
    if (this->mesh) {
        this->mesh->Render();
    }
    
    this->material->Disable();
    
};

//void Entity::Render(Camera* camera) {
//    shader->Enable();
//    shader->SetMatrix44("u_model", model_matrix);
//    shader->SetMatrix44("u_viewprojection", camera->viewprojection_matrix);
//
//    // Disable unused textures
//    shader->SetUniform1("u_useTexture", texture != nullptr);
//
//    if (texture) {
//        shader->SetTexture("u_texture", texture);
//    }
//
//    mesh->Render();
//    shader->Disable();
//}

void Entity::setMaterial(Vector3 colorComponents, Vector3 kCoefficients, float shininess) {
    material->colorComponents = colorComponents;
    material->kCoefficients = kCoefficients;
    material->shininess = shininess;
}