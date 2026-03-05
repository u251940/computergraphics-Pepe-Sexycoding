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

	shader->SetVector3("u_light_pos", uniformData.sceneLight.position);
	shader->SetUniform1("u_light_intensity", uniformData.sceneLight.intensity);
	shader->SetUniform1("u_ambient_light", uniformData.ambientLight);

	//Material information
	shader->SetVector3("u_color", this->colorComponents);
	shader->SetUniform1("u_shininess", this->shininess);
	shader->SetVector3("u_k_coefficients", this->kCoefficients);

	shader->SetUniform1("u_useTexture", texture != nullptr);
	if (texture) {
		shader->SetTexture("u_texture", texture);
	}

}

Material::Material() {
	
}

void Material::Disable() {
	shader->Disable();
}

void Material::setLight(Vector3 position, float intensity) {
	this->sLight.position = position;

	this->sLight.intensity = intensity;
}


