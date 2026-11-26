#include "SBFrameWnd.h"
#include <list>
#include <string>
#include <stddef.h>

DECOMP_SIZE_ASSERT(SBFrameWnd, 0xa0)
DECOMP_SIZE_ASSERT(RHPortraitRootLifetime, 0xa0)
DECOMP_STATIC_ASSERT(offsetof(RHPortraitRootLifetime, m_flags) == 0x34)
DECOMP_STATIC_ASSERT(offsetof(RHPortraitRootLifetime, m_excluded) == 0x38)
DECOMP_STATIC_ASSERT(offsetof(RHPortraitRootLifetime, m_bounds) == 0x70)
DECOMP_STATIC_ASSERT(offsetof(RHPortraitRootLifetime, m_input) == 0x90)
DECOMP_STATIC_ASSERT(offsetof(RHPortraitRootLifetime, m_title) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHPortraitRootLifetime, m_tooltip) == 0x60)
DECOMP_SIZE_ASSERT(SBFrameWidgetArray, 0x20)
DECOMP_SIZE_ASSERT(std::vector<SBFrameWidgetView *>, 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHPortraitRootLifetime, m_widgets) == 0x4)
DECOMP_STATIC_ASSERT(offsetof(SBFrameWidgetArray, dirty) == 0x14)
DECOMP_SIZE_ASSERT(SBFrameWidgetFindList, 0x24)
DECOMP_SIZE_ASSERT(SBFrameWidgetNode, 0x0c)
DECOMP_STATIC_ASSERT(offsetof(SBFrameWidgetFindList, head) == 0x4)
DECOMP_STATIC_ASSERT(offsetof(SBFrameWidgetFindList, count) == 0x8)
DECOMP_STATIC_ASSERT(offsetof(SBFrameWidgetFindList, dirty) == 0x10)

inline SBFrameWidgetArray::~SBFrameWidgetArray()
{
    erase(begin(), end());
}

inline SBFrameWidgetFindList::SBFrameWidgetFindList(const std::allocator<SBFrameWidgetView *> &value)
    : allocator(value)
{
    SBFrameWidgetNode *sentinel = (SBFrameWidgetNode *)operator new(sizeof(SBFrameWidgetNode));
    sentinel->next = sentinel;
    sentinel->previous = sentinel;
    head = sentinel;
    count = 0;
    dirty = true;
}

inline SBFrameWidgetFindList::~SBFrameWidgetFindList()
{
    SBFrameWidgetNode *sentinel = head;
    SBFrameWidgetNode *node = sentinel->next;
    while (node != sentinel) {
        SBFrameWidgetNode *erased = node;
        node = node->next;
        erased->previous->next = erased->next;
        erased->next->previous = erased->previous;
        operator delete(erased);
        --count;
    }
    {
        typedef SBFrameWidgetIterator (SBFrameWidgetIterator::*Forward)(int);
        Forward increment = &SBFrameWidgetIterator::operator++;
        SBFrameWidgetNode *end = head;
        SBFrameWidgetNode *cursor = end->next;
        while (cursor != end) {
            SBFrameWidgetNode *value = cursor;
            cursor = cursor->next;
            SBFrameWidgetIterator position(value);
            SBFrameWidgetNode *node = (position.*increment)(0).node;
            node->previous->next = node->next;
            node->next->previous = node->previous;
            operator delete(node);
            --count;
        }
    }
    operator delete(head);
    head = 0;
    count = 0;
}

class RHMapResources;
extern RHMapResources *g_unk0x006c1840;

// FUNCTION: GAME 0x00619fa0
RHPortraitRootLifetime::RHPortraitRootLifetime()
    : m_draw(0)
{
    m_enabled = true;
    m_tooltipEnabled = false;
    m_visible = true;
    m_resource = g_unk0x006c1840;
}

// STUB: GAME 0x0061a090
RHPortraitRootLifetime::~RHPortraitRootLifetime()
{
}

// SYNTHETIC: GAME 0x0061a070
// ??_GRHPortraitRootLifetime@@UAEPAXI@Z

