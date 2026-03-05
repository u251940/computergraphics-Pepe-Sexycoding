#include "Material.h"



Material::Material(Shader* shader, Texture* texture, Vector3 colorComponents, float shininess) {
	shader = shader;
	texture = texture;
	colorComponents = colorComponents;
	shininess = shininess;
}

void Material::Enable(const sUniformData& uniformData) {
	shader->Enable();

	shader->SetMatrix44("u_model", uniformData.model_matrix);
	shader->SetMatrix44("u_viewprojection", uniformData.viewProjectionMatrix);

	shader->SetUniform1("u_useTexture", texture != nullptr);
	if (uniformData.material.texture) {
		shader->SetTexture("u_texture", uniformData.material.texture);
	}


	
}

void Material::Disable() {
	shader->Disable();
}

void Material::setLight(Vector3 position, float intensity) {
	this->sLight.position = position;

	this->sLight.intensity = intensity;
}


