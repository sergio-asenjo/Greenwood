#include "SBThreadedInput.h"
#include <stdlib.h>
#include "RHUnk005fc3b0.h"
#include <new>
#include <memory>
#include <list>
#include <iterator>
#include "SBResourceManager.h"
#include "RHScriptListCore.h"
#include "SBDrawManagerCore.h"
#include "SBDrawViewport.h"
#include "SBInput.h"
#include "RHSpriteListStorage.h"
#include "RHPathCore.h"

DECOMP_SIZE_ASSERT(SBThreadedInput, 0x64)

// GLOBAL: GAME 0x006c1230
static CRITICAL_SECTION g_inputCriticalSection[1];

// GLOBAL: GAME 0x006c12e0
bool g_instantRefresh;

extern short g_lastXMove;

// GLOBAL: GAME 0x006c12c0
static bool g_validSaveBuffer;

// GLOBAL: GAME 0x006c1330
static void *g_inputEvents[2];

#define g_mouseEvent g_inputEvents[0]
#define g_keyboardEvent g_inputEvents[1]

// GLOBAL: GAME 0x006c12b8
static SBDrawManager *g_inputDrawManager;

struct SBThreadedInputElement
{
    bool m_keyboard;
    unsigned long m_offset;
    unsigned long m_data;
    unsigned long m_0c;
    unsigned long m_10;
};

struct SBInputNode
{
    SBInputNode *m_next;
    SBInputNode *m_previous;
    SBThreadedInputElement m_value;
};

#define g_inputList (*(RHUnk0046eb30 *)&SBThreadedInput::mlistInput)
#define g_mouseDisplace SBThreadedInput::mvectorDisplace
#define g_inputClipping SBThreadedInput::mboxClipping
#define g_inputHead (*(SBInputNode **)&g_inputList.head)
#define g_inputCount (*(unsigned long *)&g_inputList.count)
#define g_inputCurrent (*(SBInputNode **)&g_inputList.cursor)
#define g_inputChanged g_inputList.valid
#define g_inputIndex g_inputList.index

// GLOBAL: GAME 0x006c1260
RHUnk00564020 SBThreadedInput::mlistInput;
// GLOBAL: GAME 0x006c1300
SBGeoPoint2D SBThreadedInput::mpointPosition;
// GLOBAL: GAME 0x006c1298
SBGeoVector2D SBThreadedInput::mvectorHotSpot;

struct RHUnk005c9010Iterator;
void FUN_005c9010(RHUnk005c9010Iterator &, int, std::bidirectional_iterator_tag);

static inline void AdvanceInputFrom(std::list<SBThreadedInputElement>::iterator &current, int distance,
    std::bidirectional_iterator_tag category)
{
    FUN_005c9010((RHUnk005c9010Iterator &)current, distance, category);
}

// GLOBAL: GAME 0x006c1220
SBGeoVector2D SBThreadedInput::mvectorDisplace;
// GLOBAL: GAME 0x006c12e8
SBGeoBoundingBox2D SBThreadedInput::mboxClipping;

static inline void RemoveFirstInput()
{
    SBInputNode *node = g_inputHead->m_next;
    node->m_previous->m_next = node->m_next;
    node->m_next->m_previous = node->m_previous;
    operator delete(node);
    --g_inputCount;
    g_inputChanged = true;
}

// GLOBAL: GAME 0x006c11f0
SBGeoBoundingBox2D SBThreadedInput::mboxSaved;
// GLOBAL: GAME 0x006c1328
SBGeoPoint2D SBThreadedInput::mpointScreenPositionSaved;

// SYNTHETIC: GAME 0x005f0550
// $E24

// SYNTHETIC: GAME 0x005f05a0
// $E30

// SYNTHETIC: GAME 0x005f05f0
// $E35

// SYNTHETIC: GAME 0x005f0640
// $E40

// SYNTHETIC: GAME 0x005f0690
// $E46

// SYNTHETIC: GAME 0x005f06e0
// $E51

// SYNTHETIC: GAME 0x005f0730
// $E57

// GLOBAL: GAME 0x006c12c1
bool g_inputAlternate;

// GLOBAL: GAME 0x006c1229
static bool g_inputRandomMotion;

#include "SBInputMouseState.h"
#include "SBInputKeyboardState.h"
#include "SBList.h"

DECOMP_SIZE_ASSERT(SBInputMouseState, 0x0a)
DECOMP_SIZE_ASSERT(SBInputDeviceData, 0x10)

// GLOBAL: GAME 0x006c12ac
bool g_mouseEnabled;

// GLOBAL: GAME 0x006c1338
static SBResourceManager *g_inputResources;

extern unsigned short g_currentCursor;
extern unsigned short g_currentFrame;

// GLOBAL: GAME 0x006c1218
static unsigned long g_frameTime;

// GLOBAL: GAME 0x006c1294
static bool g_selfIncrement;

// GLOBAL: GAME 0x006c12b0
static unsigned long g_renderingSurface;

// GLOBAL: GAME 0x006c125c
static unsigned long g_backgroundEven;

// GLOBAL: GAME 0x006c12fc
static unsigned long g_backgroundOdd;

// GLOBAL: GAME 0x006c12a4
static unsigned long g_unk0x006c12a4;

// GLOBAL: GAME 0x006c130c
static unsigned long g_unk0x006c130c;

// GLOBAL: GAME 0x006c1318
static unsigned long g_unk0x006c1318;

// GLOBAL: GAME 0x006c1310
static unsigned long g_unk0x006c1310;

extern SBDrawManager *g_unk0x6c11d0;

// GLOBAL: GAME 0x006c1204
static bool g_unk0x006c1204;

class RHMapResources;
extern RHMapResources *g_unk0x006c1840;
extern SBThreadedInput *g_unk0x6c1340;
extern unsigned char g_unk0x006c12b6;

// GLOBAL: GAME 0x006c12aa
static unsigned short g_unk0x006c12aa;

// GLOBAL: GAME 0x006c12a8
static unsigned short g_unk0x006c12a8;

// GLOBAL: GAME 0x006c1228
static bool g_unk0x006c1228;

// GLOBAL: GAME 0x006c121c
static unsigned short g_unk0x006c121c;

// GLOBAL: GAME 0x006c11e2
unsigned short g_unk0x006c11e2;

// GLOBAL: GAME 0x006c1314
static unsigned short g_unk0x006c1314;

// GLOBAL: GAME 0x006c11ec
unsigned short g_unk0x006c11ec;

// GLOBAL: GAME 0x006c12a0
static unsigned long g_unk0x006c12a0;

// GLOBAL: GAME 0x006c12ad
static bool g_unk0x006c12ad;

// GLOBAL: GAME 0x006c1320
static SBInputUnk005fb730 *g_unk0x006c1320;

// GLOBAL: GAME 0x006c12c8
CRITICAL_SECTION g_screenCriticalSection[1];

class SBInputListStorage : public std::list<SBThreadedInputElement>
{
public:
    iterator InsertWithCount(iterator position, const SBThreadedInputElement &element);
    static __forceinline _Nodeptr BuyNode(_Nodeptr next, _Nodeptr previous)
    {
        std::allocator<SBThreadedInputElement> allocator;
        _Nodeptr node = (_Nodeptr)allocator._Charalloc(sizeof(_Node));
        _Acc::_Next(node) = next != 0 ? next : node;
        _Acc::_Prev(node) = previous != 0 ? previous : node;
        return node;
    }
    static __forceinline iterator Position(SBInputNode *head)
    {
        return iterator((_Nodeptr)head);
    }
    static __forceinline _Nodeptr Link(iterator position)
    {
        _Nodeptr node = position._Mynode();
        _Acc::_Prev(node) = BuyNode(node, _Acc::_Prev(node));
        node = _Acc::_Prev(node);
        _Acc::_Next(_Acc::_Prev(node)) = node;
        return node;
    }
    static __forceinline iterator Insert(iterator position, const SBThreadedInputElement &element)
    {
        _Nodeptr node = Link(position);
        std::_Construct(&_Acc::_Value(node), element);
        return iterator(node);
    }
};

static inline void InsertInput(const SBThreadedInputElement &element)
{
    SBInputListStorage::Insert(SBInputListStorage::Position(g_inputHead), element);
    ++g_inputCount;
    g_inputChanged = true;
}

// FUNCTION: GAME 0x005f0750
SBThreadedInput::SBThreadedInput()
{
    SBInputUnk005fb730 *input = SBInputUnk005fb730::mpInput;
    SBResourceManager *resources = (SBResourceManager *)g_unk0x006c1840;
    g_unk0x6c1340 = this;
    g_frameTime = 0;
    g_unk0x006c12aa = 0;
    g_unk0x006c12a8 = 0;
    g_unk0x006c12a4 = 0;
    g_unk0x006c1310 = 0;
    g_mouseEnabled = true;
    g_selfIncrement = true;
    g_unk0x006c1228 = false;
    g_unk0x006c12b6 = 0;
    g_inputRandomMotion = false;
    g_unk0x006c121c = 0;
    g_instantRefresh = true;
    g_unk0x006c1204 = false;
    g_unk0x006c11e2 = 50;
    g_unk0x006c1314 = 31;
    g_unk0x006c11ec = 0;
    g_unk0x006c12a0 = 0;
    g_unk0x006c12ad = true;
    g_unk0x006c1320 = input;
    g_inputResources = resources;
    m_10 = 0;
    InitializeCriticalSection(g_screenCriticalSection);
}

