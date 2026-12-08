// RHLine.cpp — translation unit with __FILE__ evidence at 0x00521210 / 0x00521810
// / 0x005218e0 ("P:\Robin Hood\RHline.cpp", symbols/functions-by-file.tsv).
//
// BINDING (0x005218e0 -> RHSeekPoint::SerializeAllData(SBFile&)):
//   - its first act writes the tag "RHSeekPoint::SerializeAllData" (0x006b0744)
//     via RHSerializeName (0x005e1b70);
//   - its final act is a call to 0x00521810; the Mac oracle's
//     RHSeekPoint::SerializeAllData ends by calling RHSeekPoint::SerializeStatus.
//
// BINDING (0x00521810 -> RHSeekPoint::SerializeStatus(SBFile&)):
//   - it writes the tag "RHSeekPoint" (0x006b0738);
//   - its field sequence (+0x14 dword, +0x38 byte, +0x39 byte) matches the Mac
//     RHSeekPoint::SerializeStatus (symbols/mac-functions-by-file.tsv);
//   - it is the tail callee of 0x005218e0, fixing it as the status serialiser.
//
// BINDING (0x00521210 -> RHUnk00520ae0::Serialize(SBFile&)):
//   - it writes NO tag and its leading field sequence (+0x04, +0x08, +0x34, two
//     embedded vectors, four dwords, byte flags) matches the Mac
//     RHRepulsivePoint::Serialize;
//   - it is called from RHElementObject::Serialize at +0xbc (0x004b22f4), whose
//     constructor builds that member with 0x00520ae0.
//
#include "SBNullstr.h"
#include "RHLine.h"
#include <stddef.h>
#include <stdlib.h>

DECOMP_SIZE_ASSERT(RHSeekPointVector, 0x10)
DECOMP_SIZE_ASSERT(RHSeekPointIndices, 0x20)
DECOMP_SIZE_ASSERT(RHSeekPoint, 0x40)
DECOMP_STATIC_ASSERT(offsetof(RHSeekPointIndices, m_current) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHSeekPointIndices, m_dirty) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHSeekPointIndices, m_forward) == 0x15)
DECOMP_STATIC_ASSERT(offsetof(RHSeekPointIndices, m_index) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHSeekPointIndices, m_value) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHSeekPoint, m_18) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHSeekPoint, m_38) == 0x38)
DECOMP_STATIC_ASSERT(offsetof(RHSeekPointDirectionView, value) == 0x10)

#include "RHSpatialLines.h"
#include <math.h>

SBGeoVector2D FUN_005fc580(const SBGeoVector2D &vector, float scale);
extern double g_unk0x00677d90;

DECOMP_SIZE_ASSERT(RHMobileUnk0051fd10, 0x44)
DECOMP_SIZE_ASSERT(RHUnk00520ae0, 0x40)
DECOMP_STATIC_ASSERT(offsetof(RHMobileUnk0051fd10, m_34) == 0x34)
DECOMP_STATIC_ASSERT(offsetof(RHMobileUnk0051fd10, m_3c) == 0x3c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00520ae0, m_24) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00520ae0, m_30) == 0x30)

// STUB: GAME 0x0051ff60
bool RHMobileUnk0051fd10::ComputeDeviation(SBGeoVector2D &result, const SBGeoVector2D &heading,
                                           const SBGeoPoint2D &position, const SBGeoPoint2D &,
                                           float radius, float distance, float clearance) const
{
    SBGeoVector2D offset;
    double correction = clearance + m_28;
    offset = position.Unk005fc110(First());
    double normalDistance = offset.FUN_005fc660(m_34);

    if (distance > 0.0f)
    {
        if (distance < correction)
        {
            if (normalDistance < correction)
                correction = radius * -0.95;
            else
                correction = normalDistance - correction;
        }
        else
        {
            if (clearance + m_24 <= distance)
                return false;
            double force = (distance - clearance) * m_2c + m_30;
            correction = normalDistance - (distance * force + (g_unk0x00677d90 - force) * normalDistance);
        }
        if (fabs(correction) > radius)
            return false;
        bool forward = heading.FUN_005fc660(m_3c) > 0.0f;
        float along = (float)sqrt(radius * radius - correction * correction);
        if (forward)
            result = ((-correction) * m_34).Unk005fc190(along * m_3c);
        else
            result = -SBGeoVector2D((correction * m_34).Unk005fc190(along * m_3c));
        return true;
    }

    if (distance > -correction)
    {
        if (normalDistance > -correction)
            correction = radius * 0.95;
        else
            correction = normalDistance + correction;
    }
    else
    {
        if (-distance >= clearance + m_24)
            return false;
        double force = (-distance - clearance) * m_2c + m_30;
        correction = normalDistance - (distance * force + (g_unk0x00677d90 - force) * normalDistance);
    }
    if (fabs(correction) > radius)
        return false;
    bool forward = heading.FUN_005fc660(m_3c) > 0.0f;
    float along = (float)sqrt(radius * radius - correction * correction);
    if (forward)
        result = ((-correction) * m_34).Unk005fc190(along * m_3c);
    else
        result = -SBGeoVector2D((correction * m_34).Unk005fc190(along * m_3c));
    return true;
}

