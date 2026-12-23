#ifndef TASK0701_POINT_H
#define TASK0701_POINT_H
#include <iostream>

class Point {
private:
    int x, y;
    static int lastX;
    static int lastY;

public:
    Point();
    Point(int x, int y);

    int getX() const { return x; }
    int getY() const { return y; }

    friend std::ostream& operator<<(std::ostream& os, const Point& point);
};

#endif