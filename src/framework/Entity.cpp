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
    texture = Texture::Get(filenameTexture);
    
    if(!texture || texture->texture_id == 0){
        std::cout << "Failed to load texture: " << filenameTexture << std::endl;
    }
};

Entity::Entity(const char* filenameMesh, const char* filenameTexture, Material &material) {
    mesh = new Mesh();
    mesh->LoadOBJ(filenameMesh);
    model_matrix.SetIdentity();
    isFilled = false;
    texture = Texture::Get(filenameTexture);

    if (!texture || texture->texture_id == 0) {
        std::cout << "Failed to load texture: " << filenameTexture << std::endl;

        material = material;
    }
};

/*void Entity::Render(Image* framebuffer, Camera* camera, const Color& c, FloatImage* zbuffer) {
    
    //Set to not textured if no texture was loaded
    if(texture->pixels == NULL){
        mode3 = eRenderMode3::NOT_TEXTURIZED;
    }
    // 1. Access the vertices and uvs from the mesh
    const std::vector<Vector3>& vertices = mesh->GetVertices();
    const std::vector<Vector2>& uvs = mesh->GetUVs();

    // 2. Iterate through vertices 3 at a time (since they form triangles)
    for (size_t i = 0; i < vertices.size(); i += 3) {

        // Get the three vertices of the current triangle (Local Space)
        Vector3 v0 = vertices[i];
        Vector3 v1 = vertices[i + 1];
        Vector3 v2 = vertices[i + 2];

        // Transform from Local Space to World Space
        // Multiply the vector by the model matrix
        Vector3 w0 = model_matrix * v0;
        Vector3 w1 = model_matrix * v1;
        Vector3 w2 = model_matrix * v2;

        //Project from World Space to Clip Space (NDC) using the Camera
        // This applies View matrix, Projection matrix, and perspective division
        Vector3 p0 = camera->ProjectVector(w0);
        Vector3 p1 = camera->ProjectVector(w1);
        Vector3 p2 = camera->ProjectVector(w2);

        // Clipping: Check if the triangle is inside the canonical view volume [-1, 1]
        if (p0.x < -1 || p0.x > 1 || p0.y < -1 || p0.y > 1 || p0.z < -1 || p0.z > 1 ||
            p1.x < -1 || p1.x > 1 || p1.y < -1 || p1.y > 1 || p1.z < -1 || p1.z > 1 ||
            p2.x < -1 || p2.x > 1 || p2.y < -1 || p2.y > 1 || p2.z < -1 || p2.z > 1) {
            continue;
        }

        // 6. Convert Clip Space ([-1,1]) to Screen Space ([0, width], [0, height
        int s0_x = (int)((p0.x + 1.0f) * 0.5f * (framebuffer->width-1));
        int s0_y = (int)((p0.y + 1.0f) * 0.5f * framebuffer->height-1);

        int s1_x = (int)((p1.x + 1.0f) * 0.5f * (framebuffer->width-1));
        int s1_y = (int)((p1.y + 1.0f) * 0.5f * (framebuffer->height-1));

        int s2_x = (int)((p2.x + 1.0f) * 0.5f * (framebuffer->width-1));
        int s2_y = (int)((p2.y + 1.0f) * 0.5f * (framebuffer->height-1));
        
        //Create vectors
        Vector2 d0 = Vector2(s0_x, s0_y);
        Vector2 d1 = Vector2(s1_x, s1_y);
        Vector2 d2 = Vector2(s2_x, s2_y);
        
        if(mode1 == eRenderMode1::WIREFRAME){
            isFilled = false;
            //Draw the triangle wireframe
            framebuffer->DrawTriangle(d0, d1, d2, c, isFilled, c);
        }
        
        if(mode1 == eRenderMode1::TRIANGLES){
            if(mode3 == eRenderMode3::TEXTURIZED){
                Vector3 i0 = Vector3(s0_x, s0_y, p0.z);
                Vector3 i1 = Vector3(s1_x, s1_y, p1.z);
                Vector3 i2 = Vector3(s2_x, s2_y, p2.z);
                
                Vector2 uv0 = uvs[i];
                Vector2 uv1 = uvs[i+1];
                Vector2 uv2 = uvs[i+2];
                
                framebuffer->DrawTriangleTexturedFlat(i0, i1, i2, uv0, *texture, zbuffer, mode2);
            }
            else{
                isFilled = true;
                //Draw the triangle wireframe
                framebuffer->DrawTriangle(d0, d1, d2, c, isFilled, c);
            }
        }
        
        if(mode1 == eRenderMode1::TRIANGLES_INTERPOLATED){
            
            Vector3 i0 = Vector3(s0_x, s0_y, p0.z);
            Vector3 i1 = Vector3(s1_x, s1_y, p1.z);
            Vector3 i2 = Vector3(s2_x, s2_y, p2.z);
            
            if(mode3 == eRenderMode3::TEXTURIZED){
                Vector2 uv0 = uvs[i];
                Vector2 uv1 = uvs[i+1];
                Vector2 uv2 = uvs[i+2];
                Color c0 = Color::BLUE;
                Color c1 = Color::GREEN;
                Color c2 = Color::RED;
                framebuffer->DrawTriangleInterpolated(i0, i1, i2, c0, c1, c2, uv0, uv1, uv2, *texture, zbuffer, mode2);
            }
            else{
                Color c0 = Color::BLUE;
                Color c1 = Color::GREEN;
                Color c2 = Color::RED;
                framebuffer->DrawTriangleInterpolated(i0, i1, i2, c0, c1, c2, zbuffer, mode2);
            }
        }
    }
};

void Entity::Update(float seconds_elapsed)
{
    totalTime += seconds_elapsed;

    if (!baseSaved) {
        base_model_matrix = model_matrix;
        baseSaved = true;
    }

    if (uTranslation == true) {
        //Translation Animation
        float speed = 2.0f;
        float amplitude = 2.0f;

        float offset = cosf(totalTime * speed) * amplitude;

        Matrix44 Translation3;
        Translation3.MakeTranslationMatrix(offset, 0, 0);

        model_matrix = Translation3 * base_model_matrix;
    }

    if (uRotation == true) {
        //Rotating Animation
        Matrix44 R;

        float angular_speed = 2.0f * DEG2RAD;
        float angle = angular_speed * totalTime;
        R.MakeRotationMatrix(2 * DEG2RAD, Vector3(0, 0, 1));

        model_matrix = model_matrix * R;
    }

    if (uSize == true) {
        //Sacling Matrix
        float speed = 1.0f;
        float amplitude = 2.0f;

        float offset = cosf(totalTime * speed) * amplitude + 3;

        Matrix44 S;
        S.MakeScaleMatrix(offset, offset, offset);

        model_matrix = model_matrix * S;
    }
}

void Entity::Update2(Matrix44 m) {
    model_matrix = m * model_matrix;

};*/

void Entity::Render(struct sUniformData& uniformData){
    uniformData.model_matrix = this->modelMatrix;

    this->material->Enable(uniformData);
    
    if (this->mesh) {
        this->mesh->Render();
    }
    
    this->material->Disable();
    
};

void Entity::Render(Camera* camera) {
    shader->Enable();
    shader->SetMatrix44("u_model", model_matrix);
    shader->SetMatrix44("u_viewprojection", camera->viewprojection_matrix);

    // Disable unused textures
    shader->SetUniform1("u_useTexture", texture != nullptr);

    if (texture) {
        shader->SetTexture("u_texture", texture);
    }

    mesh->Render();
    shader->Disable();
}