// FUNCTION: GAME 0x0061a1e0
bool RHPortraitRootLifetime::FUN_0061a1e0(const std::wstring &title, const RHMapBox &box, unsigned flags)
{
    m_input.widget = this;
    m_input.data = 0;
    m_input.type = 0xb;
    ((RHMobileUnk00607da0 *)&m_bounds)->FUN_00607da0((const RHMobileUnk00607da0 &)box);
    m_flags = flags;
    m_title.assign(title, 0, std::wstring::npos);
    m_visible = true;
    std::list<SBFrameWidgetView *> &excluded = *(std::list<SBFrameWidgetView *> *)&m_excluded;
    excluded.erase(excluded.begin(), excluded.end());
    m_excluded.dirty = true;
    return true;
}

// FUNCTION: GAME 0x0061a350
void RHPortraitRootLifetime::FUN_0061a350(unsigned long display)
{
    m_draw = g_unk0x6c11d0;
    m_display = display;
    SBFrameWidgetView **first = *(SBFrameWidgetView **volatile *)&m_widgets.First();
    unsigned count = first == 0 ? 0 : m_widgets.end() - first;
    for (unsigned index = 0; index < count; ++index)
        m_widgets.begin()[index]->V04(display);
}

// FUNCTION: GAME 0x0061a3a0
void RHPortraitRootLifetime::FUN_0061a3a0()
{
    if (m_enabled) {
        unsigned count = Size();
        for (unsigned index = 0; index < count; ++index) {
            SBFrameWidgetView *widget = m_widgets.begin()[index];
            if (m_excluded.Find(widget, m_excluded.count) == -1)
                widget->V10();
        }
    }
}

// FUNCTION: GAME 0x0061a430
void RHPortraitRootLifetime::FUN_0061a430(SBGeoBoundingBox2D &bounds)
{
    if (m_enabled) {
        unsigned count = Size();
        for (unsigned index = 0; index < count; ++index) {
            SBFrameWidgetView *widget = m_widgets.begin()[index];
            const SBGeoBoundingBox2D &source = *(SBGeoBoundingBox2D *)((char *)widget + 0x30);
            SBGeoBoundingBox2D box(source);
            SBFrameWidgetFindList &excluded = m_excluded;
            SBFrameWidgetNode *head = excluded.head;
            int size = excluded.count;
            excluded.current = widget;
            excluded.cursorValid = true;
            excluded.cursor = SBFrameWidgetIterator(head->next);
            if (excluded.Search(size) == -1 &&
                (box.FUN_006084a0(bounds) ||
                 (unsigned char)((RHUnk00608f10 *)&box)->FUN_00608f10(&bounds))) {
                widget->V10();
                widget->V0c();
            }
        }
    }
}

// FUNCTION: GAME 0x0061a570
void RHPortraitRootLifetime::FUN_0061a570()
{
    if (m_enabled) {
        unsigned count = Size();
        for (unsigned index = 0; index < count; ++index) {
            SBFrameWidgetView *widget = m_widgets.begin()[index];
            SBFrameWidgetFindList &excluded = m_excluded;
            if (excluded.Find(widget) == -1)
                m_widgets.begin()[index]->V0c();
        }
    }
}

// FUNCTION: GAME 0x0061a610
SBFrameEvent *RHPortraitRootLifetime::FUN_0061a610(const void *input)
{
    SBFrameEvent *first = 0;
    SBFrameEvent *last = 0;
    if (!m_enabled)
        return 0;
    unsigned count = Size();
    for (unsigned index = 0; index < count; ++index) {
        SBFrameWidgetView *widget = m_widgets.begin()[index];
        if (m_excluded.Find(widget, m_excluded.count) == -1) {
            SBFrameEvent *event = widget->V14(input);
            if (event != 0) {
                if (last == 0) {
                    first = event;
                    last = event;
                } else {
                    last->next = event;
                    last = event;
                }
            }
        }
    }
    return first;
}

#include <vector>
#include <list>

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVSBFrameWidgetView@@V?$allocator@PAVSBFrameWidgetView@@@std@@@std@@QAEXPAPAVSBFrameWidgetView@@IABQAV3@@Z

inline unsigned SBFrameWidgetArray::CountOf() const
{
    typedef unsigned (std::vector<unsigned long>::*Count)() const;
    Count count = &std::vector<unsigned long>::size;
    return (((const std::vector<unsigned long> *)this)->*count)();
}

