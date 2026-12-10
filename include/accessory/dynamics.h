#ifndef INC_DYNAMICS_H
#define INC_DYNAMICS_H

#include "os.h"

typedef struct Dynamics Dynamics;

typedef struct DynamicsDesc {
    int bone_index;

    struct {
        float damping;
        float stiffness;

        Quaternion rot;
        float limit;
        
        Vec3 limit1;
        Vec3 limit2;

        float inertia_damping;
        float resistance;
    } *bones;
    int bone_num;

    float damping_multiplier;
    float stiffness_multiplier;
    float length_scale_multiplier;
} DynamicsDesc;

#endif