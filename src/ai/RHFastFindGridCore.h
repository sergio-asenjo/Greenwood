#ifndef RHFASTFINDGRIDCORE_H
#define RHFASTFINDGRIDCORE_H

#include "Decomp.h"
#include <vector>

class SBFile;
class SBGeoPoint2D;
class SBGeoVector2D;
class SBGeoBoundingBox2D;
class SBGeoSegment2D;
class RHUnk00613e90;
class RHUnk00520ae0;
class RHUnk004fd7f0;
class RHUnk004fda20;
class RHSector;
class RHPathFinder;
template<class T> class SBListUnique;
class RHPatch;
class RHUnk005a3450;
struct RHFastFindLayer;
typedef SBListUnique<RHUnk005a3450 *> RHObstaclePointerList;

#include "RHFastFindPointerArray.h"
template<class T> class RHTransientPointerList;
#include "SBGeoBoundingBox2DCore.h"
#ifndef SBGEO_VECTOR2D_VIEW
#include "SBGeoVector2D.h"
#endif
#include "RHFastFindRecordArrays.h"
#include "RHFastFindGridList.h"

struct RHFastFindSlot
{
    unsigned char m_00[5];
    bool m_occupied;
    unsigned char m_06[2];
};

class RHFastFindGrid
{
public:
    RHFastFindGrid();
    unsigned short LayerCount() const { return m_layerCount; }
    int DefaultMaterial() const { return m_defaultMaterial; }
    virtual ~RHFastFindGrid();
    void Finalize();
    void FUN_004e89d0(SBListUnique<RHSector *> &output, unsigned long cell, unsigned mask);
    void FUN_004e8ae0(SBListUnique<RHSector *> &output, unsigned short layer, const SBGeoBoundingBox2D &box, unsigned long mask);
    short FUN_004e8fc0(const SBGeoPoint2D &point, const SBGeoPoint2D &origin, short layer, void *&sector);
    void FUN_004eb830(SBFile &file);
    bool FUN_004f5750(SBGeoBoundingBox2D &box, unsigned short sector);
    bool FUN_004f5890(SBGeoBoundingBox2D &box, unsigned short sector);
    bool FUN_004f9260(const SBGeoPoint2D &first, const SBGeoPoint2D &last, unsigned short layer);
    bool FUN_004e9570(const SBGeoPoint2D &point, unsigned short layer);
    void FUN_004ec240(class RHFastFindUniqueList &, unsigned short, const SBGeoBoundingBox2D &, unsigned long);
    void FUN_004ec450(class RHFastFindUniqueList &, unsigned long, unsigned long);
    void FUN_004ec560(class RHFastFindUniqueList &, unsigned short, const SBGeoBoundingBox2D &, unsigned long);
    void FUN_004ec700(class RHFastFindUniqueList &, unsigned short, const SBGeoSegment2D &, unsigned long);
    bool FUN_004ecb50(class RHFastFindUniqueList &, unsigned short, const SBGeoBoundingBox2D &, unsigned long);
    bool FUN_004ecc60(class RHFastFindUniqueList &, class RHFastFindUniqueList &, class RHFastFindUniqueList &, unsigned short, const SBGeoBoundingBox2D &);
    void FUN_004ecf60(class RHFastFindUniqueList &, unsigned long, unsigned long);
    void FUN_004ed070(class RHFastFindUniqueList &, unsigned short, const SBGeoBoundingBox2D &, unsigned long);
    void FUN_004ed370(class RHFastFindUniqueList &, unsigned short, const SBGeoSegment2D &, unsigned long);
    void FUN_004ed9b0(SBFile &);
    void FUN_004eda80(RHMask *value, unsigned short layer, bool mode);
    void FUN_004edcf0(class RHFastFindUniqueList &output, unsigned long cell, unsigned long mask);
    void FUN_004ede00(class RHFastFindUniqueList &output, unsigned short layer, const SBGeoBoundingBox2D &box, void *point);
    void FUN_004ee120(class RHFastFindUniqueList &output, unsigned short layer, const SBGeoBoundingBox2D &box, void *point, undefined4 mode);
    void FUN_004ee470(class RHFastFindUniqueList &output, unsigned short layer, const SBGeoBoundingBox2D &box);
    void FUN_004ee770(RHObstaclePointerList &output, unsigned long cell, unsigned long mask);
    void FUN_004ee880(RHObstaclePointerList &output, unsigned short layer, const SBGeoBoundingBox2D &box, unsigned long mask);
    void FUN_004eea50(RHObstaclePointerList &output, unsigned short layer, const SBGeoSegment2D &segment, unsigned long mask);
    void FUN_004eec20(RHObstaclePointerList &output, unsigned short layer, const SBGeoBoundingBox2D &box, unsigned long mask);
    void FUN_004eef30(RHObstaclePointerList &output, unsigned short layer, const SBGeoSegment2D &segment, unsigned long mask);
    void FUN_004efd10(RHPatch *patch, unsigned short layer, bool mode);
    bool FUN_004efe40(const RHUnk00613e90 &first, const RHUnk00613e90 &second, float &slope, float &intercept);
    bool FUN_004eff80(const RHUnk00613e90 &first, const RHUnk00613e90 &second, unsigned long mask);
    bool FUN_004f0230(const RHUnk00613e90 &first, const RHUnk00613e90 &second, RHObstaclePointerList &found, char mode, char bypassCache);
    bool FUN_004f3130(const RHUnk00613e90 &point, float height, RHUnk00613e90 &result, void *&blocker, unsigned long mask);
    bool FUN_004f2d10(const RHUnk00613e90 &point, float height, RHUnk00613e90 &result, void *&blocker, unsigned long mask);
    bool FindAutorizedPositionStraight(SBGeoBoundingBox2D &box, const SBGeoPoint2D &point, unsigned short layer);
    bool FUN_004f5e50(SBGeoBoundingBox2D &box, const SBGeoPoint2D &point, unsigned short layer);
    bool Unk004f9170(const SBGeoPoint2D &a, const SBGeoPoint2D &b, unsigned short layer, const void *radius);
    bool IsReachableThick(const SBGeoPoint2D &origin, const SBGeoPoint2D &destination,
        unsigned short layer, const SBGeoVector2D &extent);
    bool FUN_004f7ec0(const SBGeoPoint2D &origin, const SBGeoPoint2D &destination,
        unsigned short layer, const SBGeoVector2D &extent);
    class RHFastFindPathGate *FUN_004f9d60(class RHElementActor *, const SBGeoPoint2D &, void *, unsigned short, const SBGeoPoint2D &, void *, unsigned, int);
    bool FUN_004fa080(class RHFastFindUniqueList &, class RHElementActor *, const SBGeoPoint2D &, void *, unsigned short, class RHFastFindPathGate *, int);
    class RHFastFindPathGate *FUN_004fa340(class RHElementActor *, const SBGeoPoint2D &, void *, unsigned short, class RHFastFindPathGate *, int);
    void FUN_004fa660();
    void FUN_004fa6f0(void *);
    void InitializeLiftsFromProtoStream(SBFile &file);
    void InitializeBuildingsFromProtoStream(SBFile &file);
    void InitializeMotionObstaclesFromProtoStream(SBFile &file, RHPathFinder *pathFinder);
    void DeleteStaticRepulsivePoint(unsigned long id);
    void InitializeSightObstaclesFromProtoStream(SBFile &file);
    bool Serialize(SBFile &file);
    void InitializeTacticalInfosFromMissionStream(SBFile &file);
    void InitializeReinforcementPointsFromMissionStream(SBFile &file);
    void InitializeJumpStuffFromProtoStream(SBFile &file);
    void InitializeScriptStuffFromMissionStream(SBFile &file);
    void InitializeMaskFromProtoStream(SBFile &file);
    void Convert2DTo3D(class RHUnk00613e90 &point, const SBGeoPoint2D &position, int type);
    bool IsReachableImpact(const RHUnk00613e90 &from, const RHUnk00613e90 &to, RHUnk00613e90 &impact, RHUnk005a3450 *&obstacle, unsigned long mask);
    bool IsReachableImpactBounce(const RHUnk00613e90 &from, const RHUnk00613e90 &to, RHUnk00613e90 &impact,
                                RHUnk00613e90 &normal, int &impactType, RHUnk005a3450 *&obstacle, unsigned long mask);
    class RHUnk00613e90 PositionToPoint3D(struct RHUnk00571160Position &position);
    void FUN_004faf40(SBFile &file);
    void EmptyAllScriptSectors();
    void FUN_004fc660();
    void ComputeBorderPoint(SBGeoPoint2D *border, SBGeoPoint2D *outside,
                            const SBGeoPoint2D *position, unsigned direction);
    void *GetPatch(void *value);
    void FUN_004fb1d0(SBFile &file);
    void FUN_004fb230(SBFile &file);
    void FUN_004e8bd0(RHSector *sector, unsigned short layer, bool mode);
    void FUN_004fad80(void *gate);
    void FUN_004ebfe0(RHFastFindAddress point, unsigned short layer, bool mode);
    __forceinline void FUN_004ebfe0(void *point, unsigned short layer, bool mode)
    {
        FUN_004ebfe0(reinterpret_cast<RHFastFindAddress>(point), layer, mode);
    }
    void FUN_004e99e0(void *sector, unsigned short layer, bool mode);
    void FUN_004e9d00(unsigned char enabled, unsigned short layer, void *sector);
    void CreateStaticRepulsivePoints(RHSector &sector, unsigned short layer, bool mode);
    void FUN_004ed690(RHFastFindLine *line, unsigned short layer, bool mode);
    __forceinline void FUN_004ed690(void *line, unsigned short layer, bool mode)
    {
        FUN_004ed690(static_cast<RHFastFindLine *>(line), layer, mode);
    }
    void FUN_004ef8e0(RHFastFindPointerValue<RHUnk005a3450> area, unsigned short layer, bool mode);
    __forceinline void FUN_004ef8e0(RHUnk005a3450 *area, unsigned short layer, bool mode)
    {
        RHFastFindPointerValue<RHUnk005a3450> value = { reinterpret_cast<RHFastFindAddress>(area) };
        FUN_004ef8e0(value, layer, mode);
    }
    bool Unk004efbb0(SBFile &file, RHPatch **value);
    bool SerializeLinePointer(SBFile &file, void *&value);
    void Emit(SBFile &file, void *&value);

