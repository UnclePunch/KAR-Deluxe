#ifndef H_VEC
#define H_VEC

#include "datatypes.h"
#include "os.h"
#include <math.h>

void PSMTXQuat(Mtx *mtx, Quaternion *q);

void PSMTXMultVecSR(Mtx *mtx, Vec3 *, Vec3 *);

void PSMTXTrans(Mtx *mtx, float x, float y, float z);
void PSMTXScale(Mtx *mtx, float x, float y, float z);
void PSMTXTranspose(Mtx *mtx, Mtx *o);

void VECSubtract(Vec3 *a, Vec3 *b, Vec3 *ab);
void VECNormalize(Vec3 *, Vec3 *);
void VECAdd(Vec3 *, Vec3 *, Vec3 *);
void VECScale(Vec3 *, Vec3 *, float);
void VECCrossProduct(Vec3 *a, Vec3 *b, Vec3 *ab);

static float Vec3_DistanceSquared(Vec3 *a, Vec3 *b) { return (a->X - b->X) * (a->X - b->X) + (a->Y - b->Y) * (a->Y - b->Y) + (a->Z - b->Z) * (a->Z - b->Z); }
static float Vec3_Distance(Vec3 *v1, Vec3 *v2) { return sqrtf(Vec3_DistanceSquared(v1, v2)); }

static float Vec3_LengthSquared(Vec3 *v) { return (v->X * v->X) + (v->Y *v->Y) + (v->Z * v->Z); }
static float Vec3_Length(Vec3 *v) { return sqrtf(Vec3_LengthSquared(v)); }

static float PSVECAngle(Vec3* first, Vec3* second)
{
    float dot;
    float len1;
    float len2;
    float denom;
    float value;

    //
    // Dot product
    //
    dot =
        first->X * second->X +
        first->Y * second->Y +
        first->Z * second->Z;

    //
    // Lengths
    //
    len1 = sqrtf(
        first->X * first->X +
        first->Y * first->Y +
        first->Z * first->Z);

    len2 = sqrtf(
        second->X * second->X +
        second->Y * second->Y +
        second->Z * second->Z);

    denom = len1 * len2;

    if (denom <= 1e-8f)
        return 0.0f;

    //
    // Clamp(dot / lengths, -1, 1)
    //
    value = dot / denom;

    if (value < -1.0f)
        value = -1.0f;
    else if (value > 1.0f)
        value = 1.0f;

    //
    // acos
    //
    return acosf(value);
}

static void Quat_FromAxisAngle(
    Quaternion* q,
    Vec3* axis,
    float angle)
{
    float halfAngle;
    float s;

    Vec3 n;

    //
    // Normalize axis
    //
    VECNormalize(axis, &n);

    //
    // Half angle
    //
    halfAngle = angle * 0.5f;

    s = sinf(halfAngle);

    //
    // Quaternion
    //
    q->X = n.X * s;
    q->Y = n.Y * s;
    q->Z = n.Z * s;
    q->W = cosf(halfAngle);
}

static void Quat_Multiply(
    Quaternion* a,
    Quaternion* b,
    Quaternion* ab)
{
    Quaternion r;

    //
    // Hamilton product
    //
    r.W =
        (a->W * b->W) -
        (a->X * b->X) -
        (a->Y * b->Y) -
        (a->Z * b->Z);

    r.X =
        (a->W * b->X) +
        (a->X * b->W) +
        (a->Y * b->Z) -
        (a->Z * b->Y);

    r.Y =
        (a->W * b->Y) -
        (a->X * b->Z) +
        (a->Y * b->W) +
        (a->Z * b->X);

    r.Z =
        (a->W * b->Z) +
        (a->X * b->Y) -
        (a->Y * b->X) +
        (a->Z * b->W);

    *ab = r;
}

static void Quat_FromEuler(Quaternion *q, Vec3 *e)
{
    float dVar1 = cosf(0.5f * e->X);
    float dVar2 = cosf(0.5f * e->Y);
    float dVar3 = cosf(0.5f * e->Z);
    float dVar4 = sinf(0.5f * e->X);
    float dVar5 = sinf(0.5f * e->Y);
    float dVar6 = sinf(0.5f * e->Z);

    q->W = (float)(dVar1 * (dVar2 * dVar3) + (dVar4 * (dVar5 * dVar6)));
    q->X = (float)(dVar4 * (dVar2 * dVar3) - (dVar1 * (dVar5 * dVar6)));
    q->Y = (float)(dVar3 * (dVar1 * dVar5) + (dVar6 * (dVar4 * dVar2)));
    q->Z = (float)(dVar6 * (dVar1 * dVar2) - (dVar3 * (dVar4 * dVar5)));
}


static void Quat_ToEuler(Quaternion* q, Vec3* e)
{
    Mtx m;
    PSMTXQuat(&m, q);
    HSD_MtxGetRotation(&m, e);
}


static void Vec3_Print(Vec3 *v)
{
    OSReport("%f %f %f\n", v->X, v->Y, v->Z);
}


static void Mtx_Print(Mtx *v)
{
    OSReport("%f %f %f\n", (*v)[0][0], (*v)[1][0], (*v)[2][0]);
    OSReport("%f %f %f\n", (*v)[0][1], (*v)[1][1], (*v)[2][1]);
    OSReport("%f %f %f\n", (*v)[0][2], (*v)[1][2], (*v)[2][2]);
    OSReport("%f %f %f\n", (*v)[0][3], (*v)[1][3], (*v)[2][3]);
    OSReport("\n");
}

#endif