// SYNTHETIC: GAME 0x005f0870
// SBThreadedInput::`scalar deleting destructor'

// FUNCTION: GAME 0x005f0890
SBThreadedInput::~SBThreadedInput()
{
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5160(g_unk0x006c12a4);
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5160(g_unk0x006c130c);
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5160(g_unk0x006c1318);
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5160(g_backgroundEven);
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5160(g_backgroundOdd);
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5160(g_unk0x006c1310);
    DeleteCriticalSection(g_screenCriticalSection);
}

// FUNCTION: GAME 0x005f0c20
bool SBThreadedInput::FUN_005f0c20(bool keyboard, SBInputDeviceData &event)
{
    if (g_unk0x006c1204 == true)
        return true;
    if (keyboard == true && event.offset > 255)
        return false;
    SBThreadedInputElement element;
    element.m_keyboard = keyboard;
    element.m_offset = event.offset;
    element.m_data = event.data;
    element.m_0c = event.timestamp;
    element.m_10 = event.sequence;
    EnterCriticalSection(g_inputCriticalSection);
    InsertInput(element);
    LeaveCriticalSection(g_inputCriticalSection);
    return true;
}

// FUNCTION: GAME 0x005f0ce0
unsigned long FUN_005f0ce0()
{
    EnterCriticalSection(g_inputCriticalSection);
    unsigned long count = g_inputCount;
    LeaveCriticalSection(g_inputCriticalSection);
    return count;
}

// FUNCTION: GAME 0x005f0d10
unsigned long SBThreadedInput::GetNumberOfInputsUTS()
{
    return g_inputCount;
}

template<> inline void SBList<SBThreadedInputElement>::GoTo(int index)
{
    long count = size();
    std::bidirectional_iterator_tag category;
    if (m_dirty)
    {
        if (index <= (count + 1) / 2)
            AdvanceInputFrom(SetCurrent(begin()), index, category);
        else
            AdvanceInputFrom(SetCurrent(end()), index - count, category);
        m_dirty = false;
        m_index = index;
    }
    else
    {
        if (index == m_index)
            return;
        if (index < m_index)
        {
            if (index < (m_index + 1) / 2)
                AdvanceInputFrom(SetCurrent(begin()), index, category);
            else
                AdvanceInputFrom(m_current, index - m_index, category);
        }
        else if (index < (m_index + count) / 2)
            std::_Advance(m_current, index - m_index, category);
        else
            std::_Advance(SetCurrent(end()), index - count, category);
        m_index = index;
    }
}

// FUNCTION: GAME 0x005f0d20
bool SBThreadedInput::RetrieveInputUTS(unsigned long input, SBInputMouseState &mouse, SBInputKeyboardState &keyboard)
{
    const SBThreadedInputElement element = ((SBList<SBThreadedInputElement> &)mlistInput).At(input);
    if (element.m_keyboard == true)
    {
        keyboard.m_keys[element.m_offset] = (unsigned char)element.m_data;
        return true;
    }
    if (!g_inputAlternate)
    {
        switch (element.m_offset)
        {
        case 0: mouse.m_x = (short)element.m_data; break;
        case 4: mouse.m_y = (short)element.m_data; break;
        case 8: mouse.m_wheel = (short)element.m_data; break;
        case 12: mouse.m_left = (element.m_data >> 7) & 1; break;
        case 13: mouse.m_right = (element.m_data >> 7) & 1; break;
        case 14: mouse.m_middle = (element.m_data >> 7) & 1; break;
        }
    }
    else
    {
        switch (element.m_offset)
        {
        case 0: g_lastXMove += (short)element.m_data; break;
        case 4: g_lastXMove -= (short)element.m_data; break;
        }
    }
    return true;
}

// FUNCTION: GAME 0x005f0fa0
bool SBThreadedInput::CleanUpInputs()
{
    EnterCriticalSection(g_inputCriticalSection);
    SBInputNode *end = *(SBInputNode *volatile *)&g_inputHead;
    SBInputNode *node = end->m_next;
    while (node != end) {
        SBInputNode *erased = node;
        node = node->m_next;
        erased->m_previous->m_next = erased->m_next;
        erased->m_next->m_previous = erased->m_previous;
        operator delete(erased);
        --g_inputCount;
    }
    g_inputChanged = true;
    LeaveCriticalSection(g_inputCriticalSection);
    return true;
}

int FUN_005fb030(unsigned scanCode, unsigned short *output, int capacity, int mode);

// FUNCTION: GAME 0x005f1000
unsigned short SBThreadedInput::GetChar()
{
    for (;;)
    {
        while (FUN_005f0ce0() == 0)
            g_unk0x006c1320->FUN_005fbfc0();
        EnterCriticalSection(g_inputCriticalSection);
        SBInputNode *node = g_inputHead->m_next;
        SBInputNode *next = node->m_next;
        SBThreadedInputElement element = node->m_value;
        node->m_previous->m_next = next;
        node->m_next->m_previous = node->m_previous;
        operator delete(node);
        --g_inputCount;
        g_inputChanged = true;
        LeaveCriticalSection(g_inputCriticalSection);
        if (element.m_keyboard != true || element.m_data != 0)
            continue;
        unsigned short characters[2];
        unsigned short character = 0;
        if (FUN_005fb030(element.m_offset, characters, 2, 1) > 0)
            character = *(unsigned char *)characters;
        else
        {
            unsigned int navigationCharacter;
            switch (element.m_offset)
            {
            case 200: navigationCharacter = 0x101; break;
            case 208: navigationCharacter = 0x102; break;
            case 205: navigationCharacter = 0x104; break;
            case 203: navigationCharacter = 0x103; break;
            case 211: navigationCharacter = 0x105; break;
            case 210: navigationCharacter = 0x108; break;
            default: goto noNavigationCharacter;
            }
            return navigationCharacter;
        }
noNavigationCharacter:
        if (character != 0)
            return character;
    }
}

// STUB: GAME 0x005f1150
bool FUN_005f1150(SBInputMouseState &mouse, unsigned char *keyboard)
{
    EnterCriticalSection(g_inputCriticalSection);
    if (g_inputCount == 0)
    {
        LeaveCriticalSection(g_inputCriticalSection);
        return false;
    }
    SBThreadedInputElement element = g_inputHead->m_next->m_value;
    g_inputList.erase(RHScriptIter((RHScriptNode *)g_inputHead->m_next));
    g_inputChanged = true;
    LeaveCriticalSection(g_inputCriticalSection);
    if (element.m_keyboard == true)
    {
        if (element.m_offset <= 255)
            keyboard[element.m_offset] = element.m_data;
        return true;
    }
    switch (element.m_offset)
    {
    case 0:
        if (g_inputAlternate)
            return true;
        mouse.m_x = (short)element.m_data;
        EnterCriticalSection(g_inputCriticalSection);
        if ((int)g_inputCount > 0)
        {
            element = g_inputHead->m_next->m_value;
            if (element.m_keyboard == false && element.m_offset == 4)
            {
                mouse.m_y = (short)element.m_data;
                g_inputList.erase(RHScriptIter((RHScriptNode *)g_inputHead->m_next));
                g_inputChanged = true;
            }
        }
        LeaveCriticalSection(g_inputCriticalSection);
        return true;
    case 4:
        if (g_inputAlternate)
            return true;
        mouse.m_y = (short)element.m_data;
        EnterCriticalSection(g_inputCriticalSection);
        if ((int)g_inputCount > 0)
        {
            element = g_inputHead->m_next->m_value;
            if (element.m_keyboard == false && element.m_offset == 0)
            {
                mouse.m_x = (short)element.m_data;
                RemoveFirstInput();
            }
        }
        LeaveCriticalSection(g_inputCriticalSection);
        return true;
    case 8:
        if (!g_inputAlternate)
            mouse.m_wheel = (short)element.m_data;
        return true;
    case 12:
        mouse.m_left = (element.m_data >> 7) & 1;
        return true;
    case 13:
        mouse.m_right = (element.m_data >> 7) & 1;
        return true;
    case 14:
        mouse.m_middle = (element.m_data >> 7) & 1;
    }
    return true;
}

unsigned long __stdcall FUN_005f09e0(void *parameter);

// FUNCTION: GAME 0x005f13c0
void SBThreadedInput::Run()
{
    g_unk0x006c12a4 = g_inputDrawManager->Unk005e4ed0(55, 55, 0, 0);
    g_unk0x006c130c = g_inputDrawManager->Unk005e4ed0(55, 55, 0, 0);
    g_unk0x006c1318 = g_inputDrawManager->Unk005e4ed0(55, 55, 0, 0);
    g_unk0x006c1310 = g_inputDrawManager->Unk005e4ed0(110, 110, 0, 0);
    g_backgroundEven = g_inputDrawManager->Unk005e4ed0(55, 55, 0, 0);
    g_backgroundOdd = g_inputDrawManager->Unk005e4ed0(55, 55, 0, 0);
    InitializeCriticalSection(g_inputCriticalSection);
    m_thread = CreateThread(0, 0, FUN_005f09e0, 0, 0, &m_threadId);
    if (m_thread == 0) {
        m_running = false;
        return;
    }
    m_active = true;
    m_running = true;
}

// FUNCTION: GAME 0x005f1490
bool SBThreadedInput::Create(const SBGeoPoint2D &position, const SBGeoVector2D &hotSpot)
{
    mpointPosition = position;
    mvectorHotSpot = hotSpot;
    return true;
}

