#ifndef RHFASTFINDCELL_H
#define RHFASTFINDCELL_H

class RHSector;

struct RHFastFindCell
{
    unsigned short m_localPointCount;
    void **m_localPoints;
    unsigned short m_lineCount;
    void **m_lines;
    unsigned short m_extraCount;
    RHSector **m_extraValues;
    unsigned short m_obstacleCount;
    void **m_obstacles;
    unsigned short m_pointCount;
    void **m_points;
};

#endif
