#include "SBNullstr.h"
#include "SBGeoBoundingBox2D.h"

// TEMPLATE: GAME 0x00578c50 FOLDED
// ?Destroy@SBGeoBoundingBox2D@@QAEXXZ
void SBGeoBoundingBox2D::Destroy()
{
}


// FUNCTION: GAME 0x00607c70
bool SBGeoBoundingBox2D::Serialize(SBFile &file)
{
    if (file.Access(&m_p0.m_x, 4) < 0)
    {
        SBString *error = file.GetError();
        SBAssert(0,
            // STRING: GAME 0x006bb528
            "P:\\Robin Hood\\SBLibNG\\SBGeoBoundingBox2D.cpp", 0x115,
            "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
        return false;
    }
    if (file.Access(&m_p0.m_y, 4) < 0)
    {
        SBString *error = file.GetError();
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBGeoBoundingBox2D.cpp", 0x116,
            "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
        return false;
    }
    if (file.Access(&m_p1.m_x, 4) < 0)
    {
        SBString *error = file.GetError();
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBGeoBoundingBox2D.cpp", 0x117,
            "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
        return false;
    }
    if (file.Access(&m_p1.m_y, 4) < 0)
    {
        SBString *error = file.GetError();
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBGeoBoundingBox2D.cpp", 0x118,
            "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
        return false;
    }
    if (file.Access(&m_flag, 1) < 0)
    {
        SBString *error = file.GetError();
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBGeoBoundingBox2D.cpp", 0x11a,
            "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
        return false;
    }
    return true;
}

// FUNCTION: GAME 0x00607d90
void SBGeoBoundingBox2D::FUN_00607d90()
{
    m_flag = false;
}

// FUNCTION: GAME 0x00607dc0
void SBGeoBoundingBox2D::Unk00607dc0(const SBGeoPoint2D &point)
{
    float x = point.m_x;
    float y = point.m_y;
    if (!m_flag || x < m_p0.m_x) m_p0.m_x = x;
    if (!m_flag || x > m_p1.m_x) m_p1.m_x = x;
    if (!m_flag || m_p0.m_y > y) m_p0.m_y = y;
    if (!m_flag || m_p1.m_y < y) m_p1.m_y = y;
    m_flag = true;
}

// FUNCTION: GAME 0x00607f00
bool SBGeoBoundingBox2D::FUN_00607f00(const RHMobileUnk006100e0 &segment) const
{
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    if (!m_flag) return true;
    {
        first = segment;
        second = segment.Second();
        if (first.m_x < m_p0.m_x && second.m_x < m_p0.m_x) return true;
        if (first.m_x > m_p1.m_x && second.m_x > m_p1.m_x) return true;
        if (first.m_y < m_p0.m_y && second.m_y < m_p0.m_y) return true;
        if (first.m_y > m_p1.m_y && second.m_y > m_p1.m_y) return true;
        return false;
    }
}

// FUNCTION: GAME 0x00608040
bool SBGeoBoundingBox2D::FUN_00608040(const RHMobileUnk006100e0 &segment) const
{
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    if (!m_flag) return true;
    {
        first = segment;
        second = segment.Second();
        if (first.m_x < m_p0.m_x && second.m_x <= first.m_x) return true;
        if (first.m_x > m_p1.m_x && second.m_x >= first.m_x) return true;
        if (first.m_y < m_p0.m_y && second.m_y <= first.m_y) return true;
        if (first.m_y > m_p1.m_y && second.m_y >= first.m_y) return true;
        return false;
    }
}

// FUNCTION: GAME 0x00608180
bool SBGeoBoundingBox2D::FUN_00608180(const RHMobileUnk006100e0 &segment) const
{
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    if (!m_flag) return true;
    {
        first = segment;
        second = segment.Second();
        if (first.m_x == second.m_x && (first.m_x < m_p0.m_x || first.m_x > m_p1.m_x)) return true;
        if (first.m_y == second.m_y && (first.m_y < m_p0.m_y || first.m_y > m_p1.m_y)) return true;
        return false;
    }
}

// FUNCTION: GAME 0x006082a0
bool SBGeoBoundingBox2D::FUN_006082a0(const void *value) const
{
    const SBGeoBoundingBox2D &other = *static_cast<const SBGeoBoundingBox2D *>(value);
    SBGeoSegment2D segment(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    if (m_flag && other.m_flag) {
        ((SBUIInputFieldBoxCalls *)&segment)->FUN_0060a860(
            SBGeoSegment2D(other.m_p0, other.m_p1).Line());
        bool rejected = FUN_00607f00(segment.Line());
        return rejected;
    }
    return true;
}

// FUNCTION: GAME 0x006083b0
bool SBGeoBoundingBox2D::FUN_006083b0(const SBGeoPoint2D &point) const
{
    if (!m_flag) return false;
    return m_p0.m_x <= point.m_x && m_p1.m_x > point.m_x &&
        m_p0.m_y <= point.m_y && m_p1.m_y > point.m_y;
}

// FUNCTION: GAME 0x006085a0
bool SBGeoBoundingBox2D::FUN_006085a0(const SBGeoPoint2D &point) const
{
    float x = point.m_x;
    float y = point.m_y;
    float left = m_p0.m_x;
    float bottom = m_p0.m_y;
    float right = m_p1.m_x;
    float top = m_p1.m_y;
    if (x == left || x == right)
        return bottom <= y && y <= top;
    if (y == bottom || y == top)
        return left <= x && x <= right;
    return false;
}

// FUNCTION: GAME 0x00608650
bool SBGeoBoundingBox2D::FUN_00608650(const SBGeoSegment2D &segment) const
{
    if (!m_flag) return false;
    if (FUN_00607f00(segment.Line())) return false;
    if (FUN_00608400(segment.First()) || FUN_00608400(segment.Second())) return true;
    return FUN_00608800(RHMobileUnk006100e0(segment));
}

// FUNCTION: GAME 0x00608730
bool SBGeoBoundingBox2D::FUN_00608730(const RHMobileUnk006100e0 &segment) const
{
    if (!m_flag) return false;
    if (FUN_00608040(segment)) return false;
    if (FUN_00608400(segment)) return true;
    return FUN_00608800(RHMobileUnk006100e0((const RHLineSource00610000 &)segment));
}

#include "RHUnk005fc3b0.h"

// FUNCTION: GAME 0x00608800
bool SBGeoBoundingBox2D::FUN_00608800(const RHMobileUnk006100e0 &line) const
{
    SBGeoPoint2D rightBottom;
    SBGeoPoint2D leftTop;
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    SBGeoVector2D direction;
    if (!m_flag)
        return false;
    if (FUN_00608180(line))
        return false;
    else
    {
        first = line;
        second = line.Second();
        direction = second.Unk005fc110(first);
        rightBottom = SBGeoPoint2D(m_p1.m_x, m_p0.m_y);
        leftTop = SBGeoPoint2D(m_p0.m_x, m_p1.m_y);
        float side = ((RHUnk005fc3b0 *)&direction)->FUN_005fc680(
            (const RHUnk005fc3b0 &)m_p0.Unk005fc110(first), 1.0f);
        if (side == 0.0f)
            return true;
        if (side > 0.0f)
            return ((RHUnk005fc3b0 *)&direction)->FUN_005fc680((const RHUnk005fc3b0 &)rightBottom.Unk005fc110(first), 1.0f) <= 0.0f ||
                ((RHUnk005fc3b0 *)&direction)->FUN_005fc680((const RHUnk005fc3b0 &)m_p1.Unk005fc110(first), 1.0f) <= 0.0f ||
                ((RHUnk005fc3b0 *)&direction)->FUN_005fc680((const RHUnk005fc3b0 &)leftTop.Unk005fc110(first), 1.0f) <= 0.0f;
        else
            return ((RHUnk005fc3b0 *)&direction)->FUN_005fc680((const RHUnk005fc3b0 &)rightBottom.Unk005fc110(first), 1.0f) >= 0.0f ||
                ((RHUnk005fc3b0 *)&direction)->FUN_005fc680((const RHUnk005fc3b0 &)m_p1.Unk005fc110(first), 1.0f) >= 0.0f ||
                ((RHUnk005fc3b0 *)&direction)->FUN_005fc680((const RHUnk005fc3b0 &)leftTop.Unk005fc110(first), 1.0f) >= 0.0f;
    }
}

#include "sbgeo_00610600.h"

// FUNCTION: GAME 0x00608c70
bool SBGeoBoundingBox2D::FUN_00608c70(const RHMobileUnk00611360 &line) const
{
    bool intersecting = false;
    if (line.FUN_00610f30() == 0)
        return false;
    if (line.FUN_00610f30() == 1)
        return FUN_00608400(((RHUnkSectorPoints *)&line)->FUN_006112c0(0));
    unsigned long last = line.FUN_00610f30() - 1;
    long index = 0;
    for (; !intersecting && index <= last; ++index)
        intersecting = FUN_00608400(((RHUnkSectorPoints *)&line)->FUN_006112c0(index));
    if (intersecting)
        return true;
    for (index = 0; !intersecting && index < last; ++index)
        intersecting = FUN_00608650(line.FUN_006112d0(index));
    return intersecting;
}

#include "RHElementAreaShape.h"

// FUNCTION: GAME 0x00608d60
bool SBGeoBoundingBox2D::FUN_00608d60(const RHUnkSectorPoints &polygon) const
{
    RHUnkSectorPoints &points = (RHUnkSectorPoints &)polygon;
    if (points.Unk0060ce80() == 0)
        return false;
    if (points.Unk0060ce80() == 1)
        return FUN_00608400(points.Unk0060cef0(0));
    if (FUN_00608c70(RHMobileUnk00611360((const RHMobileUnk00611360 &)polygon)))
        return true;
    if (FUN_00608650(SBGeoSegment2D(
            points.Unk0060cef0(0), points.Unk0060cef0(points.Unk0060ce80() - 1))))
        return true;
    return ((const RHElementAreaShape *)&polygon)->FUN_0060c660(*(const SBGeoPoint2D *)this);
}

void EmitSBGeoBoundingBox2D(SBGeoBoundingBox2D *box, SBFile &file, const SBGeoSegment2D &segment)
{
    box->Serialize(file);
    box->FUN_00607d90();
    box->FUN_00607f00(*(RHMobileUnk006100e0 *)box);
    box->FUN_00608040(*(RHMobileUnk006100e0 *)box);
    box->FUN_00608180(*(RHMobileUnk006100e0 *)box);
    ((RHUnk00608f10 *)box)->FUN_006082a0(box);
    box->FUN_006083b0(*(SBGeoPoint2D *)box);
    box->FUN_006085a0(*(SBGeoPoint2D *)box);
    box->FUN_00608650(segment);
    box->FUN_00608730(*(RHMobileUnk006100e0 *)box);
    box->FUN_00608c70(*(RHMobileUnk00611360 *)box);
    box->FUN_00608d60(*(RHUnkSectorPoints *)box);
}

#include "SBGeoIntersection2D.h"

// FUNCTION: GAME 0x006093f0
RHUnk0060fbf0 SBGeoBoundingBox2D::FUN_006093f0(const RHMobileUnk006100e0 &segment) const
{
    if (FUN_00607f00(segment))
        return RHUnk0060fbf0();
    return FUN_00609440(segment, 0.0, 1.0);
}

// STUB: GAME 0x00609440
RHUnk0060fbf0 SBGeoBoundingBox2D::FUN_00609440(const RHMobileUnk006100e0 &line, double firstLimit, double lastLimit) const
{
    SBGeoPoint2D first;
    SBGeoPoint2D last;
    SBGeoPoint2D clippedFirst;
    SBGeoPoint2D clippedLast;
    float right = m_p1.m_x;
    float left = m_p0.m_x;
    float bottom = m_p0.m_y;
    float top = m_p1.m_y;
    double enter = firstLimit;
    double leave = lastLimit;
    first = line;
    last = line.Second();
    float dx = last.m_x - first.m_x;
    float dy = last.m_y - first.m_y;
    if (dx == 0.0f)
    {
        clippedFirst = first;
        clippedLast = last;
        if ((firstLimit < 0.0 && first.m_y < last.m_y) || first.m_y < bottom)
            clippedFirst.m_y = bottom;
        else if ((firstLimit < 0.0 && first.m_y > last.m_y) || first.m_y > top)
            clippedFirst.m_y = top;
        if ((lastLimit > 1.0 && first.m_y > last.m_y) || last.m_y < bottom)
            clippedLast.m_y = bottom;
        else if ((lastLimit > 1.0 && first.m_y < last.m_y) || last.m_y > top)
            clippedLast.m_y = top;
        return RHUnk0060fbf0(SBGeoSegment2D(clippedFirst, clippedLast).Line());
    }
    if (dy == 0.0f)
    {
        clippedFirst = first;
        clippedLast = last;
        if ((firstLimit < 0.0 && first.m_x < last.m_x) || first.m_x < left)
            clippedFirst.m_x = left;
        else if ((firstLimit < 0.0 && first.m_x > last.m_x) || first.m_x > right)
            clippedFirst.m_x = right;
        if ((lastLimit > 1.0 && first.m_x > last.m_x) || last.m_x < left)
            clippedLast.m_x = left;
        else if ((lastLimit > 1.0 && first.m_x < last.m_x) || last.m_x > right)
            clippedLast.m_x = right;
        return RHUnk0060fbf0(SBGeoSegment2D(clippedFirst, clippedLast).Line());
    }
    bool rejected = false;
    double distance;
    if (dx > 0.0f)
    {
        if (firstLimit < 0.0 || first.m_x < left)
        {
            distance = (left - first.m_x) / dx;
            if (distance > enter) enter = distance;
        }
        if (enter > leave) rejected = true;
        else
        {
            if (lastLimit > 1.0 || last.m_x > right)
            {
                distance = (right - first.m_x) / dx;
                if (distance < leave) leave = distance;
            }
            if (enter > leave) rejected = true;
        }
    }
    else
    {
        if (firstLimit < 0.0 || first.m_x > right)
        {
            distance = (right - first.m_x) / dx;
            if (distance > enter) enter = distance;
        }
        if (enter > leave) rejected = true;
        else
        {
            if (lastLimit > 1.0 || last.m_x < left)
            {
                distance = (left - first.m_x) / dx;
                if (distance < leave) leave = distance;
            }
            if (enter > leave) rejected = true;
        }
    }
    if (dy > 0.0f)
    {
        if (!rejected && (firstLimit < 0.0 || first.m_y < bottom))
        {
            distance = (bottom - first.m_y) / dy;
            if (distance > enter) enter = distance;
        }
        if (enter > leave) rejected = true;
        else
        {
            if (lastLimit > 1.0 || last.m_y > top)
            {
                distance = (top - first.m_y) / dy;
                if (distance < leave) leave = distance;
            }
            if (enter > leave) rejected = true;
        }
    }
    else
    {
        if (!rejected && (firstLimit < 0.0 || first.m_y > top))
        {
            distance = (top - first.m_y) / dy;
            if (distance > enter) enter = distance;
        }
        if (enter > leave) rejected = true;
        else
        {
            if (lastLimit > 1.0 || last.m_y < bottom)
            {
                distance = (bottom - first.m_y) / dy;
                if (distance < leave) leave = distance;
            }
            if (enter > leave) rejected = true;
        }
    }
    if (rejected)
        return RHUnk0060fbf0();
    clippedFirst.m_x = dx * enter + first.m_x;
    clippedFirst.m_y = dy * enter + first.m_y;
    clippedLast.m_x = dx * leave + first.m_x;
    clippedLast.m_y = dy * leave + first.m_y;
        return RHUnk0060fbf0(SBGeoSegment2D(clippedFirst, clippedLast).Line());
}

#include "RHUnk0060bd40.h"
#include "SBList.h"
#include <float.h>
#include <string.h>

DECOMP_SIZE_ASSERT(SBList<unsigned char>, 0x24)
DECOMP_STATIC_ASSERT(offsetof(SBList<unsigned char>, m_current) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(SBList<unsigned char>, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(SBList<unsigned char>, m_index) == 0x14)

template<> inline void SBList<unsigned char>::GoTo(int wanted)
{
    int count = size();
    int from = m_dirty ? 0 : m_index;
    if (m_dirty || (wanted < from && wanted < (from + 1) / 2))
    {
        if (wanted <= (count + 1) / 2)
        {
            m_current = begin();
            from = 0;
        }
        else
        {
            m_current = end();
            from = count;
        }
    }
    else if (wanted > from && wanted >= (from + count) / 2)
    {
        m_current = end();
        from = count;
    }
    std::advance(m_current, wanted - from);
    m_dirty = false;
    m_index = wanted;
}

// STUB: GAME 0x00609aa0
void SBGeoBoundingBox2D::ClipAttached(const RHUnk0060bd40 &input, RHUnk0060bd40 &output) const
{
    SBGeoPoint2D previous;
    SBGeoPoint2D current;
    SBList<unsigned char> flags;
    const float left = m_p0.m_x, right = m_p1.m_x, bottom = m_p0.m_y, top = m_p1.m_y;
    unsigned long last = input.FUN_0060c250() - 1;
    output.FUN_0060c280();
    if (!input.FUN_0060c250())
        return;
    previous = input.FUN_0060c2b0(last);
    for (unsigned long i = 0; i <= last; ++i)
    {
        current = input.FUN_0060c2b0(i);
        float dx = current.m_x - previous.m_x, dy = current.m_y - previous.m_y;
        float xin, xout, yin, yout;
        if (dx > 0.0f || (dx == 0.0f && previous.m_x > right))
        {
            xin = left;
            xout = right;
        }
        else
        {
            xin = right;
            xout = left;
        }
        if (dy > 0.0f || (dy == 0.0f && previous.m_y > top))
        {
            yin = bottom;
            yout = top;
        }
        else
        {
            yin = top;
            yout = bottom;
        }
        double txout, tyout;
        if (dx != 0.0f)
            txout = (xout - previous.m_x) / dx;
        else
            txout = previous.m_x < left || previous.m_x > right ? -FLT_MAX : FLT_MAX;
        if (dy != 0.0f)
            tyout = (yout - previous.m_y) / dy;
        else
            tyout = previous.m_y < bottom || previous.m_y > top ? -FLT_MAX : FLT_MAX;
        double firstOut, lastOut;
        if (txout < tyout)
        {
            firstOut = txout;
            lastOut = tyout;
        }
        else
        {
            firstOut = tyout;
            lastOut = txout;
        }
        if (lastOut > 0.0)
        {
            double txin = dx != 0.0f ? (xin - previous.m_x) / dx : -FLT_MAX;
            double tyin = dy != 0.0f ? (yin - previous.m_y) / dy : -FLT_MAX;
            double enter = txin < tyin ? tyin : txin;
            if (firstOut < enter)
            {
                if (firstOut > 0.0 && firstOut <= 1.0)
                {
                    if (txin < tyin)
                        output.FUN_0060c260(SBGeoPoint2D(xout, yin));
                    else
                        output.FUN_0060c260(SBGeoPoint2D(xin, yout));
                }
            }
            else if (firstOut > 0.0 && enter <= 1.0)
            {
                if (enter > 0.0)
                {
                    if (txin > tyin)
                        output.FUN_0060c260(SBGeoPoint2D(xin, previous.m_y + txin * dy));
                    else
                        output.FUN_0060c260(SBGeoPoint2D(previous.m_x + tyin * dx, yin));
                }
                if (firstOut < 1.0)
                {
                    if (txout < tyout)
                        output.FUN_0060c260(SBGeoPoint2D(xout, previous.m_y + txout * dy));
                    else
                        output.FUN_0060c260(SBGeoPoint2D(previous.m_x + tyout * dx, yout));
                }
                else
                    output.FUN_0060c260(current);
            }
            if (lastOut > 0.0 && lastOut <= 1.0)
                output.FUN_0060c260(SBGeoPoint2D(xout, yout));
        }
        previous = current;
    }
    unsigned long count = output.FUN_0060c250();
    if (count < 3)
    {
        output.FUN_0060c280();
        return;
    }
    for (unsigned long j = 0; j < count; ++j)
    {
        current = output.FUN_0060c2b0(j);
        unsigned char flag;
        if (current.m_x == left)
            flag = current.m_y == bottom ? 0x19 : current.m_y == top ? 0x1c : 8;
        else if (current.m_x == right)
            flag = current.m_y == bottom ? 0x13 : current.m_y == top ? 0x16 : 2;
        else
            flag = current.m_y == bottom ? 1 : current.m_y == top ? 4 : 0;
        flags.push_back(flag);
        flags.m_dirty = true;
    }
    unsigned long prev = count - 1, index = 0, next = 1;
    while (index < count)
    {
        if (count < 3)
        {
            output.FUN_0060c280();
            return;
        }
        flags.GoTo(index);
        unsigned char atFlag = *flags.m_current;
        flags.GoTo(next);
        unsigned char nextFlag = *flags.m_current;
        flags.GoTo(prev);
        unsigned char prevFlag = *flags.m_current;
        bool sameSide = (prevFlag & atFlag & 15) && (atFlag & nextFlag & 15) &&
                        (prevFlag & nextFlag & 15);
        if ((atFlag & 16) && (atFlag == nextFlag || sameSide))
        {
            flags.GoTo(index);
            flags.erase(flags.m_current);
            flags.m_dirty = true;
            output.FUN_0060c290(index);
            --count;
            index = 0;
            prev = count - 1;
            next = 1;
        }
        else
        {
            prev = index++;
            if (++next >= count)
                next -= count;
        }
    }
}