// FUNCTION: GAME 0x00520e10
bool RHUnk00520ae0::ComputeDeviation(SBGeoVector2D &result, const SBGeoVector2D &heading,
    const SBGeoPoint2D &position, const SBGeoPoint2D &, float travelRadius,
    float obstructionDistance, float clearance) const
{
    RHUnk005fc3b0 displacement;
    float remaining = obstructionDistance - clearance;
    double distance;
    if (remaining - m_30 < 0.0f)
    {
        displacement.SBGeoVector2D::operator=(Unk005fc110(position));
        distance = displacement.Unk005fc6a0(1.0f);
        if (distance - clearance - m_30 < 0.0)
        {
            if (distance < obstructionDistance)
                clearance = (float)(travelRadius * 0.99 + distance);
            else
                clearance = (float)(travelRadius * 0.99 + obstructionDistance);
        }
        else
        {
            clearance += m_30;
            displacement.SBGeoVector2D::operator=(Unk005fc110(position));
            distance = displacement.Unk005fc6a0(1.0f);
        }
    }
    else if (remaining - m_24 < 0.0f)
    {
        displacement.SBGeoVector2D::operator=(Unk005fc110(position));
        distance = displacement.Unk005fc6a0(1.0f);
        double weight = remaining * m_28 + m_2c;
        clearance = (float)(obstructionDistance * weight + (g_unk0x00677d90 - weight) * distance);
    }
    else
        return false;

    if (distance < (double)1.0e-15f)
        return false;

    displacement.FUN_005fc4d0((float)(g_unk0x00677d90 / distance));
    double forward = ((travelRadius * travelRadius - clearance * clearance) / distance + distance) *
        0.5;

    if (travelRadius < fabs(forward))
        return false;

    double lateral = sqrt(travelRadius * travelRadius - forward * forward);
    if (heading.FUN_005fc680(displacement, 1.0f) > 0.0f)
        result = FUN_005fc580(displacement, (float)forward).Unk005fc190(
            FUN_005fc580(displacement.FUN_005fc8f0(false, 1.0f), (float)lateral));
    else
        result = FUN_005fc580(displacement, (float)forward).Unk005fc190(
            FUN_005fc580(displacement.FUN_005fc8f0(true, 1.0f), (float)lateral));
    return true;
}

// FUNCTION: GAME 0x00521210
bool RHUnk00520ae0::Serialize(SBFile &file)
{
    if (file.Access(&m_x, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0,
                 // STRING: GAME 0x6b071c
                 "P:\\Robin Hood\\RHline.cpp",
                 0x5c5,
                 "Serialize failed reason is %s",
                 reason);
        return false;
    }
    if (file.Access(&m_y, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x5c6, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_34, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x5c8, "Serialize failed reason is %s", reason);
        return false;
    }

    m_14.Serialize(file);
    m_1c.Serialize(file);

    if (file.Access(&m_24, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x5cd, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_28, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x5ce, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_2c, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x5cf, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_30, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x5d0, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_id, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x5d2, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_35, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x5d4, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_36, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x5d5, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_37, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x5d6, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_38, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x5d7, "Serialize failed reason is %s", reason);
        return false;
    }

    return true;
}

