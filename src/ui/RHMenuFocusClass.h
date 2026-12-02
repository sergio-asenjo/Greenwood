#ifndef RHMENUFOCUSCLASS_H
#define RHMENUFOCUSCLASS_H

#include "Decomp.h"
#include <string>
#include "RHMenuWindowClass.h"
#include "RHFocusManager.h"

// VTABLE: GAME 0x00679a80
class RHMenuWindowFocus : public RHMenuWindow
{
public:
    RHMenuWindowFocus(RHMenuWindow *parent, void *screen, int orientation, bool wrap);
    RHMenuWindowFocus(RHMenuWindow *parent, void *screen, long resource, int orientation, bool wrap);
    ~RHMenuWindowFocus();
    virtual void *FUN_0061a6e0(const void *input);
    virtual void FUN_0061a3a0();

    RHFocusManager m_focus;
    SBGeoPoint2D m_138;
};

#include "RHPortraitButton.h"

#endif
