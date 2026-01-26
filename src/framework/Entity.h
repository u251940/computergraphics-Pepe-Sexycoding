//
//  Entity.h
//  
//
//  Created by Maximilian Joseph Vohmann Barril on 26/1/26.
//

class Entity{
public:
    Mesh * mesh = new Mesh();
    Matrix44 model_matrix = new Matrix44();
    
    Entity(const char* filename);
}
