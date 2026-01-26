#include "mesh.h"
#include "image.h"


class Entity {
public:
    Mesh* mesh = new Mesh();
    Matrix44 model_matrix = Matrix44();

    Entity(const char* filename);


    void Render(Image* framebuffer, Camera* camera, const Color& c);

};