// FUNCTION: GAME 0x005f14c0
bool SBThreadedInput::SetCursor(unsigned short cursor, bool selfIncrement)
{
    EnterCriticalSection(g_inputCriticalSection);
    g_selfIncrement = selfIncrement;
    if (g_currentCursor != cursor) {
        g_currentCursor = cursor;
        g_currentFrame = 0;
        g_frameTime = GetTickCount();
        SBGeoVector2D hotSpot((const SBGeoVector2D &)g_inputResources->FUN_00600450(cursor));
        ((RHUnk005fc3b0 *)&g_hotSpot)->FUN_005fc430(hotSpot);
    }
    LeaveCriticalSection(g_inputCriticalSection);
    return true;
}

// FUNCTION: GAME 0x005f1580
bool SBThreadedInput::AttachToDisplay(unsigned long surface)
{
    g_inputDrawManager = g_unk0x6c11d0;
    g_renderingSurface = surface;
    g_inputClipping.FUN_00609050(SBGeoPoint2D(0.0f, 0.0f),
        SBGeoPoint2D((float)g_inputDrawManager->FUN_005e56c0(0), (float)g_inputDrawManager->FUN_005e5750(0)));
    return true;
}

// FUNCTION: GAME 0x005f1650
void SBThreadedInput::ClearBackgroundStack()
{
    ((RHMobileUnk00607da0 *)((char *)this + 0x14))->FUN_00607da0((const RHMobileUnk00607da0 &)SBGeoBoundingBox2D());
    ((RHMobileUnk00607da0 *)((char *)this + 0x28))->FUN_00607da0((const RHMobileUnk00607da0 &)SBGeoBoundingBox2D());
}

static inline float SBThreadedInputBoxHeight(const SBGeoBoundingBox2D &box)
{
    return box.m_p1.m_y - box.m_p0.m_y;
}

// FUNCTION: GAME 0x005f1700
void SBThreadedInput::FUN_005f1700()
{
    SBGeoBoundingBox2D sourceBox;
    SBGeoBoundingBox2D destinationBox;
    unsigned long surface;
    g_inputResources->FUN_00600920(g_currentCursor, g_currentFrame, surface);
    sourceBox.FUN_00609050(SBGeoPoint2D(0.0f, 0.0f),
        SBGeoPoint2D((float)g_inputDrawManager->FUN_005e56c0(surface), (float)g_inputDrawManager->FUN_005e5750(surface)));
    ((RHMobileUnk00607da0 *)&destinationBox)->FUN_00607da0((const RHMobileUnk00607da0 &)sourceBox.FUN_006090d0(
        g_inputPosition.FUN_005fc200(g_hotSpot)));
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e6000(destinationBox, sourceBox);
    ++m_10;
    if ((m_10 & 1) == 0) {
        ((RHMobileUnk00607da0 *)&m_14)->FUN_00607da0((const RHMobileUnk00607da0 &)destinationBox);
        ((RHMobileUnk00607da0 *)&m_3c)->FUN_00607da0((const RHMobileUnk00607da0 &)sourceBox);
        if (m_14.Width() > 0.0f && SBThreadedInputBoxHeight(m_14) > 0.0f)
            ((SBDrawManager *)g_inputDrawManager)->FUN_005e6440(0, &destinationBox, g_backgroundEven, &sourceBox, 0);
    } else {
        ((RHMobileUnk00607da0 *)&m_28)->FUN_00607da0((const RHMobileUnk00607da0 &)destinationBox);
        ((RHMobileUnk00607da0 *)&m_50)->FUN_00607da0((const RHMobileUnk00607da0 &)sourceBox);
        if (m_28.Width() > 0.0f && SBThreadedInputBoxHeight(m_28) > 0.0f)
            ((SBDrawManager *)g_inputDrawManager)->FUN_005e6440(0, &destinationBox, g_backgroundOdd, &sourceBox, 0);
    }
    ((SBDrawManager *)g_inputDrawManager)->BlitAlphaKeying(surface, &sourceBox, 0, &destinationBox, 31, 50, 1);
}

// FUNCTION: GAME 0x005f19c0
void SBThreadedInput::PopMouseBackground(bool wait)
{
    unsigned long flags = wait == true ? 8 : 0;
    if ((*(unsigned long *)((char *)this + 0x10) - 1 & 1) == 0) {
        SBGeoBoundingBox2D &box = *(SBGeoBoundingBox2D *)((char *)this + 0x14);
        if (box.Unk00608f30() && box.m_p1.m_x - box.m_p0.m_x > 0.0f &&
            box.m_p1.m_y - box.m_p0.m_y > 0.0f)
            ((SBDrawManager *)g_inputDrawManager)->FUN_005e6440(g_backgroundEven,
                (SBGeoBoundingBox2D *)((char *)this + 0x3c), 0, &box, flags);
    } else {
        SBGeoBoundingBox2D &box = *(SBGeoBoundingBox2D *)((char *)this + 0x28);
        if (box.Unk00608f30() && box.m_p1.m_x - box.m_p0.m_x > 0.0f &&
            box.m_p1.m_y - box.m_p0.m_y > 0.0f)
            ((SBDrawManager *)g_inputDrawManager)->FUN_005e6440(g_backgroundOdd,
                (SBGeoBoundingBox2D *)((char *)this + 0x50), 0, &box, flags);
    }
}

// FUNCTION: GAME 0x005f1a90
void SBThreadedInput::FUN_005f1a90()
{
    EnterCriticalSection(g_inputCriticalSection);
    if (g_inputRandomMotion == true)
    {
        SBThreadedInputElement element;
        int dx = rand() * 2 / RAND_MAX;
        if (rand() % 2 == 0)
            dx = -dx;
        if (dx)
        {
            element.m_keyboard = false;
            element.m_offset = 0;
            element.m_data = dx;
            SBInputNode *node = (SBInputNode *)SBInputListStorage::Link(SBInputListStorage::Position(g_inputHead));
            RHPathUnk0048f180((RHPathHistory *)&node->m_value, (const RHPathHistory *)&element);
            ++g_inputCount;
            g_inputChanged = true;
            ((SBGeoPoint2D *)&g_inputPosition)->FUN_005fc1e0(SBGeoVector2D((float)dx, 0.0f));
        }
        int dy = rand() * 2 / RAND_MAX;
        if (rand() % 2 == 0)
            dy = -dy;
        if (dy)
        {
            element.m_keyboard = false;
            element.m_offset = 4;
            element.m_data = dy;
            InsertInput(element);
            ((SBGeoPoint2D *)&g_inputPosition)->FUN_005fc1e0(SBGeoVector2D(0.0f, (float)dy));
        }
        CalculatePosition();
    }
    LeaveCriticalSection(g_inputCriticalSection);
}

// FUNCTION: GAME 0x005f2640
void SBThreadedInput::AccumulateColor16(unsigned short &red, unsigned short &green, unsigned short &blue, unsigned short color, unsigned short weight)
{
    red += (color >> 11) * weight;
    green += ((color >> 5) & 0x3e) * weight;
    blue += (color & 0x1f) * weight;
}

// FUNCTION: GAME 0x005f2680
void SBThreadedInput::AccumulateColor15(unsigned short &red, unsigned short &green, unsigned short &blue, unsigned short color, unsigned short weight)
{
    red += ((color >> 10) & 0x1f) * weight;
    green += ((color >> 5) & 0x1f) * weight;
    blue += (color & 0x1f) * weight;
}

