#include "Material.h"



Material::Material(Shader* shader, Texture* texture, Vector3 colorComponents, float shininess) {
	shader = shader;
	texture = texture;
	colorComponents = colorComponents;
	shininess = shininess;
}

void Material::Enable() {
	shader->Enable();
}

void Material::Disable() {
	shader->Disable();
}

void Material::setLight(Vector3 position, float intensity) {
	this->sLight.position = position;

	this->sLight.intensity = intensity;
}


