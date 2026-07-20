#include "Point.h"
#include "Sprite.h"
#include "Main.h"
#include "Chars.h"
#include "VVram.h"

extern void _deb();

constexpr byte SpriteColor = 14;
constexpr byte MaxCount = 4; 
constexpr byte MaxTime = 6;
static const word Values[] = { 10, 20, 40, 80 };

struct Point {
    byte x, y;
    byte c;
    byte time;
};
static Point Points[MaxCount];


void InitPoints()
{
    for (auto pPoint = Points; pPoint < Points + MaxCount; ++pPoint) {
        pPoint->time = 0;
    }
}


void StartPoint(byte x, byte y, byte rate)
{
    AddScore(Values[rate]);
    for (auto pPoint = Points; pPoint < Points + MaxCount; ++pPoint) {
        if (pPoint->time == 0) {
            pPoint->time = MaxTime << CoordShift;
            pPoint->x = x;
            pPoint->y = y - 1;
            pPoint->c = Char_Point + rate;
            return;
        }
    }
}


void UpdatePoints()
{
    for (auto pPoint = Points; pPoint < Points + MaxCount; ++pPoint) {
        if (pPoint->time != 0) {
            --pPoint->time;
        }
    }
}


void DrawPoints()
{
    for (auto pPoint = Points; pPoint < Points + MaxCount; ++pPoint) {
        if (pPoint->time != 0) {
                                _deb();
            ptr<byte> pVVram = VVramFront + VVramOffset(pPoint->x, pPoint->y);
            pVVram = VPut(pVVram, pPoint->c);
            pVVram = VPut(pVVram, Char_Point + 4);
            VPut(pVVram, Char_Point + 4);
        }
    }
}