inline void SBFrameWidgetArray::Grow(unsigned size)
{
    SBFrameWidgetView *value = 0;
    if (CountOf() < size) {
        SBFrameWidgetView **position = end();
        typedef std::vector<SBFrameWidgetView *> Widgets;
        void (Widgets::*insert)(SBFrameWidgetView **, unsigned, SBFrameWidgetView *const &) = &Widgets::insert;
        (this->*insert)(position, size - CountOf(), value);
    } else if (size < CountOf()) {
        typedef std::vector<int> Values;
        int *(Values::*erase)(int *, int *) = &Values::erase;
        Values &values = *(Values *)this;
        (values.*erase)(values.begin() + size, values.end());
    }
    dirty = true;
}
// FUNCTION: GAME 0x0061a6e0
void *RHPortraitRootLifetime::FUN_0061a6e0(const void *input)
{
    if (m_enabled && m_visible) {
        SBFrameInputEvent *first;
        SBFrameInputEvent *last;
        if (m_bounds.FUN_00608400(*(const SBGeoPoint2D *)input) == true) {
            m_input.next = 0;
            first = &m_input;
            last = first;
        } else {
            first = 0;
            last = 0;
        }
        unsigned count = Size();
        for (unsigned index = 0; index < count; ++index) {
            SBFrameWidgetView *widget = m_widgets.begin()[index];
            if (m_excluded.Find(widget, m_excluded.count) == -1) {
                SBFrameInputEvent *event = widget->V18(input);
                if (event != 0) {
                    if (last == 0) {
                        first = event;
                        last = event;
                    } else
                        last->next = event;
                    while (last->next != 0)
                        last = last->next;
                }
            }
        }
        return first;
    }
    return 0;
}

// FUNCTION: GAME 0x0061a800
bool RHPortraitRootLifetime::FUN_0061a800(void *item)
{
    SBFrameWidgetView *widget = (SBFrameWidgetView *)item;
    SBFrameWidgetArray &widgets = m_widgets;
    unsigned count = widgets.Size();
    widgets.Grow(count + 1);
    SBFrameWidgetView **first = *(SBFrameWidgetView **volatile *)&m_widgets.First();
    first[count] = widget;
    if (m_draw != 0)
        widget->V04(m_display);
    SBGeoVector2D offset(*(SBGeoVector2D *)((char *)widget + 0x30));
    widget->V20(m_bounds.m_p0.Unk005fc190(offset));
    return true;
}

// FUNCTION: GAME 0x0061a920
bool RHPortraitRootLifetime::FUN_0061a920(void *item)
{
    SBFrameWidgetView *widget = (SBFrameWidgetView *)item;
    if (widget != 0) {
        SBFrameWidgetArray &widgets = m_widgets;
        unsigned count = widgets.Size();
        for (unsigned index = 0; index < count; ++index) {
            if (m_widgets.begin()[index] == widget) {
                SBFrameWidgetView *final = m_widgets.begin()[count - 1];
                SBFrameWidgetView *value = 0;
                m_widgets.begin()[index] = final;
                unsigned size = count - 1;
                if (widgets.Size() < size) {
                    typedef std::vector<SBFrameWidgetView *> Widgets;
                    void (Widgets::*insert)(SBFrameWidgetView **, unsigned, SBFrameWidgetView *const &) = &Widgets::insert;
                    (widgets.*insert)(widgets.end(), size - widgets.Size(), value);
                }
                else if (size < widgets.Size()) {
                    std::vector<SBFrameWidgetView *> &all = widgets;
                    all.erase(all.begin() + size, all.end());
                }
                widgets.dirty = true;
                return true;
            }
        }
        return false;
    }
    std::vector<SBFrameWidgetView *> &all = m_widgets;
    all.erase(all.begin(), all.end());
    m_widgets.dirty = true;
    return true;
}

