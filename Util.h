//
// Created by chris on 09.11.2022.
//

#ifndef CPP_METROIDVANIA_UTIL_H
#define CPP_METROIDVANIA_UTIL_H

#include <cmath>

class Util {
  public:
    static bool equals(float a, float b, float e);
    static bool smallerEquals(float a, float b, float e);
    static bool greaterEquals(float a, float b, float e);
    static bool greater(float a, float b, float e);
};


#endif // CPP_METROIDVANIA_UTIL_H