// STUB: GAME 0x005f26c0
bool SBThreadedInput::BlitBlur(unsigned long source, const SBGeoBoundingBox2D &sourceBox, unsigned long destination, const SBGeoBoundingBox2D &destinationBox, unsigned long flags, unsigned short *weights)
{
    SBDrawViewport destinationView;
    SBDrawViewport sourceView;
    SBGeoBoundingBox2D destinationInset;
    SBGeoBoundingBox2D sourceInset;
    if (!((SBDrawManager *)g_inputDrawManager)->FUN_005e5a00(source, sourceView, 0))
        return false;
    if (!((SBDrawManager *)g_inputDrawManager)->FUN_005e5a00(destination, destinationView, 0)) {
        ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(sourceView);
        return false;
    }
    destinationInset.SetMin(destinationBox.Min().Unk005fc190(SBGeoVector2D(2.0f, 2.0f)));
    destinationInset.SetMax(destinationBox.Max().Unk005fc190(SBGeoVector2D(-2.0f, -2.0f)));
    sourceInset.SetMin(sourceBox.Min().Unk005fc190(SBGeoVector2D(2.0f, 2.0f)));
    sourceInset.SetMax(sourceBox.Max().Unk005fc190(SBGeoVector2D(-2.0f, -2.0f)));
    unsigned long sourcePitch = sourceView.m_pitch >> 1;
    unsigned short *sourceRow = sourceView.m_pixels + (int)sourceInset.m_p0.m_x + (int)sourceInset.m_p0.m_y * sourcePitch;
    unsigned long destinationPitch = destinationView.m_pitch >> 1;
    unsigned short *destinationRow = destinationView.m_pixels + (int)destinationInset.m_p0.m_x + (int)destinationInset.m_p0.m_y * destinationPitch;
    unsigned short width = (unsigned short)destinationInset.Width();
    unsigned short height = (unsigned short)destinationInset.Height();
    const unsigned short *remaining = weights + 1;
    unsigned short weightSum = weights[0] + remaining[0] + remaining[1] + weights[3] + remaining[3];
    unsigned short red;
    unsigned short green;
    unsigned short blue;
    for (unsigned short row = 0; row < height; ++row) {
        if (width > 0) {
            unsigned short column = 0;
            do {
                red = 0;
                green = 0;
                blue = 0;
                if (destinationView.m_depth == 16) {
                    AccumulateColor16(red, green, blue, sourceRow[column - 2], weights[0]);
                    AccumulateColor16(red, green, blue, sourceRow[column - 1], weights[1]);
                    AccumulateColor16(red, green, blue, sourceRow[column], weights[2]);
                    AccumulateColor16(red, green, blue, sourceRow[column + 1], weights[3]);
                    AccumulateColor16(red, green, blue, sourceRow[column + 2], weights[4]);
                } else {
                    AccumulateColor15(red, green, blue, sourceRow[column - 2], weights[0]);
                    AccumulateColor15(red, green, blue, sourceRow[column - 1], weights[1]);
                    AccumulateColor15(red, green, blue, sourceRow[column], weights[2]);
                    AccumulateColor15(red, green, blue, sourceRow[column + 1], weights[3]);
                    AccumulateColor15(red, green, blue, sourceRow[column + 2], weights[4]);
                }
                unsigned short filteredRed = red / weightSum;
                unsigned short filteredGreen = green / weightSum;
                unsigned short filteredBlue = blue / weightSum;
                if (filteredRed > 31) filteredRed = 31;
                unsigned short packedBlue = 31;
                if (filteredBlue <= 31) packedBlue = filteredBlue;
                if (sourceView.m_depth == 16) {
                    if (filteredGreen > 62) filteredGreen = 62;
                    destinationRow[column] = (((filteredRed << 6) | filteredGreen) << 5) | packedBlue;
                } else {
                    if (filteredGreen > 31) filteredGreen = 31;
                    destinationRow[column] = (((filteredRed << 5) | filteredGreen) << 5) | packedBlue;
                }
            } while (++column < width);
        }
        sourceRow += sourcePitch;
        destinationRow += destinationPitch;
    }
    destinationRow = destinationView.m_pixels + (int)destinationInset.m_p0.m_x + (int)destinationInset.m_p0.m_y * destinationPitch;
    const long offsets[] = { -2 * destinationPitch, -destinationPitch, 0, destinationPitch, 2 * destinationPitch };
    const long *center = offsets + 2;
    for (unsigned short column = 0; column < width; ++column) {
        unsigned short *destinationStart = destinationRow;
        for (unsigned short row = 1; row < height; ++row) {
            red = 0;
            green = 0;
            blue = 0;
            if (destinationView.m_depth == 16) {
                AccumulateColor16(red, green, blue, destinationRow[column + center[-2]], weights[0]);
                AccumulateColor16(red, green, blue, destinationRow[column + center[-1]], weights[1]);
                AccumulateColor16(red, green, blue, destinationRow[column + center[0]], weights[2]);
                AccumulateColor16(red, green, blue, destinationRow[column + center[1]], weights[3]);
                AccumulateColor16(red, green, blue, destinationRow[column + center[2]], weights[4]);
            } else {
                AccumulateColor15(red, green, blue, destinationRow[column + center[-2]], weights[0]);
                AccumulateColor15(red, green, blue, destinationRow[column + center[-1]], weights[1]);
                AccumulateColor15(red, green, blue, destinationRow[column + center[0]], weights[2]);
                AccumulateColor15(red, green, blue, destinationRow[column + center[1]], weights[3]);
                AccumulateColor15(red, green, blue, destinationRow[column + center[2]], weights[4]);
            }
            unsigned short filteredRed = red / weightSum;
            unsigned short filteredGreen = green / weightSum;
            unsigned short filteredBlue = blue / weightSum;
            if (filteredRed > 31) filteredRed = 31;
            unsigned short packedBlue = 31;
            if (filteredBlue <= 31) packedBlue = filteredBlue;
            if (sourceView.m_depth == 16) {
                if (filteredGreen > 62) filteredGreen = 62;
                destinationRow[column] = (((filteredRed << 6) | filteredGreen) << 5) | packedBlue;
            } else {
                if (filteredGreen > 31) filteredGreen = 31;
                destinationRow[column] = (((filteredRed << 5) | filteredGreen) << 5) | packedBlue;
            }
            destinationRow += destinationPitch;
        }
        destinationRow = destinationStart;
    }
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(sourceView);
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(destinationView);
    return true;
}

// FUNCTION: GAME 0x005f3080
bool SBThreadedInput::BlitBlind(unsigned long source, const SBGeoBoundingBox2D &sourceBox, unsigned long destination, const SBGeoBoundingBox2D &destinationBox, unsigned long flags)
{
    SBDrawViewport sourceView;
    SBDrawViewport destinationView;
    unsigned short width = (unsigned short)(destinationBox.m_p1.m_x - destinationBox.m_p0.m_x);
    unsigned short height = (unsigned short)(destinationBox.m_p1.m_y - destinationBox.m_p0.m_y);
    if (!((SBDrawManager *)g_inputDrawManager)->FUN_005e5a00(destination, destinationView, flags))
        return false;
    if (!((SBDrawManager *)g_inputDrawManager)->FUN_005e5a00(source, sourceView, flags)) {
        ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(destinationView);
        return false;
    }
    unsigned long sourcePitch = sourceView.m_pitch >> 1;
    unsigned long destinationPitch = destinationView.m_pitch >> 1;
    float destinationX = destinationBox.m_p0.m_x;
    float destinationY = destinationBox.m_p0.m_y;
    unsigned short *destinationRow = destinationView.m_pixels + (int)destinationX + (int)destinationY * destinationPitch;
    float sourceX = sourceBox.m_p0.m_x;
    float sourceY = sourceBox.m_p0.m_y;
    unsigned short *sourceRow = sourceView.m_pixels + (int)sourceX + (int)sourceY * sourcePitch;
    unsigned short sourceColor;
    unsigned short destinationColor;
    unsigned short red;
    unsigned short green;
    unsigned short blue;
    if (g_inputDrawManager->m_depth == 16) {
        if (height > 0) {
            unsigned long rows = height;
            do {
                {
                    unsigned short *sourcePixel = sourceRow;
                    unsigned short *destinationPixel = destinationRow;
                    for (unsigned short column = 0; column < width; ++column) {
                        sourceColor = *sourcePixel;
                        destinationColor = *destinationPixel;
                        red = sourceColor >> 11;
                        green = (sourceColor >> 5) & 0x3e;
                        blue = sourceColor & 0x1f;
                        if (red > 5 && green > 5 && blue > 5) {
                            red = ((destinationColor >> 11) * red) >> 2;
                            green = (((destinationColor >> 5) & 0x3e) * green) >> 3;
                            blue = ((destinationColor & 0x1f) * blue) >> 2;
                            if (red > 31) red = 31;
                            if (green > 62) green = 62;
                            if (blue > 31) blue = 31;
                            *destinationPixel = (((red << 6) | green) << 5) | blue;
                        } else {
                            *destinationPixel = 0x07c0;
                        }
                        ++sourcePixel;
                        ++destinationPixel;
                    }
                }
                destinationRow += destinationPitch;
                sourceRow += sourcePitch;
            } while (--rows != 0);
        }
    } else {
        if (height > 0) {
            unsigned long rows = height;
            do {
                {
                    unsigned short *sourcePixel = sourceRow;
                    unsigned short *destinationPixel = destinationRow;
                    for (unsigned short column = 0; column < width; ++column) {
                        sourceColor = *sourcePixel;
                        destinationColor = *destinationPixel;
                        red = (sourceColor >> 10) & 0x1f;
                        green = (sourceColor >> 5) & 0x1f;
                        blue = sourceColor & 0x1f;
                        if (red > 5 && green > 5 && blue > 5) {
                            int redProduct = ((destinationColor >> 10) & 0x1f) * red;
                            int greenProduct = ((destinationColor >> 5) & 0x1f) * green;
                            int blueProduct = (destinationColor & 0x1f) * blue;
                            red = redProduct >> 2;
                            green = greenProduct >> 2;
                            blue = blueProduct >> 2;
                            if (red > 31) red = 31;
                            if (green > 31) green = 31;
                            if (blue > 31) blue = 31;
                            *destinationPixel = (((red << 5) | green) << 5) | blue;
                        } else {
                            *destinationPixel = 0x03e0;
                        }
                        ++sourcePixel;
                        ++destinationPixel;
                    }
                }
                destinationRow += destinationPitch;
                sourceRow += sourcePitch;
            } while (--rows != 0);
        }
    }
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(sourceView);
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(destinationView);
    return true;
}

