//
//  particle.cpp
//  
//
//  Created by Maximilian Joseph Vohmann Barril on 18/1/26.
//

#include "particle.h"

// Initialize all particles
void ParticleSystem::Init(Vector2 winSize) {
    this->windowSize = winSize;
    for(int i=0;i<MAX_PARTICLES;i++){
        float x = (frand() % 10000) / 10000.0f * windowSize.x;
        float y = (frand() % 10000) / 10000.0f * windowSize.y; // random start Y
        particles[i].position = Vector2(x, y);
        particles[i].color = Color::WHITE;
        particles[i].size = Vector2(1, 4 + (frand() % 10000) / 10000.0f*4);
        particles[i].inactive = false;
        particles[i].velocity = Vector2(0, -(100 + (frand() % 10000) / 10000.0f*100));
    }
}

void ParticleSystem::Update(float dt) {
    for(int i=0;i<MAX_PARTICLES;i++){
        particles[i].position += particles[i].velocity * dt;

        // Reset particle if it goes below the screen
        if(particles[i].position.y < 0){
            particles[i].position.y = windowSize.y;
            particles[i].position.x = (frand() % 10000) / 10000.0f * windowSize.x;
        }
    }
}

void ParticleSystem::Render(Image* framebuffer){
    for(int i=0;i<MAX_PARTICLES;i++){
        int x = (int)particles[i].position.x;
        int y = (int)particles[i].position.y;
        for(int j=0; j<(int)particles[i].size.y; j++){
            int yy = y+j;
            if(x >= 0 && x < (int)windowSize.x && yy >=0 && yy < (int)windowSize.y)
                framebuffer->SetPixel(x, yy, particles[i].color);
        }
    }
}
