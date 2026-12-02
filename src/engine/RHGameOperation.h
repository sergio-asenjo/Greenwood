#ifndef RHGAMEOPERATION_H
#define RHGAMEOPERATION_H

#include "SBGeoPoint2D.h"

class RHSaveGame;

struct RHGameOperation
{
    RHGameOperation() { ((SBGeoPoint2D *)this)->SBGeoPoint2D::SBGeoPoint2D(); }
    int m_choice;
    RHSaveGame *m_save;
};

#endif