// FUNCTION: GAME 0x005f3450
bool SBThreadedInput::BlitFilterX(unsigned long source, const SBGeoBoundingBox2D &sourceBox, unsigned long destination, const SBGeoBoundingBox2D &destinationBox, unsigned long flags, unsigned short *weights)
{
    SBDrawViewport destinationView;
    SBDrawViewport sourceView;
    SBGeoBoundingBox2D destinationInset;
    SBGeoBoundingBox2D sourceInset;
    if (!((SBDrawManager *)g_inputDrawManager)->FUN_005e5a00(source, sourceView, 0))
        return false;
    if (!((SBDrawManager *)g_inputDrawManager)->FUN_005e5a00(destination, destinationView, 0)) {
        ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(sourceView);
        return false;
    }
    destinationInset.SetMin(destinationBox.Min().Unk005fc190(SBGeoVector2D(2.0f, 0.0f)));
    destinationInset.SetMax(destinationBox.Max().Unk005fc190(SBGeoVector2D(-2.0f, 0.0f)));
    sourceInset.SetMin(sourceBox.Min().Unk005fc190(SBGeoVector2D(2.0f, 0.0f)));
    sourceInset.SetMax(sourceBox.Max().Unk005fc190(SBGeoVector2D(-2.0f, 0.0f)));
    unsigned long sourcePitch = sourceView.m_pitch >> 1;
    unsigned short *sourceRow = sourceView.m_pixels + (int)sourceInset.m_p0.m_x + (int)sourceInset.m_p0.m_y * sourcePitch;
    unsigned long destinationPitch = destinationView.m_pitch >> 1;
    unsigned short *destinationRow = destinationView.m_pixels + (int)destinationInset.m_p0.m_x + (int)destinationInset.m_p0.m_y * destinationPitch;
    unsigned short width = (unsigned short)destinationInset.Width();
    unsigned short height = (unsigned short)destinationInset.Height();
    const unsigned short *remaining = weights + 1;
    unsigned short weightSum = weights[0] + remaining[0] + remaining[1] + weights[3] + remaining[3];
    unsigned short red;
    unsigned short green;
    unsigned short blue;
    for (unsigned short row = 0; row < height; ++row) {
        for (unsigned short column = 0; column < width; ++column) {
            red = 0;
            green = 0;
            blue = 0;
            if (destinationView.m_depth == 16) {
                AccumulateColor16(red, green, blue, sourceRow[column - 2], weights[0]);
                AccumulateColor16(red, green, blue, sourceRow[column - 1], weights[1]);
                AccumulateColor16(red, green, blue, sourceRow[column], weights[2]);
                AccumulateColor16(red, green, blue, sourceRow[column + 1], weights[3]);
                AccumulateColor16(red, green, blue, sourceRow[column + 2], weights[4]);
            } else {
                AccumulateColor15(red, green, blue, sourceRow[column - 2], weights[0]);
                AccumulateColor15(red, green, blue, sourceRow[column - 1], weights[1]);
                AccumulateColor15(red, green, blue, sourceRow[column], weights[2]);
                AccumulateColor15(red, green, blue, sourceRow[column + 1], weights[3]);
                AccumulateColor15(red, green, blue, sourceRow[column + 2], weights[4]);
            }
            unsigned short filteredRed = red / weightSum;
            unsigned short filteredGreen = green / weightSum;
            unsigned short filteredBlue = blue / weightSum;
            if (sourceView.m_depth == 16)
                destinationRow[column] = (((filteredRed << 6) | filteredGreen) << 5) | filteredBlue;
            else
                destinationRow[column] = (((filteredRed << 5) | filteredGreen) << 5) | filteredBlue;
        }
        sourceRow += sourcePitch;
        destinationRow += destinationPitch;
    }
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(sourceView);
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(destinationView);
    return true;
}

// FUNCTION: GAME 0x005f3ad0
bool SBThreadedInput::BlitFilterY(unsigned long source, const SBGeoBoundingBox2D &sourceBox, unsigned long destination, const SBGeoBoundingBox2D &destinationBox, unsigned long flags, unsigned short *weights)
{
    SBDrawViewport destinationView;
    SBDrawViewport sourceView;
    SBGeoBoundingBox2D destinationInset;
    SBGeoBoundingBox2D sourceInset;
    if (!((SBDrawManager *)g_inputDrawManager)->FUN_005e5a00(source, sourceView, 0))
        return false;
    if (!((SBDrawManager *)g_inputDrawManager)->FUN_005e5a00(destination, destinationView, 0)) {
        ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(sourceView);
        return false;
    }
    destinationInset.SetMin(destinationBox.Min().Unk005fc190(SBGeoVector2D(0.0f, 2.0f)));
    destinationInset.SetMax(destinationBox.Max().Unk005fc190(SBGeoVector2D(0.0f, -2.0f)));
    sourceInset.SetMin(sourceBox.Min().Unk005fc190(SBGeoVector2D(0.0f, 2.0f)));
    sourceInset.SetMax(sourceBox.Max().Unk005fc190(SBGeoVector2D(0.0f, -2.0f)));
    unsigned long sourcePitch = sourceView.m_pitch >> 1;
    unsigned short *sourceRow = sourceView.m_pixels + (int)sourceInset.m_p0.m_x + (int)sourceInset.m_p0.m_y * sourcePitch;
    unsigned long destinationPitch = destinationView.m_pitch >> 1;
    unsigned short *destinationRow = destinationView.m_pixels + (int)destinationInset.m_p0.m_x + (int)destinationInset.m_p0.m_y * destinationPitch;
    unsigned short width = (unsigned short)destinationInset.Width();
    unsigned short height = (unsigned short)destinationInset.Height();
    const unsigned short *remaining = weights + 1;
    unsigned short weightSum = weights[0] + remaining[0] + remaining[1] + weights[3] + remaining[3];
    long offsetMinusTwo = -2 * sourcePitch;
    long offsetMinusOne = -sourcePitch;
    long offsetPlusOne = sourcePitch;
    long offsetPlusTwo = 2 * sourcePitch;
    unsigned short *destinationStart = destinationRow;
    unsigned short *sourceStart = sourceRow;
    unsigned short red;
    unsigned short green;
    unsigned short blue;
    for (unsigned short column = 0; column < width; ++column) {
        for (unsigned short row = 0; row < height; ++row) {
            red = 0;
            green = 0;
            blue = 0;
            if (destinationView.m_depth == 16) {
                AccumulateColor16(red, green, blue, sourceRow[column + offsetMinusTwo], weights[0]);
                AccumulateColor16(red, green, blue, sourceRow[column + offsetMinusOne], weights[1]);
                AccumulateColor16(red, green, blue, sourceRow[column], weights[2]);
                AccumulateColor16(red, green, blue, sourceRow[column + offsetPlusOne], weights[3]);
                AccumulateColor16(red, green, blue, sourceRow[column + offsetPlusTwo], weights[4]);
            } else {
                AccumulateColor15(red, green, blue, sourceRow[column + offsetMinusTwo], weights[0]);
                AccumulateColor15(red, green, blue, sourceRow[column + offsetMinusOne], weights[1]);
                AccumulateColor15(red, green, blue, sourceRow[column], weights[2]);
                AccumulateColor15(red, green, blue, sourceRow[column + offsetPlusOne], weights[3]);
                AccumulateColor15(red, green, blue, sourceRow[column + offsetPlusTwo], weights[4]);
            }
            unsigned short filteredRed = red / weightSum;
            unsigned short filteredGreen = green / weightSum;
            unsigned short filteredBlue = blue / weightSum;
            if (sourceView.m_depth == 16)
                destinationRow[column] = (((filteredRed << 6) | filteredGreen) << 5) | filteredBlue;
            else
                destinationRow[column] = (((filteredRed << 5) | filteredGreen) << 5) | filteredBlue;
            destinationRow += destinationPitch;
            sourceRow += sourcePitch;
        }
        destinationRow = destinationStart;
        sourceRow = sourceStart;
    }
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(sourceView);
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(destinationView);
    return true;
}

// FUNCTION: GAME 0x005f4200
bool SBThreadedInput::BlitDouble(unsigned long source, const SBGeoBoundingBox2D &sourceBox, unsigned long destination, const SBGeoBoundingBox2D &destinationBox, unsigned long flags)
{
    SBDrawViewport destinationView;
    SBDrawViewport sourceView;
    if (!((SBDrawManager *)g_inputDrawManager)->FUN_005e5a00(source, sourceView, 0))
        return false;
    if (!((SBDrawManager *)g_inputDrawManager)->FUN_005e5a00(destination, destinationView, 0)) {
        ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(sourceView);
        return false;
    }
    unsigned long sourcePitch = sourceView.m_pitch >> 1;
    float sourceX = sourceBox.m_p0.m_x;
    float sourceY = sourceBox.m_p0.m_y;
    unsigned short *sourceRow = sourceView.m_pixels + (int)sourceX + (int)sourceY * sourcePitch;
    unsigned long destinationPitch = destinationView.m_pitch >> 1;
    float destinationX = destinationBox.m_p0.m_x;
    float destinationY = destinationBox.m_p0.m_y;
    unsigned long *destinationRow = (unsigned long *)(destinationView.m_pixels + (int)destinationX + (int)destinationY * destinationPitch);
    unsigned short width = (unsigned short)(destinationBox.m_p1.m_x - destinationBox.m_p0.m_x);
    width >>= 1;
    unsigned short height = (unsigned short)(destinationBox.m_p1.m_y - destinationBox.m_p0.m_y);
    height >>= 1;
    if (height > 0) {
        unsigned long rows = height;
        do {
            unsigned short *sourceStart = sourceRow;
            unsigned long *destinationStart = destinationRow;
            if (width > 0) {
                unsigned long columns = width;
                do {
                    unsigned long color = *sourceRow++;
                    color |= color << 16;
                    *destinationRow++ = color;
                    *(unsigned long *)((char *)(destinationRow - 1) + destinationPitch * 2) = color;
                } while (--columns != 0);
            }
            sourceRow = sourceStart + sourcePitch;
            destinationRow = destinationStart + destinationPitch;
        } while (--rows != 0);
    }
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(sourceView);
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(destinationView);
    return true;
}

