//
// Created by chris on 09.11.2022.
//

#include "Util.h"

bool Util::equals(float a, float b, float e)
{
    return std::abs(a - b) < e;
}

bool Util::smallerEquals(float a, float b, float e)
{
    return a < b || equals(a, b, e);
}

bool Util::greaterEquals(float a, float b, float e)
{
    return a > b || equals(a, b, e);
}

bool Util::greater(float a, float b, float e)
{
    return a > (b + e);
}
