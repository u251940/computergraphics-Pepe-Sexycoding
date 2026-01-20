//
//  particle.h
//  
//
//  Created by Maximilian Joseph Vohmann Barril on 18/1/26.
//
#pragma once

#include "image.h"
#include "utils.h"

//We implemented a rain system

class ParticleSystem {

        static const int MAX_PARTICLES = 100;
        
        Vector2 windowSize;

        struct Particle {
                Vector2 position;
                Vector2 velocity; // Normalized speed and direction of the particle
                Color color;
                Vector2 size;
                float acceleration;
                bool inactive; // Particle is not used/expired, so it can be recreated
        };

        Particle particles[MAX_PARTICLES];

    public:
        void Init(Vector2 windowSize);
        void Render(Image* framebuffer);
        void Update(float dt);
};