// FUNCTION: GAME 0x005f43d0
void SBThreadedInput::ChangeShadowIntoPulse(unsigned long surface, const SBGeoBoundingBox2D &box, unsigned short level)
{
    SBDrawViewport view;
    if (!((SBDrawManager *)g_inputDrawManager)->FUN_005e5a00(surface, view, 0))
        return;
    unsigned long pitch = view.m_pitch >> 1;
    float x = box.m_p0.m_x;
    float y = box.m_p0.m_y;
    unsigned short *row = view.m_pixels + (unsigned short)x + (unsigned short)y * pitch;
    unsigned short width = (unsigned short)(box.m_p1.m_x - box.m_p0.m_x);
    unsigned short height = (unsigned short)(box.m_p1.m_y - box.m_p0.m_y);
    int bounded;
    if (level > 0) {
        bounded = level;
        if (bounded > 100)
            bounded = 100;
    } else {
        bounded = 0;
    }
    level = bounded;
    unsigned short color;
    if (view.m_depth == 16)
        color = (((level * 60 / 100 & 0x3f) | ((level * 31 / 100) << 6)) << 5) | (level * 19 / 100 & 0x1f);
    else
        color = ((((level * 31 / 100 & 0x1f) << 5) | (level * 30 / 100 & 0x1f)) << 5) | (level * 23 / 100 & 0x1f);
    if (height > 0) {
        unsigned long rows = height;
        do {
            if (width > 0) {
                unsigned short *pixel = row;
                unsigned long columns = width;
                do {
                    if (*pixel == 0x1f)
                        *pixel = color;
                    ++pixel;
                } while (--columns != 0);
            }
            row += pitch;
        } while (--rows != 0);
    }
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e5ea0(view);
}

// GLOBAL: GAME 0x006c1208
static SBInputMouseState g_oldMouse;

// GLOBAL: GAME 0x006c1324
static unsigned short g_buttonState;

// GLOBAL: GAME 0x006c1214
static unsigned short g_leftCount;

// GLOBAL: GAME 0x006c1248
static unsigned short g_leftDefault;

// GLOBAL: GAME 0x006c1258
static unsigned short g_rightCount;

// GLOBAL: GAME 0x006c12b4
static unsigned short g_rightDefault;

// GLOBAL: GAME 0x006c131e
static unsigned short g_middleCount;

// GLOBAL: GAME 0x006c131c
static unsigned short g_middleDefault;

// FUNCTION: GAME 0x005f45d0
bool SBThreadedInput::InputLoop(const SBInputMouseState &mouse)
{
    float x = mouse.m_x;
    float y = mouse.m_y;
    g_mouseDisplace.m_x = x;
    g_mouseDisplace.m_y = y;
    ((SBGeoPoint2D *)&g_inputPosition)->FUN_005fc1e0(*(SBGeoPoint2D *)&g_mouseDisplace);
    CalculatePosition();
    g_buttonState = 0;
    if (!mouse.m_left && g_oldMouse.m_left == true) {
        if (g_leftCount == 0) {
            g_buttonState = 1;
            g_leftCount = g_leftDefault;
        } else {
            g_buttonState = 8;
        }
    }
    if (mouse.m_left == true && !g_oldMouse.m_left)
        g_buttonState |= 64;
    if (!mouse.m_right && g_oldMouse.m_right == true) {
        if (g_rightCount == 0) {
            g_buttonState |= 2;
            g_rightCount = g_rightDefault;
        } else {
            g_buttonState |= 16;
        }
    }
    if (mouse.m_right == true && !g_oldMouse.m_right)
        g_buttonState |= 128;
    if (!mouse.m_middle && g_oldMouse.m_middle == true) {
        if (g_middleCount == 0) {
            g_buttonState |= 4;
            g_middleCount = g_middleDefault;
        } else {
            g_buttonState |= 32;
        }
    }
    if (mouse.m_middle == true && !g_oldMouse.m_middle)
        g_buttonState |= 256;
    return true;
}

// FUNCTION: GAME 0x005f4700
bool SBThreadedInput::CalculatePosition()
{
    if (g_inputPosition.m_x < g_inputClipping.m_p0.m_x)
        g_inputPosition.m_x = g_inputClipping.m_p0.m_x;
    if (g_inputClipping.m_p1.m_x <= g_inputPosition.m_x)
        g_inputPosition.m_x = g_inputClipping.m_p1.m_x - 1.0f;
    if ((double)g_inputPosition.m_y < g_inputClipping.m_p0.m_y) {
        float y = g_inputClipping.m_p0.m_y;
        g_inputPosition.m_y = y;
    }
    if ((double)g_inputPosition.m_y >= g_inputClipping.m_p1.m_y)
        g_inputPosition.m_y = g_inputClipping.m_p1.m_y - 1.0f;
    return true;
}

// FUNCTION: GAME 0x005f4790
bool SBThreadedInput::CalculateFrame()
{
    if (GetTickCount() - g_frameTime > g_inputResources->FUN_00600390(g_currentCursor) * 25UL) {
        g_frameTime = GetTickCount();
        ++g_currentFrame;
        if (g_currentFrame >= g_inputResources->FUN_00600550(g_currentCursor))
            g_currentFrame = 0;
    }
    return true;
}

// FUNCTION: GAME 0x005f4810
int SBThreadedInput::GetDirection()
{
    if (abs(g_lastXMove) > 20) {
        if (g_lastXMove > 0) {
            g_lastXMove = 0;
            return 0;
        }
        g_lastXMove = 0;
        return 1;
    }
    return 2;
}

// FUNCTION: GAME 0x005f4840
bool SBThreadedInput::Suspend()
{
    SuspendThread(m_thread);
    return true;
}

// FUNCTION: GAME 0x005f4850
bool SBThreadedInput::Destroy()
{
    TerminateThread(m_thread, 0);
    CloseHandle(g_mouseEvent);
    CloseHandle(g_keyboardEvent);
    DeleteCriticalSection(g_inputCriticalSection);
    return true;
}

// FUNCTION: GAME 0x005f4890
void SBThreadedInput::SetTheClippingBox(SBGeoBoundingBox2D box)
{
    ((RHMobileUnk00607da0 *)&g_inputClipping)->FUN_00607da0((const RHMobileUnk00607da0 &)box);
    CalculatePosition();
}

// FUNCTION: GAME 0x005f4900
void SBThreadedInput::SetMouseEnabled(bool enabled)
{
    if (enabled == true && !g_mouseEnabled) {
        g_validSaveBuffer = false;
        CleanUpInputs();
    }
    g_mouseEnabled = enabled;
}

// FUNCTION: GAME 0x005f4930
void SBThreadedInput::SetInstantRefreshMode(bool enabled)
{
    if (enabled == true && !g_instantRefresh)
        g_validSaveBuffer = false;
    g_instantRefresh = enabled;
}

// FUNCTION: GAME 0x005f4950
bool SBThreadedInput::ReachPosition(const SBGeoPoint2D &position)
{
    if (!g_inputClipping.FUN_00608400(position))
        return false;
    EnterCriticalSection(g_inputCriticalSection);
    SBThreadedInputElement element;
    element.m_keyboard = false;
    element.m_offset = 0;
    element.m_data = (short)(position.m_x - g_inputPosition.m_x);
    float x = position.m_x;
    g_inputPosition.m_x = x;
    typedef SBInputListStorage::iterator (SBInputListStorage::*Insert)(SBInputListStorage::iterator, const SBThreadedInputElement &);
    Insert insert = &SBInputListStorage::InsertWithCount;
    (((SBInputListStorage *)&g_inputList)->*insert)(SBInputListStorage::Position(g_inputHead), element);
    g_inputChanged = true;
    element.m_keyboard = false;
    element.m_offset = 4;
    element.m_data = (short)(position.m_y - g_inputPosition.m_y);
    float y = position.m_y;
    g_inputPosition.m_y = y;
    InsertInput(element);
    LeaveCriticalSection(g_inputCriticalSection);
    return true;
}

// FUNCTION: GAME 0x005f4a60
void SBThreadedInput::PushButton(SBButton button)
{
    SBThreadedInputElement element;
    element.m_keyboard = false;
    switch (button) {
    case SBButtonLeft: element.m_offset = 12; break;
    case SBButtonRight: element.m_offset = 13; break;
    case SBButtonMiddle: element.m_offset = 14; break;
    }
    element.m_data = 128;
    EnterCriticalSection(g_inputCriticalSection);
    InsertInput(element);
    LeaveCriticalSection(g_inputCriticalSection);
}

// FUNCTION: GAME 0x005f4b10
void SBThreadedInput::ReleaseButton(SBButton button)
{
    SBThreadedInputElement element;
    element.m_keyboard = false;
    switch (button) {
    case SBButtonLeft: element.m_offset = 12; break;
    case SBButtonRight: element.m_offset = 13; break;
    case SBButtonMiddle: element.m_offset = 14; break;
    }
    element.m_data = 0;
    EnterCriticalSection(g_inputCriticalSection);
    InsertInput(element);
    LeaveCriticalSection(g_inputCriticalSection);
}

