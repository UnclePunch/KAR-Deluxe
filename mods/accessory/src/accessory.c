#include "text.h"
#include "os.h"
#include "camera.h"
#include "hsd.h"
#include "preload.h"
#include "scene.h"
#include "inline.h"
#include "audio.h"
#include "obj.h"
#include "game.h"

#include "accessory.h"
#include "dynamics.h"

#include "fst/fst.h"
#include "code_patch/code_patch.h"
#include "hoshi/func.h"
#include "hoshi/mod.h"

void Accessory_Init()
{
    // index accessories on disc
}

GOBJ *Accessory_Create(GOBJ *owner_g, MexCostumeDescAccessory *desc)
{
    // init gobj
    GOBJ *a = GObj_Create(7, GAMEPLINK_11, 0);
    AccessoryData *ad = HSD_MemAlloc(sizeof(AccessoryData));    //
    GObj_AddUserData(a, 4, HSD_Free, ad);                       // add user data
    JOBJ *aj = JObj_LoadJoint(desc->joint_desc);                // instantiate model
    GObj_AddObject(a, HSD_OBJKIND_JOBJ, aj);                    // add object and gx cb
    GObj_AddGXLink(a, Accessory_GX, GAMEGX_WEAPON, 0);          //
    GObj_AddProc(a, Accessory_Think, RDPRI_15 + 1);             // add think proc

    // setup colanim stuff
    JObj_ForEachJoint(aj, JOBJ_ChangeClass, 0);

    // init dynamics
    ad->dynamics_num = (desc->dynamic_num <= GetElementsIn(ad->dynamics)) ? desc->dynamic_num : GetElementsIn(ad->dynamics); 
    for (int i = 0; i < ad->dynamics_num; i++)
    {
        JOBJ *j = JObj_GetIndex(aj, desc->dynamic_desc[i]->bone_index);
        ad->dynamics[i] = Dynamics_Create(j, desc->dynamic_desc[i]);
    }

    RiderData *rd = owner_g->userdata;
    ad->attach_to = rd->bones[desc->bone_index].joint;
    ad->ply = rd->ply;

    JObj_AddAnimAll(aj, desc->animjointdesc, desc->matanimjointdesc, 0);
    JObj_SetFrameAndRate(aj, 0, 1.0);
    JObj_AnimAll(aj);

    Accessory_Think(a);

    return a;
}
void Accessory_Think(GOBJ *a)
{
    AccessoryData *ad = a->userdata;
    JOBJ *aj = a->hsd_object;
    GOBJ *r = Ply_GetRiderGObj(ad->ply);
    RiderData *rd = r->userdata;
    JOBJ *bone = ad->attach_to;

    int is_show = (!rd->is_hidden && rd->copy_kind == COPYKIND_NONE && rd->x99c == -1);

    if (is_show)
    {
        // show model
        JObj_ClearFlagsAll(aj, JOBJ_HIDDEN);

        // update hat position
        JObj_SetMtxDirtySub(bone);
        JObj_SetupMtxSub(bone);

        // decompose matrix
        Vec3 scale, rot, pos;
        HSD_MtxGetScale(&bone->rotMtx, &scale);
        HSD_MtxGetRotation(&bone->rotMtx, &rot);
        HSD_MtxGetTranslate(&bone->rotMtx, &pos);

        // // move with fighter model shift
        // pos.X += fp->dmg.vibrate_offset.X;
        // pos.Y += fp->dmg.vibrate_offset.Y;

        // rebuild matrix
        HSD_MtxSRT(&aj->rotMtx, &scale, &rot, &pos, 0);
        aj->flags |= (JOBJ_USER_DEFINED_MTX | JOBJ_MTX_INDEPEND_PARENT | JOBJ_MTS_INDEPEND_SRT);
        JObj_SetMtxDirtySub(aj);

        // animate model when not frozen
        if (!rd->is_no_anim)
        {
            JObj_AnimAll(aj);

            for (int i = 0; i < ad->dynamics_num; i++)
                Dynamics_Think(ad->dynamics[i]);
        }
    }
    else
    {
        // hide model
        JObj_SetFlagsAll(aj, JOBJ_HIDDEN);
    }

    return;
}
void Accessory_GX(GOBJ *a, int pass)
{
    // int (*Rider_GetActiveColAnimKind)(RiderData *rd) = (void *)0x8019c404;
    int (*Rider_GetActiveColAnimPri)(RiderData *rd) = (void *)0x8019c460;
    void (*Rider_ColAnimGX)(RiderData *rd, int pass) = (void *)0x8019c4bc;
    int (*Machine_GetActiveColAnimPri)(MachineData *md) = (void *)0x801d6360;
    void (*Machine_ColAnimGX)(MachineData *md, int pass) = (void *)0x801d63bc;
    void (*ColAnim_GXEnd)() = (void *)0x8006b03c;

    AccessoryData *ad = a->userdata;
    JOBJ *aj = a->hsd_object;
    GOBJ *r = Ply_GetRiderGObj(ad->ply);
    RiderData *rd = r->userdata;
    GOBJ *m = rd->machine_gobj;

    int rider_pri = Rider_GetActiveColAnimPri(rd);
    int machine_pri = m ? Machine_GetActiveColAnimPri(m->userdata) : 0;
    
    if (machine_pri > rider_pri)
        Machine_ColAnimGX(m->userdata, pass);
    else
        Rider_ColAnimGX(rd, pass);
    
    JObj_GX(a, pass);

    ColAnim_GXEnd();

    return;
}

void JOBJ_ChangeClass(JOBJ *j, void *arg)
{
    for (DOBJ *d = j->dobj; d; d = d->next)
    {
        if (!d->mobj)
            continue;
        
        hsdChangeClass((HSD_Obj *)d->mobj, (HSD_ClassInfo *)0x804996c0);
    }
}