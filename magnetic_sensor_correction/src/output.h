#pragma once
#include <Arduino.h>

#ifndef OUTPUT_CLASS_H
#define OUTPUT_CLASS_H

namespace output
{
    class Output
    {
    private:
        uint8_t outpin[4];

    public:
        int out[4]; // めんどくさいからpublicで
        Output(int pin0, int pin1, int pin2, int pin3)
        {
            for (int i = 0; i < 4; i++)
            {
                out[i] = 0;
            }
            outpin[0] = pin0;
            outpin[1] = pin1;
            outpin[2] = pin2;
            outpin[3] = pin3;
        }

        void showOut(bool isend = false)
        {
            for (int i = 0; i < 3; i++)
            {
                Serial.print(out[i]);
                Serial.print(",");
            }
            Serial.print(out[3]);
            if (isend)
            {
                Serial.print("\n");
            }
            else
            {
                Serial.print(",");
            }
        }

        void output_exec() // 名前！
        {
            for (int i = 0; i < 4; i++)
            {
                ledcWrite(i, out[i]);
            }
        }

        void setup(int freq, int bit_num)
        {
            for (int i = 0; i < 4; i++)
            {
                ledcSetup(i, freq, bit_num);
                ledcAttachPin(outpin[i], i);
            }
        }

        void setOutputToZero() // いる?
        {
            for (int i = 0; i < 4; i++)
            {
                out[i] = 0;
            }
        }
    };
}
#endif