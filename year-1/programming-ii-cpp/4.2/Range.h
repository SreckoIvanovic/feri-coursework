#ifndef RANGE_H
#define RANGE_H
class Range
{
private:
    float m_min;
    float m_max;

public:
    // Konstruktor bez parametara
    Range();

    // Konstruktor sa parametrima
    Range(float min, float max);

    // Get/Set metode
    float getMin() const;
    void setMin(float min);

    float getMax() const;
    void setMax(float max);

    // Metoda za dobijanje opsega (max - min)
    float getRange() const;
};
#endif