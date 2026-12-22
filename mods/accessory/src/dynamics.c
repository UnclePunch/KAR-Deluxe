#include "dynamics.h"
#include "hsd.h"
#include "inline.h"

void RotateAboutUnitAxis(
    Vec3* direction,
    float angle,
    Vec3* rotationAxis)
{
    float s = sinf(angle);
    float c = cosf(angle);

    Vec3 cross;
    Vec3 scaledDirection;
    Vec3 scaledCross;
    Vec3 scaledAxis;

    Vec3 rotated;

    float dot;

    //
    // cross = axis x direction
    //
    VECCrossProduct(
        rotationAxis,
        direction,
        &cross);

    //
    // dot = axis · direction
    //
    dot =
        rotationAxis->X * direction->X +
        rotationAxis->Y * direction->Y +
        rotationAxis->Z * direction->Z;

    //
    // direction * cos
    //
    VECScale(
        direction,
        &scaledDirection,
        c);

    //
    // cross * sin
    //
    VECScale(
        &cross,
        &scaledCross,
        s);

    //
    // axis * dot * (1 - cos)
    //
    VECScale(
        rotationAxis,
        &scaledAxis,
        dot * (1.0f - c));

    //
    // rotated =
    //     direction * cos +
    //     cross * sin +
    //     axis * dot * (1 - cos)
    //
    VECAdd(
        &scaledDirection,
        &scaledCross,
        &rotated);

    VECAdd(
        &rotated,
        &scaledAxis,
        &rotated);

    *direction = rotated;
}

void RotateToward(
    Vec3 *direction,
    Vec3 *targetDirection,
    float amount)
{
    float angle = PSVECAngle(direction, targetDirection);
    if (angle <= 0) return;

    Vec3 rotationAxis;
    VECCrossProduct(direction, targetDirection, &rotationAxis);
    if (Vec3_LengthSquared(&rotationAxis) <= 0) return;

    VECNormalize(&rotationAxis, &rotationAxis);

    RotateAboutUnitAxis(
        direction,
        angle * amount,
        &rotationAxis);
}

void GetChildDirection(
    Mtx matrix,
    DynamicJoint* child,
    Vec3* outDirection)
{
    Vec3 childWorldPosition;
    Vec3 boneWorldPosition;

    //
    // Transform child local translation by matrix
    //
    PSMTXMultVec(
        matrix,
        &child->position,
        &childWorldPosition);

    //
    // Extract matrix translation
    //
    HSD_MtxGetTranslate(matrix, &boneWorldPosition);

    //
    // direction = childWorldPosition - boneWorldPosition
    //
    VECSubtract(
        &childWorldPosition,
        &boneWorldPosition,
        outDirection);

    //
    // Normalize
    //
    VECNormalize(
        outDirection,
        outDirection);
}

void DampRotation(DynamicJoint *joint)
{
    switch (joint->axis)
    {
        case AXIS_X:
            joint->rotation.X *= 0.9f;
            break;

        case AXIS_Y:
            joint->rotation.Y *= 0.9f;
            break;

        case AXIS_Z:
            joint->rotation.Z *= 0.9f;
            break;
    }
}

void UpdateJointRotation(
    DynamicJoint* joint,
    Mtx parentMatrix,
    Vec3* fromDirection,
    Vec3* toDirection)
{
    // if (joint->index == 1)
    // {
    //     Vec3_Print(fromDirection);
    //     Vec3_Print(toDirection);
    //     OSReport("\n");
    // }
    float angle;

    Vec3 rotationAxis;

    Mtx inverse;

    Vec3 localAxis;

    Quaternion delta;
    Quaternion current;
    Quaternion result;

    //
    // angle =
    //     angle(fromDirection, toDirection)
    //
    angle = PSVECAngle(fromDirection, toDirection);

    if (_fabs(angle) <= 1e-5f)
        return;

    //
    // rotationAxis =
    //     normalize(cross(fromDirection, toDirection))
    //
    VECCrossProduct(
        fromDirection,
        toDirection,
        &rotationAxis);

    VECNormalize(
        &rotationAxis,
        &rotationAxis);

    //
    // inverse = transpose(parentMatrix)
    //
    PSMTXTranspose(
        parentMatrix,
        inverse);

    //
    // localAxis =
    //     TransformPosition(rotationAxis, inverse)
    //
    
    PSMTXMultVecSR(
        inverse,
        &rotationAxis,
        &localAxis);

    VECNormalize(
        &localAxis,
        &localAxis);

    //
    // delta =
    //     Quaternion.FromAxisAngle(localAxis, angle)
    //
    Quat_FromAxisAngle(
        &delta,
        &localAxis,
        angle);

    //
    // current =
    //     EulerToQuat(joint->rotation)
    //
    Quat_FromEuler(
        &current,
        &joint->rotation);

    //
    // result = delta * current
    //
    Quat_Multiply(&delta, &current, &result);

    //
    // result quaternion -> euler
    //
    Quat_ToEuler(&result, &joint->rotation);
}

