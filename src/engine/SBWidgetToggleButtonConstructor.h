#ifndef SBWIDGETTOGGLEBUTTONCONSTRUCTOR_H
#define SBWIDGETTOGGLEBUTTONCONSTRUCTOR_H

#include "RHGameWidgetLifetime.h"

template<class Renderer> inline SBWidgetToggleButton<Renderer>::SBWidgetToggleButton()
{
    m_state = 6;
    m_selected = 0;
}

#endif