// FUNCTION: GAME 0x005f4bc0
SBGeoVector2D SBThreadedInput::GetSize()
{
    unsigned long surface;
    g_inputResources->FUN_00600920(g_currentCursor, g_currentFrame, surface);
    return SBGeoVector2D((float)g_inputDrawManager->FUN_005e56c0(surface),
        (float)g_inputDrawManager->FUN_005e5750(surface));
}

// FUNCTION: GAME 0x005f4c50
unsigned short SBThreadedInput::GetHeight()
{
    unsigned long surface;
    g_inputResources->FUN_00600920(g_currentCursor, g_currentFrame, surface);
    return g_inputDrawManager->FUN_005e5750(surface);
}

class RHUnk005f4c90List
{
public:
    RHUnk005f4c90List *m_next;
    RHUnk005f4c90List *m_prev;
    char m_08[0x14];
};

class RHUnk005f4c90
{
public:
    RHUnk005f4c90();
    char m_0;
    char m_1[3];
    RHUnk005f4c90List *m_4;
    int m_8;
    char m_c[4];
    bool m_10;
};

// FUNCTION: GAME 0x005f4c90
RHUnk005f4c90::RHUnk005f4c90()
{
    char value;
    m_0 = value;
    RHUnk005f4c90List *list = new RHUnk005f4c90List;
    list->m_next = list;
    list->m_prev = list;
    m_4 = list;
    m_8 = 0;
    m_10 = 1;
}

// FUNCTION: GAME 0x005f4cc0
SBInputListStorage::iterator SBInputListStorage::InsertWithCount(iterator position, const SBThreadedInputElement &element)
{
    iterator result = Insert(position, element);
    ++_Size;
    return result;
}

void SBThreadedInput::Emit()
{
    ReachPosition(*(SBGeoPoint2D *)&g_inputPosition);
    unsigned short red = 0;
    unsigned short green = 0;
    unsigned short blue = 0;
    unsigned short weights[5] = {1, 1, 1, 1, 1};
    FUN_005f0ce0();
    RetrieveInputUTS(0, *(SBInputMouseState *)this, *(SBInputKeyboardState *)this);
    FUN_005f1a90();
    GetNumberOfInputsUTS();
    FUN_005f0c20(false, *(SBInputDeviceData *)this);
    PushButton(SBButtonLeft);
    ReleaseButton(SBButtonLeft);
    CleanUpInputs();
    Run();
    CalculatePosition();
    CalculateFrame();
    SetMouseEnabled(true);
    SetTheClippingBox(*(SBGeoBoundingBox2D *)this);
    ClearBackgroundStack();
    SetCursor(0, false);
    AttachToDisplay(0);
    InputLoop(*(SBInputMouseState *)this);
    PopMouseBackground(false);
    AccumulateColor16(red, green, blue, red, green);
    AccumulateColor15(red, green, blue, red, green);
    BlitBlind(red, *(SBGeoBoundingBox2D *)this, green, *(SBGeoBoundingBox2D *)this, 0);
    BlitFilterX(red, *(SBGeoBoundingBox2D *)this, green, *(SBGeoBoundingBox2D *)this, 0, weights);
    BlitBlur(red, *(SBGeoBoundingBox2D *)this, green, *(SBGeoBoundingBox2D *)this, 0, weights);
    BlitFilterY(red, *(SBGeoBoundingBox2D *)this, green, *(SBGeoBoundingBox2D *)this, 0, weights);
    BlitDouble(red, *(SBGeoBoundingBox2D *)this, green, *(SBGeoBoundingBox2D *)this, 0);
    ChangeShadowIntoPulse(red, *(SBGeoBoundingBox2D *)this, green);
    GetDirection();
    Suspend();
    Destroy();
    SetInstantRefreshMode(true);
    GetSize();
    GetHeight();
}

// GLOBAL: GAME 0x006c11ee
static bool g_unk0x006c11ee;

// GLOBAL: GAME 0x006c1212
static bool g_unk0x006c1212;

// GLOBAL: GAME 0x006c11e8
static unsigned long g_unk0x006c11e8;

// GLOBAL: GAME 0x006c133c
static unsigned long g_unk0x006c133c;

// GLOBAL: GAME 0x006c12bc
static unsigned short *g_unk0x006c12bc;

// GLOBAL: GAME 0x006c1308
static float g_unk0x006c1308;

extern float g_actorStepScale;

// LIBRARY: GAME 0x005f2630
// $E62

// GLOBAL: GAME 0x006b9cd4
static const unsigned short g_cursorWeights[60] = {
    1, 1, 15, 1, 1,
    2, 10, 2, 1, 2,
    3, 8, 3, 2, 2,
    4, 6, 4, 2, 3,
    4, 5, 4, 3, 4,
    5, 5, 4, 1, 1,
    1, 1, 2, 3, 2,
    3, 2, 3, 4, 1,
    4, 3, 1, 1, 1,
    2, 3, 2, 3, 2,
    6, 2, 1, 2, 6,
    6, 2, 1, 2, 6
};