void ApplyDamping(
    Dynamics *d,
    DynamicJoint *bone,
    Vec3 *direction,
    Vec3 *targetDirection)
{
    float strength = bone->followdamping * d->damping_multiplier;
    if (strength >= 1.0) return;

    RotateToward(
        direction,
        targetDirection,
        1.0 - strength);
}

void ApplyGravity(
    Dynamics *d,
    DynamicJoint *bone,
    Vec3 *direction)
{
    Vec3 gravity = {0, -1, 0};

    float angle = PSVECAngle(&gravity, direction);
    if (angle <= 0) return;

    float gravityAngle = _fabs(sinf(angle) * bone->inv_bone_length);

    Vec3 rotationAxis;
    VECCrossProduct(direction, &gravity, &rotationAxis);
    VECNormalize(&rotationAxis, &rotationAxis);

    RotateAboutUnitAxis(
        direction,
        gravityAngle,
        &rotationAxis);
}

void ApplyRestPoseConstraint(
    DynamicJoint *bone,
    Vec3 *restDirection,
    Vec3 *direction)
{
    if (bone->rest_pose_stiffness <= 0)
        return;

    float angle = PSVECAngle(direction, restDirection);

    if (angle <= bone->rest_pose_stiffness)
    {
        *direction = *restDirection;
        return;
    }

    RotateToward(
        direction,
        restDirection,
        bone->rest_pose_stiffness / angle);
}

void ApplyAngularVelocity(
    DynamicJoint *bone,
    Vec3 *direction)
{
    if (bone->angular_velocity == 0)
        return;

    RotateAboutUnitAxis(
        direction,
        bone->angular_velocity,
        &bone->angular_axis);
}

void UpdateAngularVelocity(
    DynamicJoint *bone,
    Vec3 *previousDirection,
    Vec3 *currentDirection)
{
    bone->angular_velocity = PSVECAngle(previousDirection, currentDirection);

    if (bone->angular_velocity > 0)
    {
        VECCrossProduct(previousDirection, currentDirection, &bone->angular_axis);
        VECNormalize(&bone->angular_axis, &bone->angular_axis);
    }

    float decay = bone->inertia_damping;

    if (bone->angular_velocity > decay)
        bone->angular_velocity -= decay;
    else if (bone->angular_velocity < -decay)
        bone->angular_velocity += decay;
    else
        bone->angular_velocity = 0;
}

void ApplyMaxAngleChange(
    DynamicJoint *bone,
    Vec3 *previousDirection,
    Vec3 *direction)
{
    if (bone->bone_length <= 0)
        return;

    float angle = PSVECAngle(previousDirection, direction);

    if (angle <= bone->resistance)
        return;

    RotateToward(
        direction,
        previousDirection,
        bone->resistance / angle);
}

void ApplyRotationLimit(
    DynamicJoint *bone,
    Vec3 *restDirection,
    Vec3 *direction)
{
    float angle = PSVECAngle(direction, restDirection);

    if (angle <= bone->rotation_limit)
        return;

    RotateToward(
        direction,
        restDirection,
        (angle - bone->rotation_limit) / angle);
}

void SimulateBone(
    Dynamics *d,
    DynamicJoint *bone,
    DynamicJoint *child,
    Mtx parentMatrix)
{
    Mtx restMatrix;
    Mtx currentMatrix;

    Vec3 restDirection;
    Vec3 currentDirection;

    Vec3 simulatedDirection;
    Vec3 previousDirection;

    //
    // restMatrix =
    //     scaleMatrix *
    //     (restRotationMatrix *
    //     (translationMatrix * parentMatrix));
    //

    HSD_MtxSRT(restMatrix, &bone->scale, &bone->rest_rotation, &bone->position, 0);
    PSMTXConcat(
        parentMatrix,
        restMatrix,
        restMatrix);

    //
    // currentMatrix =
    //     scaleMatrix *
    //     (currentRotationMatrix *
    //     (translationMatrix * parentMatrix));
    //

    HSD_MtxSRT(currentMatrix, &bone->scale, &bone->rotation, &bone->position, 0);
    PSMTXConcat(
        parentMatrix,
        currentMatrix,
        currentMatrix);

    //
    // bone.WorldPosition =
    //     currentMatrix.ExtractTranslation();
    //

    HSD_MtxGetTranslate(currentMatrix, &bone->world_pos);

    //
    // restDirection =
    //     GetChildDirection(restMatrix, child);
    //

    GetChildDirection(
        restMatrix,
        child,
        &restDirection);

    //
    // currentDirection =
    //     GetChildDirection(currentMatrix, child);
    //

    GetChildDirection(
        currentMatrix,
        child,
        &currentDirection);

    //
    // simulatedDirection =
    //     (child.WorldPosition - bone.WorldPosition).Normalized();
    //

    VECSubtract(
        &child->world_pos,
        &bone->world_pos,
        &simulatedDirection);

    VECNormalize(
        &simulatedDirection,
        &simulatedDirection);

    previousDirection = simulatedDirection;

    //
    // Physics
    //

    ApplyDamping(
        d,
        bone,
        &simulatedDirection,
        &currentDirection);

    ApplyGravity(
        d,
        bone,
        &simulatedDirection);

    ApplyAngularVelocity(
        bone,
        &simulatedDirection);

    ApplyMaxAngleChange(
        bone,
        &previousDirection,
        &simulatedDirection);

    ApplyRestPoseConstraint(
        bone,
        &restDirection,
        &simulatedDirection);

    ApplyRotationLimit(
        bone,
        &restDirection,
        &simulatedDirection);

    UpdateAngularVelocity(
        bone,
        &previousDirection,
        &simulatedDirection);

    //
    // Update joint rotation
    //
    
    UpdateJointRotation(
        bone,
        parentMatrix,
        &currentDirection,
        &simulatedDirection);
    
    DampRotation(bone);

    //
    // parentMatrix =
    //     scaleMatrix *
    //     (rotationMatrix *
    //     (translationMatrix * parentMatrix));
    //
    
    HSD_MtxSRT(currentMatrix, &bone->scale, &bone->rotation, &bone->position, 0);
    PSMTXConcat(
        parentMatrix,
        currentMatrix,
        parentMatrix);
}