    // VTABLE: GAME 0x00678b4c
    RHFastFindSlot m_slots[0x7d0];
    SBGeoBoundingBox2D m_box;
    unsigned short m_width;
    unsigned short m_height;
    unsigned short Width() const { return m_width; }
    unsigned short Height() const { return m_height; }
    unsigned short m_layerCount;
    char m_3e9e[2];
    RHUnk004fe200 m_layerRecords;
    RHUnk004fe260 m_cellRecordArray;
    RHFastFindLayer *m_layers;
    struct RHFastFindCell *m_cells;
    RHFastFindPointerArray m_projectionAreas;
    SBArray<RHSector *> m_sectors;
    RHFastFindPointerArray m_gates;
    SBArray<RHPatch *> m_patches;
    RHFastFindPointerArray m_40c0;
    RHFastFindPointerArray m_40e0;
    RHFastFindPointerArray m_4100;
    RHFastFindPointerArray m_materials;
    RHFastFindPointerArray m_4140;
    SBArray<SBGeoVector2D> m_4160;
    RHSector *m_4184;
    RHSector *MissionSector(unsigned short index) const
    {
        return index == 0xffff ? m_4184 : m_sectors[index];
    }
    RHUnk005a3450 *MissionObstacle(unsigned short index) const
    {
        if (index == 0xffff)
            return 0;
        return (RHUnk005a3450 *)m_4140[index];
    }
    int m_defaultMaterial;
    RHFastFindGridList m_list;
    char m_41b0[4];
    std::vector<RHUnk00520ae0> m_repulsivePoints;
    std::vector<unsigned short> m_repulsiveLayers;
};

#endif