// STUB: GAME 0x005f1ca0
bool SBThreadedInput::Refresh(bool instant)
{
    unsigned long surface;
    if (!g_inputResources->FUN_00600920(g_currentCursor, g_currentFrame, surface))
        return false;
    if (instant == true)
        return true;
    if (g_mouseEnabled != true)
        return true;

    SBGeoBoundingBox2D cursorBox;
    SBGeoBoundingBox2D savedBox;
    SBGeoBoundingBox2D scratchBox;
    SBGeoBoundingBox2D restoreBox;
    SBGeoBoundingBox2D destinationBox;
    SBGeoBoundingBox2D sourceBox;
    SBGeoVector2D point;

    point.Set((float)g_inputDrawManager->FUN_005e56c0(surface),
        (float)g_inputDrawManager->FUN_005e5750(surface));
    cursorBox.FUN_00609050(SBGeoPoint2D(), point);
    ((RHMobileUnk00607da0 *)&savedBox)->FUN_00607da0((const RHMobileUnk00607da0 &)mboxSaved);
    ((RHMobileUnk00607da0 *)&destinationBox)->FUN_00607da0((const RHMobileUnk00607da0 &)
        cursorBox.FUN_006090d0(g_inputPosition.FUN_005fc200(g_hotSpot)));
    ((RHMobileUnk00607da0 *)&restoreBox)->FUN_00607da0((const RHMobileUnk00607da0 &)
        (mboxSaved - mboxSaved.Min()).FUN_006090d0(mpointScreenPositionSaved));
    ((SBDrawManager *)g_inputDrawManager)->FUN_005e6000(destinationBox, cursorBox);
    bool overlap = false;
    unsigned long readFlags;
    unsigned long writeFlags;
    if (instant == true)
    {
        readFlags = 16;
        writeFlags = 8;
        if (g_validSaveBuffer == true)
        {
            overlap = (unsigned char)destinationBox.FUN_00608f10(&restoreBox) == 1;
            if (overlap)
            {
                scratchBox.SetBounds(min(destinationBox.Value0(), restoreBox.Value0()),
                    min(destinationBox.Value4(), restoreBox.Value4()),
                    max(destinationBox.Value8(), restoreBox.Value8()),
                    max(destinationBox.ValueC(), restoreBox.ValueC()));
                sourceBox.FUN_00607da0(scratchBox - scratchBox.Min());
                g_inputDrawManager->FUN_005e6440(g_renderingSurface, &scratchBox, g_unk0x006c1310, &sourceBox, readFlags);
                g_inputDrawManager->FUN_005e6440(g_unk0x006c12a4, &savedBox, g_unk0x006c1310, &(restoreBox - scratchBox.Min()), 0);
                g_inputDrawManager->FUN_005e6440(g_unk0x006c1310, &(destinationBox - scratchBox.Min()), g_unk0x006c12a4, &cursorBox, 0);
                g_validSaveBuffer = true;
                mboxSaved.FUN_00607da0(cursorBox);
                mpointScreenPositionSaved = destinationBox.Min();
            }
            else
                g_inputDrawManager->FUN_005e6440(g_unk0x006c12a4, &savedBox, g_renderingSurface, &restoreBox, writeFlags);
        }
    }
    else
    {
        readFlags = 0;
        writeFlags = 0;
    }
    if (!overlap)
    {
        g_validSaveBuffer = true;
        mpointScreenPositionSaved = destinationBox.m_p0;
        mboxSaved.FUN_00607da0(cursorBox);
        g_inputDrawManager->FUN_005e6440(g_renderingSurface, &destinationBox, g_unk0x006c12a4, &cursorBox, readFlags);
    }

    unsigned long cursorType = g_inputResources->FUN_006002d0(g_currentCursor) & 0xf;
    switch (cursorType)
    {
    case 1:
        if (!overlap)
            g_inputDrawManager->FUN_005e6440(surface, &cursorBox, g_renderingSurface, &destinationBox, writeFlags);
        else
        {
            g_inputDrawManager->FUN_005e6440(surface, &cursorBox, g_unk0x006c1310, &(destinationBox - scratchBox.Min()), writeFlags);
        }
        break;
    case 2:
        if (!overlap)
            g_inputDrawManager->FUN_005e6440(g_renderingSurface, &destinationBox, g_unk0x006c130c, &cursorBox, readFlags);
        else
        {
            g_inputDrawManager->FUN_005e6440(g_unk0x006c1310, &(destinationBox - scratchBox.Min()), g_unk0x006c130c, &cursorBox, readFlags);
        }
        if (g_unk0x006c12b6 == 0)
        {
            ((SBDrawManager *)g_inputDrawManager)->BlitColoredAlphaKeying(surface, &cursorBox, g_unk0x006c130c, &cursorBox,
                g_unk0x006c1314, g_unk0x006c11e2, g_unk0x006c11ec, 1);
        }
        else
        {
            ((SBDrawManager *)g_inputDrawManager)->FUN_005e6440(surface, &cursorBox, g_unk0x006c130c, &cursorBox, 1);
            ChangeShadowIntoPulse(g_unk0x006c130c, cursorBox, g_unk0x006c121c);
        }
        if (!overlap)
            g_inputDrawManager->FUN_005e6440(g_unk0x006c130c, &cursorBox, g_renderingSurface, &destinationBox, writeFlags | 1);
        else
        {
            g_inputDrawManager->FUN_005e6440(g_unk0x006c130c, &cursorBox, g_unk0x006c1310, &(destinationBox - scratchBox.Min()), 1);
            g_inputDrawManager->FUN_005e6440(g_unk0x006c1310, &sourceBox, g_renderingSurface, &scratchBox, writeFlags);
        }
        if (!instant)
        {
            if (!g_unk0x006c12ad)
            {
                g_unk0x006c121c -= 10;
                if (g_unk0x006c121c == 0)
                    g_unk0x006c12ad = true;
            }
            else
            {
                g_unk0x006c121c += 10;
                if (g_unk0x006c121c >= 100)
                    g_unk0x006c12ad = false;
            }
        }
        break;
    case 3:
        if (g_unk0x006c12bc != 0)
        {
            if (overlap)
            {
                g_inputDrawManager->FUN_005e6440(g_unk0x006c1310, &(destinationBox - scratchBox.Min()), g_unk0x006c130c, &cursorBox, readFlags);
                BlitBlur(g_unk0x006c130c, cursorBox, g_unk0x006c1318, cursorBox, 0, g_unk0x006c12bc);
                BlitBlur(g_unk0x006c1318, cursorBox, g_unk0x006c130c, cursorBox, 0, g_unk0x006c12bc);
                BlitBlind(surface, cursorBox, g_unk0x006c130c, cursorBox, writeFlags);
                g_inputDrawManager->FUN_005e6440(g_unk0x006c130c, &cursorBox, g_unk0x006c1310, &(destinationBox - scratchBox.Min()), 1);
                g_inputDrawManager->FUN_005e6440(g_unk0x006c1310, &sourceBox, g_renderingSurface, &scratchBox, writeFlags);
            }
            else
            {
                BlitBlur(g_unk0x006c12a4, cursorBox, g_unk0x006c130c, cursorBox, 0, g_unk0x006c12bc);
                BlitBlur(g_unk0x006c130c, cursorBox, g_unk0x006c1318, cursorBox, 0, g_unk0x006c12bc);
                BlitBlind(surface, cursorBox, g_unk0x006c1318, cursorBox, writeFlags);
                g_inputDrawManager->FUN_005e6440(g_unk0x006c1318, &cursorBox, g_renderingSurface, &destinationBox, writeFlags | 1);
            }
            ((SBDrawManager *)g_inputDrawManager)->FUN_005e61e0(g_unk0x006c130c, 0, 0, 0);
            ((SBDrawManager *)g_inputDrawManager)->FUN_005e61e0(g_unk0x006c1318, 0, 0, 0);
        }
        break;
    case 4:
    {
        // GLOBAL: GAME 0x006c1250
        static SBGeoPoint2D ptMouseOld(0.0f, 0.0f);
        SBGeoVector2D movement;
        bool displaced = g_inputPosition.Unk005fc110(ptMouseOld).FUN_005fc700(1.0f) > 3.0f;
        if (displaced)
        {
            g_unk0x006c12a0 = 6;
            g_unk0x006c11ee = false;
            g_unk0x006c1212 = true;
        }
        else if (g_unk0x006c11ee == false)
        {
            g_unk0x006c11ee = true;
            g_unk0x006c133c = 2;
            if (g_unk0x006c1308 < 500000.0f)
                g_unk0x006c11e8 = 0;
            else if (g_unk0x006c1308 < 700.0f)
                g_unk0x006c11e8 = 1;
            else
                g_unk0x006c11e8 = 2;
        }
        else if (g_unk0x006c12a0 != g_unk0x006c11e8)
        {
            if (g_unk0x006c133c == 0)
            {
                if (g_unk0x006c1212)
                {
                    ++g_unk0x006c12a0;
                    if (g_unk0x006c12a0 == 12)
                    {
                        g_unk0x006c1212 = false;
                        g_unk0x006c12a0 = 10;
                    }
                }
                else
                    --g_unk0x006c12a0;
                g_unk0x006c133c = 2;
            }
            else
                --g_unk0x006c133c;
        }
        ptMouseOld = g_inputPosition;
        movement.Set((cursorBox.m_p1.m_x - cursorBox.m_p0.m_x) * g_actorStepScale,
            (cursorBox.m_p1.m_y - cursorBox.m_p0.m_y) * g_actorStepScale);
        if (!overlap)
        {
            BlitDouble(g_unk0x006c12a4, cursorBox.FUN_006090d0(movement), g_unk0x006c130c, cursorBox, 0);
            BlitFilterY(g_unk0x006c130c, cursorBox, g_unk0x006c1318, cursorBox, 0,
                (unsigned short *)&g_cursorWeights[g_unk0x006c12a0 * 5]);
            BlitFilterX(g_unk0x006c1318, cursorBox, g_unk0x006c130c, cursorBox, 0,
                (unsigned short *)&g_cursorWeights[g_unk0x006c12a0 * 5]);
            g_inputDrawManager->BlitAlphaKeying(surface, &cursorBox,
                g_unk0x006c130c, &cursorBox, g_unk0x006c1314, 0, 0);
            writeFlags |= 1;
            g_inputDrawManager->FUN_005e6440(g_unk0x006c130c, &cursorBox, g_renderingSurface, &destinationBox, writeFlags);
        }
        else
        {
            BlitDouble(g_unk0x006c1310, destinationBox.FUN_006090d0(movement) - scratchBox.Min(),
                g_unk0x006c130c, cursorBox, readFlags);
            BlitFilterY(g_unk0x006c130c, cursorBox, g_unk0x006c1318, cursorBox, 0,
                (unsigned short *)&g_cursorWeights[g_unk0x006c12a0 * 5]);
            BlitFilterX(g_unk0x006c1318, cursorBox, g_unk0x006c130c, cursorBox, 0,
                (unsigned short *)&g_cursorWeights[g_unk0x006c12a0 * 5]);
            g_inputDrawManager->BlitAlphaKeying(surface, &cursorBox,
                g_unk0x006c130c, &cursorBox, g_unk0x006c1314, 0, 0);
            g_inputDrawManager->FUN_005e6440(g_unk0x006c130c, &cursorBox, g_unk0x006c1310, &(destinationBox - scratchBox.Min()), 1);
            g_inputDrawManager->FUN_005e6440(g_unk0x006c1310, &sourceBox, g_renderingSurface, &scratchBox, writeFlags);
        }
        break;
    }
    default:
        break;
    }
    if (g_selfIncrement == true && instant == false)
        CalculateFrame();
    return true;
}

// FUNCTION: GAME 0x005f09e0
unsigned long __stdcall FUN_005f09e0(void *parameter)
{
    SBGeoVector2D position;
    char mouseName[] = "Mouse Event";
    char keyboardName[] = "Keyboard Event";
    SBInputDeviceData event;
    SBInputMouseState mouse;
    SBInputKeyboardState keyboard;
    memset(&mouse, 0, sizeof(mouse));
    memset(&keyboard, 0, sizeof(mouse));
    g_mouseEvent = CreateEventA(0, false, false, mouseName);
    g_keyboardEvent = CreateEventA(0, false, false, keyboardName);
    do
        g_unk0x006c1320->FUN_005f9ea0(0);
    while (!g_unk0x006c1320->FUN_005fb980(g_mouseEvent));
    do
        g_unk0x006c1320->FUN_005f9ea0(0);
    while (!g_unk0x006c1320->FUN_005fba70(g_keyboardEvent));
    g_unk0x006c1320->FUN_005f9ea0(1);
    while (g_unk0x006c1228 == false)
    {
        unsigned long result = WaitForMultipleObjects(2, &g_mouseEvent, false, 0xffffffff);
        EnterCriticalSection(g_inputCriticalSection);
        if (result == 0)
        {
            bool more;
            do
            {
                more = g_unk0x006c1320->FUN_005fbdb0(&event);
                SBThreadedInput::FUN_005f0c20(false, event);
                if (g_mouseEnabled == true)
                {
                    SBThreadedInput::RetrieveInputUTS(SBThreadedInput::GetNumberOfInputsUTS() - 1, mouse, keyboard);
                    SBThreadedInput::InputLoop(mouse);
                }
                mouse.m_x = 0;
                mouse.m_y = 0;
                mouse.m_wheel = 0;
            } while (more == true);
            EnterCriticalSection(g_screenCriticalSection);
            SBThreadedInput::Refresh(true);
            LeaveCriticalSection(g_screenCriticalSection);
        }
        else
        {
            bool more;
            do
            {
                event.offset = 0xffff;
                more = g_unk0x006c1320->FUN_005fbb70(&event);
                SBThreadedInput::FUN_005f0c20(true, event);
            } while (more == true);
        }
        LeaveCriticalSection(g_inputCriticalSection);
    }
    return 1;
}
