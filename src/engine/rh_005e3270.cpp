#include <algorithm>

// GLOBAL: GAME 0x006c11a8
unsigned g_rasterPixelsRemaining;

// GLOBAL: GAME 0x006c11ac
unsigned g_rasterWeight;

// GLOBAL: GAME 0x006c11b0
int g_rasterWeightStep;

static __forceinline unsigned OrderRasterEndpoints(unsigned &firstX, unsigned &firstWeight,
    unsigned &lastX, unsigned &lastWeight)
{
    unsigned width = lastX - firstX;
    if ((int)width < 0) {
        std::swap(firstX, lastX);
        std::swap(firstWeight, lastWeight);
        width = 0u - width;
    }
    return width;
}

static __forceinline unsigned ScaledRasterChannels(unsigned red, unsigned green, unsigned blue,
    unsigned weight)
{
    unsigned scaledRed = ((red * weight) >> 16) & 0xff;
    unsigned scaledGreen = ((green * weight) >> 16) & 0xff;
    unsigned scaledBlue = ((blue * weight) >> 16) & 0xff;
    return scaledRed | (scaledGreen << 8) | (scaledBlue << 16);
}

static __forceinline void BlendRasterSpan(unsigned char *surface, unsigned pitch, unsigned row,
    unsigned firstX, unsigned firstWeight, unsigned lastX, unsigned lastWeight,
    unsigned color, unsigned greenBits)
{
    unsigned width = OrderRasterEndpoints(firstX, firstWeight, lastX, lastWeight);
    if (width == 0)
        return;

    g_rasterPixelsRemaining = width;
    unsigned short *pixel = (unsigned short *)(surface + (pitch * row + 2 * firstX));
    g_rasterWeightStep = (int)((lastWeight - firstWeight) << 16) / (int)width;
    g_rasterWeight = firstWeight << 16;
    do {
        unsigned fixedWeight = g_rasterWeight;
        unsigned weight = fixedWeight >> 8;
        unsigned foreground = ScaledRasterChannels((color >> 16) & 0xff, (color >> 8) & 0xff,
            color & 0xff, weight);
        unsigned backgroundWeight = (weight ^ 0xffffu) + 1;
        unsigned old = *pixel;
        unsigned red = ((old >> (greenBits + 5)) & 31) << 3;
        unsigned green = ((old >> 5) & ((1u << greenBits) - 1)) << (8 - greenBits);
        unsigned blue = (old & 31) << 3;
        unsigned sum = foreground + ScaledRasterChannels(red, green, blue, backgroundWeight);
        red = (sum >> 3) & 31;
        green = (sum >> 11) & 31;
        blue = (sum >> 19) & 31;
        *pixel++ = (unsigned short)((((red << 5) | green) << greenBits) | blue);
        g_rasterWeight = fixedWeight + g_rasterWeightStep;
    } while (--g_rasterPixelsRemaining != 0);
}

static __forceinline unsigned RasterTableColor(unsigned index, unsigned red, unsigned green,
    unsigned blue, unsigned greenShift)
{
    unsigned scaledRed = (index * red) >> 11;
    unsigned scaledGreen = ((index * green) >> 11) & 0xff;
    unsigned scaledBlue = ((index * blue) >> 11) & 0xff;
    return (((scaledRed << 5) | scaledGreen) << greenShift) | scaledBlue;
}

static __forceinline void BlendAlternatingRasterSpan(unsigned char *surface, unsigned pitch,
    unsigned row, unsigned firstX, unsigned firstWeight, unsigned lastX, unsigned lastWeight,
    const volatile unsigned *table, unsigned redBlueMask, unsigned greenMask)
{
    unsigned width = OrderRasterEndpoints(firstX, firstWeight, lastX, lastWeight);
    if (width == 0)
        return;

    unsigned short *pixel = (unsigned short *)(surface + (pitch * row + 2 * firstX));
    unsigned weight = ((256u - firstWeight) << 16) >> 1;
    unsigned endWeight = (256u - lastWeight) << 17;
    if (endWeight > 256)
        endWeight = 256;
    int step = (int)(endWeight - weight) / (int)width;
    int count = (int)(width >> 1) - 1;
    if (count <= 0)
        return;

    if ((row & 1) != (((unsigned)pixel >> 1) & 1))
        ++pixel;
    do {
        unsigned scale = weight >> 19;
        unsigned old = *pixel;
        unsigned redBlue = ((old & redBlueMask) * scale) & (redBlueMask << 5);
        unsigned green = ((old & greenMask) * scale) & (greenMask << 5);
        unsigned background = (redBlue | green) >> 5;
        int index = 256 - (int)(weight >> 16);
        *pixel = (unsigned short)(background + table[index]);
        weight += step;
        pixel += 2;
    } while (--count != 0);
}

// The stack slots establish the pixel inputs. No caller establishes an ABI for these bodies.
// STUB: GAME 0x005e3270
void FUN_005e3270(unsigned char *surface, unsigned pitch, unsigned row, unsigned firstX,
    unsigned firstWeight, unsigned lastX, unsigned lastWeight, unsigned color)
{
    BlendRasterSpan(surface, pitch, row, firstX, firstWeight, lastX, lastWeight, color, 5);
}

// STUB: GAME 0x005e3386
void FUN_005e3386(unsigned char *surface, unsigned pitch, unsigned row, unsigned firstX,
    unsigned firstWeight, unsigned lastX, unsigned lastWeight, unsigned color)
{
    BlendRasterSpan(surface, pitch, row, firstX, firstWeight, lastX, lastWeight, color, 6);
}

// STUB: GAME 0x005e349f
void FUN_005e349f(unsigned *table, unsigned red, unsigned green, unsigned blue)
{
    for (unsigned i = 0; i <= 256; ++i)
        table[i] = RasterTableColor(i, red, green, blue, 5);
}

// STUB: GAME 0x005e34eb
void FUN_005e34eb(unsigned char *surface, unsigned pitch, unsigned row, unsigned firstX,
    unsigned firstWeight, unsigned lastX, unsigned lastWeight, const unsigned *table)
{
    BlendAlternatingRasterSpan(surface, pitch, row, firstX, firstWeight, lastX, lastWeight,
        table, 0x7c1f, 0x03e0);
}

// STUB: GAME 0x005e35e5
void FUN_005e35e5(unsigned char *surface, unsigned pitch, unsigned row, unsigned firstX,
    unsigned firstWeight, unsigned lastX, unsigned lastWeight, const unsigned *table)
{
    BlendAlternatingRasterSpan(surface, pitch, row, firstX, firstWeight, lastX, lastWeight,
        table, 0xf81f, 0x07e0);
}

// STUB: GAME 0x005e36e1
void FUN_005e36e1(unsigned *table, unsigned red, unsigned green, unsigned blue)
{
    for (unsigned i = 0; i <= 256; ++i)
        table[i] = RasterTableColor(i, red, green, blue, 6);
}