// FUNCTION: GAME 0x0061aa30
bool RHPortraitRootLifetime::FUN_0061aa30(void *item)
{
    SBFrameWidgetView *widget = (SBFrameWidgetView *)item;
    for (unsigned index = 0; index < (unsigned)Size(); ++index) {
        if (m_widgets.begin()[index] == widget && m_excluded.Find(widget, m_excluded.count) == -1) {
            SBFrameWidgetNode *next = m_excluded.head->next;
            SBFrameWidgetNode *previous = next->previous;
            SBFrameWidgetNode *node = (SBFrameWidgetNode *)operator new(sizeof(SBFrameWidgetNode));
            node->next = next != 0 ? next : node;
            node->previous = previous != 0 ? previous : node;
            next->previous = node;
            node->previous->next = node;
            std::_Construct(&node->widget, widget);
            m_excluded.dirty = true;
            ++m_excluded.count;
            return true;
        }
    }
    return false;
}

#include "RHScriptListCore.h"

inline void SBFrameWidgetFindList::Seek(int position)
{
    int size = count;
    if (dirty) {
        if (position <= (size + 1) / 2) {
            SBFrameWidgetIterator &current = cursor;
            current = SBFrameWidgetIterator((SBFrameWidgetNode *)((RHUnk0046eb30 *)this)->FUN_0046eb80().node);
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)current, position, category);
        } else {
            cursor = SBFrameWidgetIterator(head);
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)cursor, position - size, category);
        }
        dirty = false;
    } else {
        int previous = index;
        if (position == previous)
            return;
        if (position < previous) {
            if (position < (previous + 1) / 2) {
                SBFrameWidgetIterator &current = cursor;
                current = SBFrameWidgetIterator((SBFrameWidgetNode *)((RHUnk0046eb30 *)this)->FUN_0046eb80().node);
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)current, position, category);
            } else {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)cursor, position - previous, category);
            }
        } else if (position < (previous + size) / 2) {
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)cursor, position - previous, category);
        } else {
            cursor = SBFrameWidgetIterator(head);
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)cursor, position - size, category);
        }
    }
    index = position;
}

// Parked: the cursor address is hoisted into a register across the search and seek.
// STUB: GAME 0x0061ab10
bool RHPortraitRootLifetime::FUN_0061ab10(void *item)
{
    SBFrameWidgetView *widget = static_cast<SBFrameWidgetView *>(item);
    SBFrameWidgetFindList &excluded = m_excluded;
    int position = excluded.Find(widget, excluded.count);
    if (position != -1) {
        excluded.Seek(position);
        ((RHUnk0046eb30 *)&excluded)->erase(RHScriptIter((RHScriptNode *)excluded.cursor.node));
        excluded.dirty = true;
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x0061ac80
void RHPortraitRootLifetime::FUN_0061ac80(const SBGeoPoint2D &position)
{
    SBGeoVector2D offset = position.Unk005fc110(m_bounds.m_p0);
    SBGeoBoundingBox2D box = m_bounds.FUN_006090d0((const SBGeoVector2D &)offset);
    FUN_0061ad20(box);
}

// FUNCTION: GAME 0x0061ad20
void RHPortraitRootLifetime::FUN_0061ad20(const SBGeoBoundingBox2D &bounds)
{
    SBGeoVector2D offset = bounds.m_p0.Unk005fc110(m_bounds.m_p0);
    for (unsigned index = 0; index < Size(); ++index) {
        SBFrameWidgetView *widget = m_widgets.begin()[index];
        SBGeoBoundingBox2D box(*(SBGeoBoundingBox2D *)((char *)widget + 0x30));
        box.Translate(offset);
        widget->V1c(box);
    }
    ((RHMobileUnk00607da0 *)&m_bounds)->FUN_00607da0((const RHMobileUnk00607da0 &)bounds);
}

void EmitSBFrameWnd(RHPortraitRootLifetime *window)
{
    window->FUN_0061a1e0(*(std::wstring *)0, *(RHMapBox *)0, 0);
    window->FUN_0061a350(0);
    window->FUN_0061a3a0();
    window->FUN_0061a430(window->m_bounds);
    window->FUN_0061a570();
    window->FUN_0061a610(0);
    window->FUN_0061a800(0);
    window->FUN_0061a920(0);
    window->FUN_0061aa30(0);
    window->FUN_0061a6e0(0);
    window->FUN_0061ab10(0);
    window->FUN_0061ac80(window->m_bounds.m_p0);
    window->FUN_0061ad20(window->m_bounds);
}
