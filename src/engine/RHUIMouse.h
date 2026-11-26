#ifndef RH_UI_MOUSE_H
#define RH_UI_MOUSE_H

#include "SBInputMouseState.h"
#include "SBUIFrameStorage.h"
#include "SBGeoBoundingBox2DCore.h"

class SBDrawManager;

class SBUIMouseFrameArray : public std::vector<RHUnk00627cc0>
{
public:
    SBUIMouseFrameArray() : m_dirty(true) {}
    ~SBUIMouseFrameArray() { clear(); }
    RHUnk00627cc0 *m_cursor;
    bool m_dirty;
    bool m_cursorValid;
    int m_index;
    RHUnk00627cc0 m_current;
};

class __declspec(novtable) SBUIMouseStorage
{
public:
    SBUIMouseStorage() {}
    ~SBUIMouseStorage() {}
    virtual void *FUN_00627ae0(unsigned flags) = 0;
    unsigned short m_04;
    unsigned short m_06;
    unsigned short m_08;
    unsigned short m_0a;
    SBUIMouseFrameArray m_frames;
};

// VTABLE: GAME 0x0067ae78
class RHUnk006279d0 : public SBUIMouseStorage
{
public:
    RHUnk006279d0();
    ~RHUnk006279d0();
    virtual void *FUN_00627ae0(unsigned flags);
    bool FUN_00627ee0(unsigned long surface);
    bool FUN_00627c90(const SBGeoPoint2D &first, const SBGeoVector2D &second);
    bool FUN_00627fb0();
    bool InputLoop(const SBInputMouseState &state);
    void FUN_00628500();
    SBGeoPoint2D m_position;
    SBGeoVector2D m_delta;
    SBGeoBoundingBox2D m_bounds;
    unsigned short m_events;
    unsigned short m_a6;
    SBDrawManager *m_draw;
    unsigned long m_display;
    SBInputMouseState m_state;
    unsigned short m_ba;
    unsigned short m_bc;
    unsigned short m_be;
    unsigned short m_c0;
    unsigned short m_c2;
    unsigned short m_c4;
};

#endif
