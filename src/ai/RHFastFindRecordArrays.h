#ifndef RH_FAST_FIND_RECORD_ARRAYS_H
#define RH_FAST_FIND_RECORD_ARRAYS_H

#include "RHUnkMaskObstacleTable.h"
#include "RHFastFindCellRecords.h"

// TEMPLATE: GAME 0x004fdf40
// ??1?$vector@VRHUnk004fda20@@V?$allocator@VRHUnk004fda20@@@std@@@std@@QAE@XZ

template<> class SBArray<RHUnk004fd7f0> : public std::vector<RHUnk004fd7f0>
{
public:
    SBArray() : std::vector<RHUnk004fd7f0>(std::allocator<RHUnk004fd7f0>()), m_changed(true) {}
    ~SBArray() { FUN_004feec0(); }
    RHUnk004fd7f0 *const &First() const { return _First; }
    RHUnk004fd7f0 *&Last() { return _Last; }
    int FUN_004fe220();
    void FUN_004fe250(RHUnk004fd7f0 *first, RHUnk004fd7f0 *last);
    void Resize(unsigned count, const RHUnk004fd7f0 &value);
    void Resize(unsigned count)
    {
        Resize(count, RHUnk004fd7f0());
        m_changed = true;
    }
    void FUN_004feec0();
    static void FUN_004fe480(RHUnk004fd7f0 *first, RHUnk004fd7f0 *last,
        const RHUnk004fd7f0 &value);
    static RHUnk004fd7f0 *FUN_004fe5e0(const RHUnk004fd7f0 *first,
        const RHUnk004fd7f0 *last, RHUnk004fd7f0 *destination);
    RHUnk004fd7f0 *m_search;
    bool m_changed;
    bool m_searching;
    int m_index;
    RHUnk004fd7f0 m_value;

private:
    void Insert(RHUnk004fd7f0 *position, unsigned count, const RHUnk004fd7f0 &value);
    unsigned Size() const { return _First == 0 ? 0 : _Last - _First; }
    RHUnk004fd7f0 *Unk004fe340(const RHUnk004fd7f0 *first, const RHUnk004fd7f0 *last,
        RHUnk004fd7f0 *destination);
    void Unk004fe380(RHUnk004fd7f0 *destination, unsigned int count, const RHUnk004fd7f0 &value);
};

template<> class SBArray<RHUnk004fda20> : public std::vector<RHUnk004fda20>
{
public:
    SBArray() : std::vector<RHUnk004fda20>(std::allocator<RHUnk004fda20>()), m_changed(true) {}
    ~SBArray() { FUN_004fefb0(); }
    RHUnk004fda20 *const &First() const { return _First; }
    RHUnk004fda20 *&Last() { return _Last; }
    RHUnk004fda20 *Unk004fe3b0(const RHUnk004fda20 *first, const RHUnk004fda20 *last,
        RHUnk004fda20 *destination);
    void Unk004fe3f0(RHUnk004fda20 *destination, unsigned int count, const RHUnk004fda20 &value);
    static void FUN_004fe750(RHUnk004fda20 *first, RHUnk004fda20 *last,
        const RHUnk004fda20 &value);
    static RHUnk004fda20 *FUN_004fe880(const RHUnk004fda20 *first,
        const RHUnk004fda20 *last, RHUnk004fda20 *destination);
    int FUN_004fe280();
    void FUN_004fe2b0(RHUnk004fda20 *first, RHUnk004fda20 *last);
    void Resize(unsigned count, const RHUnk004fda20 &value);
    void Resize(unsigned count)
    {
        Resize(count, RHUnk004fda20());
        m_changed = true;
    }
    void Insert(RHUnk004fda20 *position, unsigned count, const RHUnk004fda20 &value);
    void FUN_004fefb0();
    unsigned Size() const { return _First == 0 ? 0 : _Last - _First; }
    RHUnk004fda20 *m_search;
    bool m_changed;
    bool m_searching;
    int m_index;
    RHUnk004fda20 m_value;
};

typedef SBArray<RHUnk004fd7f0> RHUnk004fe200;
typedef SBArray<RHUnk004fda20> RHUnk004fe260;

#endif
