#ifndef RHPROJECTILEVECTOR_H
#define RHPROJECTILEVECTOR_H

#include "RHUnk00613e90.h"

struct RHProjectileVector : public RHUnk00613e90
{
    RHProjectileVector() {}
    RHProjectileVector(float x, float y, float z) : RHUnk00613e90(x, y, z) {}
    explicit RHProjectileVector(const RHUnk00613e90 &value) : RHUnk00613e90(value) {}
    RHProjectileVector(const RHUnk00613e90 &from, const RHUnk00613e90 &to) : RHUnk00613e90(from, to) {}
    RHProjectileVector Scaled(const float &scale) const
    {
        RHProjectileVector result;
        result.x = x * scale;
        result.y = y * scale;
        result.z = z * scale;
        return result;
    }
    int FUN_004b7fc0(const RHProjectileVector &other) const;
    void Set(float first, float second, float third)
    {
        x = first;
        y = second;
        z = third;
    }
    void FUN_004b8840(const RHProjectileVector &other);
};

#endif
