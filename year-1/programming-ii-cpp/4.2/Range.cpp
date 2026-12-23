#include "Range.h"

Range::Range()
    : m_min(0.0f), m_max(0.0f)
{
    // Ovdje ostavite komentare iz 4.1, ako ih imate
}

Range::Range(float min, float max)
    : m_min(min), m_max(max)
{
    // Ovdje ostavite komentare iz 4.1, ako ih imate
}

float Range::getMin() const
{
    return m_min;
}

void Range::setMin(float min)
{
    m_min = min;
}

float Range::getMax() const
{
    return m_max;
}

void Range::setMax(float max)
{
    m_max = max;
}

float Range::getRange() const
{
    return m_max - m_min;
}
