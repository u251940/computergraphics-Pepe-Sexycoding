#include "Entity.h"
#include <vector> // Correct header
#include <iostream>



Entity::Entity(const char* filename){
    mesh->LoadOBJ(filename);
    model_matrix.SetIdentity();
};


void Entity::Render(Image* framebuffer, Camera* camera, const Color& c) {
    // 1. Access the vertices from the mesh
    const std::vector<Vector3>& vertices = mesh->GetVertices();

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
        int s0_x = (int)((p0.x + 1.0f) * 0.5f * framebuffer->width-1);
        int s0_y = (int)((p0.y + 1.0f) * 0.5f * framebuffer->height-1);

        int s1_x = (int)((p1.x + 1.0f) * 0.5f * framebuffer->width-1);
        int s1_y = (int)((p1.y + 1.0f) * 0.5f * framebuffer->height-1);

        int s2_x = (int)((p2.x + 1.0f) * 0.5f * framebuffer->width-1);
        int s2_y = (int)((p2.y + 1.0f) * 0.5f * framebuffer->height-1);

        //Draw the triangle wireframe
        framebuffer->DrawLineDDA(s0_x, s0_y, s1_x, s1_y, c);
        framebuffer->DrawLineDDA(s1_x, s1_y, s2_x, s2_y, c);
        framebuffer->DrawLineDDA(s2_x, s2_y, s0_x, s0_y, c);
    }
};
