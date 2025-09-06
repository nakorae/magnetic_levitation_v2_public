#pragma once
#include <Arduino.h>

#ifndef CORRECTION_CLASS_H
#define CORRECTION_CLASS_H

namespace correction
{
    class Correction
    {
    private:
        float a[5];

    public:
        float cor;
        Correction(float a0, float a1, float a2, float a3, float a4)
        {
            a[0] = a0;
            a[1] = a1;
            a[2] = a2;
            a[3] = a3;
            a[4] = a4;
        }
        void exec(int out[4])
        {
            cor = a[0];
            for (int i = 0; i < 4; i++)
            {
                cor += a[i + 1] * uint8_t(out[i]);
            }
        }
    };
}
#endif