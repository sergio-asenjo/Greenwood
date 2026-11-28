    const int step = scale == SliceHalf ? 2 : 1;
    const RHUnk005a3450 *obstacle = reinterpret_cast<const RHUnk005a3450 *>(m_11c.m_14->m_0);
    const unsigned short layer = obstacle ? obstacle->m_layer : 0;
    SBDrawViewport &destination = reinterpret_cast<SBDrawViewport &>(m_8);
    SBDrawViewport &source = reinterpret_cast<SBDrawViewport &>(m_2c);
    int x = m_17c;
    RHShadowEvent *event = PopSliceEvent(m_1e0);
    do
    {
        while (event && event->m_10 <= x)
        {
            if (event->m_4 == 0)
            {
                RHUnk00597a70 *item = reinterpret_cast<RHUnk00597a70 *>(event->m_c);
                if (event->m_8 == 3)
                    FUN_00594800(item);
                else if (event->m_8 == 4)
                    FUN_005949e0(item);
                else if (event->m_8 == 5)
                    FUN_00594b40(item);
            }
            else if (event->m_4 == 1)
            {
                unsigned short &coverage = event->m_limit ? m_18e : m_18c;
                coverage += event->m_8 == 3 ? 1 : -1;
            }
            else if (event->m_4 == 2)
                (event->m_8 == 3 ? m_204 : m_208) = event->m_c;
            event = PopSliceEvent(m_1e0);
        }

        unsigned short coverage[2] = { m_18c, m_18e };
        unsigned short remaining = (unsigned short)m_1bc.m_list.m_count;
        unsigned short index = 0;
        bool inside = false;
        bool startAtEdge = true;
        bool locked = false;
        int previousEnd = m_184 - step;
        int alphaY = 0;
        int alphaStep = 0;
        RHShadowIterator *edge = 0;
        while (remaining)
        {
            if (startAtEdge || !inside)
                edge = ReadSliceEdge(m_1bc, index, remaining, inside, coverage, false);
            for (unsigned shade = 0; shade != 2 && inside; ++shade)
            {
                if (coverage[shade] != 0)
                    continue;
                int first = startAtEdge ? edge->m_14 >> 16 : previousEnd + step;
                if (scale == SliceHalf && startAtEdge && (first & 1))
                    ++first;
                if (startAtEdge && first == previousEnd)
                    first += step;
                do
                {
                    edge = ReadSliceEdge(m_1bc, index, remaining, inside, coverage, shade != 0);
                } while (inside && coverage[shade] == 0);
                startAtEdge = coverage[1 - shade] != 0;
                previousEnd = edge->m_14 >> 16;
                if (scale == SliceHalf && (previousEnd & 1))
                    --previousEnd;
                if (first > previousEnd)
                    continue;
                if (!locked)
                {
                    if (!m_4->FUN_005e5a00(m_28, destination, 0))
                        return;
                    m_24 = destination.m_pitch >> 1;
                    m_20 = reinterpret_cast<int>(destination.m_pixels);
                    if (!m_4->FUN_005e5a00(m_4c, source, 0))
                    {
                        m_4->FUN_005e5ea0(destination);
                        return;
                    }
                    m_48 = source.m_pitch >> 1;
                    m_44 = reinterpret_cast<int>(source.m_pixels);
                    locked = true;
                    alphaY = m_204->m_14 >> 16;
                    const int height = (m_208->m_14 >> 16) - alphaY;
                    alphaStep = height ? (static_cast<RHShadowAlphaIterator *>(m_208)->m_1c
                        - static_cast<RHShadowAlphaIterator *>(m_204)->m_1c) / height : 0;
                }
                int alpha = static_cast<RHShadowAlphaIterator *>(m_204)->m_1c;
                if (first > alphaY)
                    alpha += (first - alphaY) * alphaStep;
                const unsigned short red = m_c2, green = m_c4, blue = m_c6;
                if (shade)
                {
                    m_c2 >>= 1;
                    m_c4 >>= 1;
                    m_c6 >>= 1;
                }
                if (scale == SliceNormal)
                    (this->*m_20c)(layer, x, first, previousEnd, alpha, alphaStep);
                else if (scale == SliceHalf)
                    (this->*m_214)(layer, x, first, previousEnd, alpha, alphaStep);
                else
                    (this->*m_210)(layer, x, first, previousEnd, alpha, alphaStep);
                if (shade)
                {
                    m_c2 = red;
                    m_c4 = green;
                    m_c6 = blue;
                }
            }
        }
        if (locked)
        {
            m_4->FUN_005e5ea0(destination);
            m_4->FUN_005e5ea0(source);
        }

        const unsigned short count = (unsigned short)m_1bc.m_list.m_count;
        if (count)
        {
            RHShadowIterator *previous = m_1bc.m_list.m_head->m_next->m_iterator;
            previous->m_14 += previous->m_18 * step;
            bool needsResort = false;
            for (unsigned short i = 1; i < count; ++i)
            {
                RHShadowIterator *next = reinterpret_cast<RHShadowIterator *>(m_1bc.GetAt(i));
                next->m_14 += next->m_18 * step;
                if (EarlierSliceEdge(next, previous, scale == SliceDouble))
                {
                    m_1bc.SwapWithNext(i - 1);
                    if (i > 1 && EarlierSliceEdge(next, reinterpret_cast<RHShadowIterator *>(m_1bc.GetAt(i - 2)), scale == SliceDouble))
                        needsResort = true;
                }
                else
                    previous = next;
            }
            for (unsigned short end = count - 1; needsResort && end; --end)
            {
                needsResort = false;
                previous = reinterpret_cast<RHShadowIterator *>(m_1bc.GetAt(0));
                for (unsigned short i = 1; i <= end; ++i)
                {
                    RHShadowIterator *next = reinterpret_cast<RHShadowIterator *>(m_1bc.GetAt(i));
                    if (EarlierSliceEdge(next, previous, scale == SliceDouble))
                    {
                        m_1bc.SwapWithNext(i - 1);
                        needsResort = true;
                    }
                    else
                        previous = next;
                }
            }
        }
        x += step;
        if (x > m_180)
            break;
        m_204->m_14 += m_204->m_18 * step;
        static_cast<RHShadowAlphaIterator *>(m_204)->m_1c += static_cast<RHShadowAlphaIterator *>(m_204)->m_20 * step;
        m_208->m_14 += m_208->m_18 * step;
        static_cast<RHShadowAlphaIterator *>(m_208)->m_1c += static_cast<RHShadowAlphaIterator *>(m_208)->m_20 * step;
    } while (true);
