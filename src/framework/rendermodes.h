//
//  rendermodes.h
//  
//
//  Created by Maximilian Joseph Vohmann Barril on 7/2/26.
//

#pragma once

enum class eRenderMode1 {
    POINTCLOUD,
    WIREFRAME,
    TRIANGLES,
    TRIANGLES_INTERPOLATED
};

enum class eRenderMode2 {
    OCCLUSION,
    NO_OCCLUSION,
};

enum class eRenderMode3 {
    TEXTURIZED,
    NOT_TEXTURIZED
};

enum class eRenderMode4 {
    SINGLE_ENTITY,
    MULTIPLE_ENTITIES
};
