#ifndef RHHUMANLISTCORE_H
#define RHHUMANLISTCORE_H

#include "Decomp.h"
#include "RHScriptListCore.h"

class RHUnkIter;

struct RHHumanListStorage : RHUnk0046eb30
{
    RHScriptIter begin();
    RHScriptIter end();
    void Clear();
    void Insert(void *const &value);
    void InsertRepeated(RHUnkIter position, unsigned amount, void *const &value);
    void Resize(unsigned wanted, void *value);
};

struct RHHumanList : RHHumanListStorage
{
    ~RHHumanList();
    void GoTo(int wanted);
    void *&At(int wanted)
    {
        GoTo(wanted);
        return cursor->data;
    }
    void *&GetHuman(int wanted)
    {
        int size = count;
        if (valid)
        {
            if (wanted <= (size + 1) / 2)
            {
                cursor = head->next;
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted, category);
            }
            else
            {
                cursor = head;
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - size, category);
            }
            valid = false;
            index = wanted;
        }
        else
        {
            int previous = index;
            if (wanted != previous)
            {
                if (wanted < previous)
                {
                    if (wanted < (previous + 1) / 2)
                    {
                        cursor = FUN_0046eb80().node;
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - previous, category);
                    }
                }
                else if (wanted < (previous + size) / 2)
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - previous, category);
                }
                else
                {
                    cursor = head;
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - size, category);
                }
                index = wanted;
            }
        }
        return cursor->data;
    }
};

struct RHHumanListStd
{
    int allocator;
    RHScriptNode *head;
    int count;
    RHScriptIter erase(RHScriptIter position);
    void Resize(unsigned wanted, void *value);
    ~RHHumanListStd();
};

#endif
