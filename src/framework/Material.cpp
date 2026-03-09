#include "Material.h"
#include "application.h"



Material::Material(Shader* shader, Texture* texture, Vector3 colorComponents, float shininess) {
	this->shader = shader;
	this->texture = texture;
	this->colorComponents = colorComponents;
	this->shininess = shininess;
}

Material::Material() {
	this->shader = nullptr;
	this->texture = nullptr; // ¡Esto evita el crash!
	this->shininess = 1.0f;
	this->colorComponents = Vector3(1.0f, 1.0f, 1.0f);
	this->kCoefficients = Vector3(1.0f, 1.0f, 1.0f);
}

void Material::Enable(const sUniformData& uniform) {
    shader->Enable();
    
    shader->SetMatrix44("u_model", uniform.model_matrix);
    shader->SetMatrix44("u_viewprojection", uniform.viewProjectionMatrix);
    shader->SetVector3("u_camera_pos", uniform.camera_pos);
    shader->SetUniform1("ambientLight", uniform.ambientLight);
    shader->SetUniform1("shininess", this->shininess);
    shader->SetVector3("u_k_coefficients", this->kCoefficients);
    shader->SetVector3("u_color", this->colorComponents);
    
    // Pass array of lights
    int n = std::min(uniform.numLights, MAX_LIGHTS);
    
    for(int i = 0; i < n; i++) {
        std::string posName = "lights[" + std::to_string(i) + "].position";
        std::string intensityName = "lights[" + std::to_string(i) + "].intensity";
        shader->SetVector3(posName.c_str(), uniform.lights[i].position);
        shader->SetUniform1(intensityName.c_str(), uniform.lights[i].intensity);
    }
    
    shader->SetUniform1("numLights", uniform.numLights);
    
    // Texture
    shader->SetUniform1("u_useTexture", texture != nullptr);
    if(texture) {
        shader->SetTexture("u_texture", texture);
    }
}


void Material::Disable() {
	shader->Disable();
}