// FUNCTION: GAME 0x00521810
bool RHSeekPoint::SerializeStatus(SBFile &file)
{
    // STRING: GAME 0x6b0738
    RHSerializeName(file, "RHSeekPoint");

    if (file.Access(&m_14, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x6e5, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_38, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x6e6, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&m_39, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", 0x6e7, "Serialize failed reason is %s", reason);
        return false;
    }

    return true;
}

#include "RHPathGeometryCalls.h"

class RHFastFindGrid;
extern RHFastFindGrid *g_unk0x6c0a9c;

#define RHSEEK_ACCESS(value, bytes, line) \
    if (file.Access(&(value), bytes) < 0) { \
        SBString *error = file.GetError(); \
        const char *reason = error->m_chars ? error->m_chars : ""; \
        SBAssert(0, "P:\\Robin Hood\\RHline.cpp", line, "Serialize failed reason is %s", reason); \
        return false; \
    }

// FUNCTION: GAME 0x005218e0
bool RHSeekPoint::SerializeAllData(SBFile &file)
{
    // STRING: GAME 0x6b0744
    RHSerializeName(file, "RHSeekPoint::SerializeAllData");
    RHSEEK_ACCESS(m_position.x, 4, 0x6fe);
    RHSEEK_ACCESS(m_position.y, 4, 0x6ff);
    RHSEEK_ACCESS(m_position.layer, 2, 0x700);
    ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, m_position.area);
    RHSEEK_ACCESS(m_14, 4, 0x702);
    unsigned long count;
    unsigned short value;
    if (file.m_bLoading) {
        RHSEEK_ACCESS(count, 4, 0x707);
        RHSeekPointIndices &indices = m_18;
        indices.m_values.Clear();
        indices.m_dirty = true;
        for (unsigned long index = 0; index < count; ++index) {
            RHSEEK_ACCESS(value, 2, 0x70d);
            if (indices.FUN_005226a0(value, true) == -1) {
                typedef std::vector<unsigned short> Values;
                void (Values::*insert)(unsigned short *, unsigned, const unsigned short &) = &Values::insert;
                (indices.m_values.*insert)(indices.m_values.end(), 1, value);
                indices.m_dirty = true;
            }
        }
    } else {
        count = m_18.m_values.size();
        RHSEEK_ACCESS(count, 4, 0x715);
        for (unsigned long index = 0; index < count; ++index) {
            value = m_18.m_values[index];
            RHSEEK_ACCESS(value, 2, 0x71b);
        }
    }
    RHSEEK_ACCESS(m_38, 1, 0x71f);
    RHSEEK_ACCESS(m_39, 1, 0x720);
    if (SerializeStatus(file))
        return true;
    return false;
}

#undef RHSEEK_ACCESS

// FUNCTION: GAME 0x00521770
RHSeekPoint::RHSeekPoint()
{
    m_14 = 0;
    m_position.area = 0;
    m_39 = false;
}

// SYNTHETIC: GAME 0x005217a0
// RHSeekPoint::`scalar deleting destructor'

// FUNCTION: GAME 0x005217c0
RHSeekPoint::~RHSeekPoint()
{
}

// FUNCTION: GAME 0x00521c10
RHSeekPoint::RHSeekPoint(const RHSeekPointDirectionView *source)
{
    m_position = source->position;
    RHSeekPointIndices &indices = m_18;
    if (indices.Find(source->value, true) == -1) {
        typedef std::vector<unsigned short> Values;
        void (Values::*insert)(unsigned short *, unsigned, const unsigned short &) = &Values::insert;
        (indices.m_values.*insert)(indices.m_values.begin(), 1, source->value);
        indices.m_dirty = true;
    }
    m_14 = 0;
    m_39 = false;
}

SBGeoVector2D FUN_0040ec20(const RHMalignityPosition &first, RHMalignityPosition second);

// STUB: GAME 0x00521d50
RHSeekPoint::RHSeekPoint(RHMalignityPosition *position)
{
    m_position = *position;
    m_14 = 0;
    m_39 = false;
    switch (rand() & 3) {
    case 0:
        m_18.AddDirection(0);
        m_18.AddDirection(3);
        m_18.AddDirection(7);
        m_18.AddDirection(11);
        break;
    case 1:
        m_18.AddDirection(2);
        m_18.AddDirection(5);
        m_18.AddDirection(10);
        m_18.AddDirection(14);
        break;
    case 2:
        m_18.AddDirection(2);
        m_18.AddDirection(7);
        m_18.AddDirections(13, 1);
        break;
    case 3:
        m_18.AddDirection(4);
        m_18.AddDirection(10);
        m_18.AddDirection(15);
        break;
    }
}

// FUNCTION: GAME 0x00522070
bool RHSeekPoint::FUN_00522070(const RHSeekPointDirectionView *source)
{
    if (FUN_0040ec20(source->position, m_position).FUN_005fc700(1.0f) <= 10.0f) {
        m_18.Add(source->value);
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x005226a0
long RHSeekPointIndices::FUN_005226a0(const unsigned short &value, bool forward)
{
    unsigned short *first = m_values.begin();
    m_dirty = false;
    m_value = value;
    int count = !first ? 0 : m_values.end() - first;
    if (forward == true)
    {
        m_forward = true;
        m_current = first;
        int i = 0;
        for (; i < count; ++i, ++m_current)
        {
            if (*m_current == m_value)
                break;
        }
        return m_index = i < count ? i : -1;
    }
    else
    {
        m_forward = false;
        m_current = m_values.end() - 1;
        for (; count > 0; --count, --m_current)
        {
            if (*m_current == m_value)
                break;
        }
        return m_index = count > 0 ? count - 1 : -1;
    }
}

void RHSeekPoint::Emit(SBFile &file)
{
    FUN_00522070((const RHSeekPointDirectionView *)this);
    SerializeStatus(file);
    SerializeAllData(file);
}
