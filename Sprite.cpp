#include "Sprite.h"
#include "Chars.h"
#include "VVram.h"
#include "Vram.h"

constexpr byte InvalidPattern = 0xff;
struct Sprite {
    byte x, y;
    byte pattern;
};
static Sprite Sprites[Sprite_End];

void HideAllSprites()
{
    for (auto pSprite = Sprites; pSprite < Sprites + Sprite_End; ++pSprite) {
        pSprite->pattern = InvalidPattern;
    }
}


void ShowSprite(ptr<Movable> pMovable, byte pattern)
{
    ptr<Sprite> pSprite = Sprites + pMovable->sprite;
    pSprite->x = pMovable->x - 1;
    pSprite->y = pMovable->y;
    pSprite->pattern = pattern;
}


void HideSprite(byte index) 
{
    ptr<Sprite> pSprite = Sprites + index;
    pSprite->pattern = InvalidPattern;
}


void DrawSprites()
{
    for (auto pSprite = Sprites; pSprite < Sprites + Sprite_End; ++pSprite) {
        if (pSprite->pattern != InvalidPattern) {
            ptr<byte> pVVram;
            byte x, y, c;
            x = pSprite->x;
            y = pSprite->y;
            pVVram = VVramFront + VVramOffset(x, y);
            c = pSprite->pattern;
            repeat (2) {
                if (y < VVramHeight) {
                    repeat (2) {
                        if (x < VVramWidth) {
                            *pVVram = c;
                        }
                        ++pVVram;
                        ++c;
                        ++x;
                    }
                    x -= 2;
                    pVVram -= 2;
                }
                else {
                    c += 2;
                }
                pVVram += VVramWidth;
                ++y;
            }
        }
    }
}