void Dynamics_DebugPrint(Dynamics *d)
{
    // for (int i = 0; i < d->bone_num; i++)
    // {
    //     DynamicJoint *current = &d->bones[i];

    //     Mtx v;
    //     HSD_MkRotationMtx(
    //         &v,
    //         &current->rest_rotation);
    //     Mtx_Print(v);
    // }
    Dynamics_Think(d);
}

Dynamics *Dynamics_Create(JOBJ *root, DynamicsDesc *desc)
{
    Dynamics *d = HSD_MemAlloc(sizeof(Dynamics));
    d->bones = HSD_MemAlloc(sizeof(DynamicJoint) * desc->bone_num);
    d->damping_multiplier   = desc->damping_multiplier;
    d->stiffness_multiplier = desc->stiffness_multiplier;
    d->length_scale_factor  = desc->length_scale_multiplier;

    // init bone data
    int i = 0;
    for (;
        i < desc->bone_num &&
        root;
        i++,
        root = root->child)
    {
        DynamicJoint *j = &d->bones[i];

        j->index = i;
        j->joint = root;
        JObj_GetWorldPosition(root, 0, &j->world_pos);

        j->position = root->desc->position;
        j->rotation = root->desc->rotation;
        j->scale = root->desc->scale;

        j->followdamping        = desc->bones[i].damping;
        j->rest_pose_stiffness  = desc->bones[i].stiffness;
        j->rest_rotation        = root->desc->rotation; // *(Vec3 *)&desc->bones[i].rot; TODO: read from param
        j->rotation_limit       = desc->bones[i].limit;
        j->resistance           = desc->bones[i].resistance;
        j->inertia_damping      = desc->bones[i].inertia_damping;
    }
    d->bone_num = i;

    // determine axis and length
    for (int i = 0; i < d->bone_num - 1; i++)
    {
        DynamicJoint *current = &d->bones[i];
        DynamicJoint *next = &d->bones[i + 1];

        current->bone_length = Vec3_Distance(&current->world_pos, &next->world_pos);
        current->inv_bone_length =
                    current->bone_length <= 0
                    ? 0
                    : d->length_scale_factor / current->bone_length;

        float ax = _fabs(next->joint->desc->position.X);
        float ay = _fabs(next->joint->desc->position.Y);
        float az = _fabs(next->joint->desc->position.Z);

        current->axis = 
            ax >= ay && ax >= az ? AXIS_X : 
            ay >= az ? AXIS_Y :
            AXIS_Z;
    }

    Dynamics_DebugPrint(d);

    return d;
}

void Dynamics_UpdateFinalBonePosition(Dynamics *d, Mtx matrix)
{
    DynamicJoint *last = &d->bones[d->bone_num - 1];

    Mtx local;
    HSD_MtxSRT(local, &last->scale, &last->rotation, &last->position, 0);
    PSMTXConcat(matrix, local, matrix);

    HSD_MtxGetTranslate(matrix, &last->world_pos);
}

void Dynamics_Think(Dynamics *d)
{
    if (d->bone_num <= 0) return;
    
    // JOBJ *root = d->bones->joint->parent->parent;
    // JObj_SetFlags(root, JOBJ_USER_DEFINED_MTX | JOBJ_MTS_INDEPEND_SRT | JOBJ_MTX_INDEPEND_PARENT);
    // root->trans.Y = 25;
    // JObj_SetupMtxSub(root);

    //
    Mtx mtx;
    PSMTXIdentity(mtx);
    PSMTXCopy(d->bones->joint->parent->rotMtx, mtx);

    for (int i = 0; i < d->bone_num - 1; i++)
    {
        SimulateBone(
            d,
            &d->bones[i],
            &d->bones[i + 1],
            mtx);
    }

    Dynamics_UpdateFinalBonePosition(d, mtx);
    
    // apply rotations to model
    for (int i = 0; i < d->bone_num - 1; i++)
        *((Vec3 *)&d->bones[i].joint->rot) = d->bones[i].rotation;

    JObj_SetMtxDirtySub(d->bones[0].joint);
}