#ifndef H_DYNAMICS
#define H_DYNAMICS

#include "vec.h"
#include "os.h"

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

typedef enum DOMAXIS {
    AXIS_X,
    AXIS_Y,
    AXIS_Z,
} DOMAXIS;

typedef struct DynamicJoint {
    int index;
    JOBJ *joint;

    Vec3 position;
    Vec3 rotation;
    Vec3 scale;

    Vec3 world_pos;

    Vec3 angular_axis;
    float angular_velocity;

    Vec3 rest_rotation;

    float bone_length;
    float inv_bone_length;

    float followdamping;
    float rest_pose_stiffness;
    float rotation_limit;
    float inertia_damping;
    float resistance;

    DOMAXIS axis;
} DynamicJoint;

typedef struct Dynamics {
    int bone_num;
    DynamicJoint *bones;

    float damping_multiplier;
    float stiffness_multiplier;
    float length_scale_factor;
} Dynamics;

typedef struct DynamicsGroup {
    uint desc_num;
    DynamicsDesc *desc;
    uint bubble_num;
    void *bubbles;
    uint *bone_apply_table;
} DynamicsGroup;

static void PSMTXInverseRot(Mtx inverse)
{
    // transpose ONLY rotation part
    float t;

    t = inverse[0][1]; inverse[0][1] = inverse[1][0]; inverse[1][0] = t;
    t = inverse[0][2]; inverse[0][2] = inverse[2][0]; inverse[2][0] = t;
    t = inverse[1][2]; inverse[1][2] = inverse[2][1]; inverse[2][1] = t;

}

Dynamics *Dynamics_Create(JOBJ *root, DynamicsDesc *desc);
void Dynamics_Think(Dynamics *);
#endif