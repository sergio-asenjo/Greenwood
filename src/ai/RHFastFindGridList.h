#ifndef RHFASTFINDGRIDLIST_H
#define RHFASTFINDGRIDLIST_H

#include "RHSpriteListStorage.h"

class RHFastFindGridList : public RHSpriteListRoot
{
public:
    RHFastFindGridList() : RHSpriteListRoot(char()), m_changed(true) {}
    void *m_current;
    bool m_changed;
    char m_11[3];
    int m_index;
    bool m_searching;
    char m_19[3];
    int m_found;
    void *m_value;
};

#endif
