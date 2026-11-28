#ifndef RHHUMANSEQUENCEELEMENT_H
#define RHHUMANSEQUENCEELEMENT_H

class RHElement;
class SBFile;

class RHSequenceElement
{
public:
    virtual void Unk0();
    virtual RHSequenceElement *Unk1();
    virtual bool Serialize(SBFile &file, bool pointers);
    virtual void FUN_00585970(void *value, bool flag);
    bool FUN_00584ef0(SBFile &file, bool pointers);
    int Unk00587160(int argument);
    char m_04[0x0c];
    int m_10;
    unsigned short m_14;
    char m_16[2];
    char m_18[0x24];
    int m_3c;
    int m_40;
    int m_44;
    RHElement *m_48;
    RHSequenceElement *m_4c;
    RHSequenceElement *m_50;
    class RHSequence *m_54;
    int m_58;
    int m_5c;
    char m_60;
    char m_61[3];
};

#endif
