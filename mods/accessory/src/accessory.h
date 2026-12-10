#ifndef MOD_ACCESSORY_H
#define MOD_ACCESSORY_H

#include "stage.h"
#include "colanim.h"

#include "hoshi/settings.h"

#include "dynamics.h"

typedef struct MexCostumeDescAccessory MexCostumeDescAccessory;

typedef struct MexCostumeDesc // this is the symbol in the file
{

    void *costume_vis_lookup; // 0x0
    void *costume_mat_lookup; // 0x4
    int accessory_num;        // 0x8
    struct MexCostumeDescAccessory
    {
        JOBJDesc *joint_desc;
        int bone_index;
        int dynamic_num;
        DynamicsDesc **dynamic_desc;
        int ftparts_num;
        void *ftparts;
        int dynamic_hit_num;
        void **dynamic_hit_desc;
        AnimJointDesc *animjointdesc;
        MatAnimJointDesc *matanimjointdesc;
        void *script;
    } **accessories;
} MexCostumeDesc;

typedef struct MexCostumeRuntime
{
    JOBJDesc *joint_desc;
    MatAnimJointDesc *matanim_desc;
    int x08;
    int x0C;
    int x10;
    HSD_Archive *archive;
} MexCostumeRuntime;

typedef struct MexCostumeRuntimeDesc
{
    MexCostumeRuntime *runtimes;
    int count;
} MexCostumeRuntimeDesc;

typedef struct AccessoryExport
{
    GOBJ *(*Accessory_Create)(GOBJ *owner_g, MexCostumeDescAccessory *desc);
} AccessoryExport;

typedef struct AccessoryData
{
    u8 ply;
    JOBJ *attach_to;
    int dynamics_num;
    Dynamics *dynamics[10];
    union
    {
        struct
        {
            int smoke_timer;
            JOBJ *smoke_jobj;
        } xmas_hat;
    };
} AccessoryData;

void Accessory_Init();

GOBJ *Accessory_Create(GOBJ *owner_g, MexCostumeDescAccessory *desc);
void Accessory_Think(GOBJ *a);
void Accessory_GX(GOBJ *a, int pass);

void JOBJ_ChangeClass(JOBJ *j, void *arg);

#endif
