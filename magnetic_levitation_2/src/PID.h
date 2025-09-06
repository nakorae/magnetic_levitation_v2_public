#pragma once
#ifndef PID_CLASS_H
#define PID_CLASS_H

namespace pid
{
    class PID
    {
    private:
        float r;
        float e;
        float e_1;
        float e_2;
        float u_1;
        float u_2;
        float Kp;
        float Kd;
        float Ki;
        float t_pre;
        float Tu;
        float A;
        float B;

    public:
        float u;
        float Ts;
        float I;
        float D;
        PID(float r0, float Kp0, float Kd0, float Ki0, float Tu0)
        {
            r = r0;
            Kp = Kp0;
            Kd = Kd0;
            Ki = Ki0;
            Tu = Tu0;
            e = 0;
            e_1 = 0;
            e_2 = 0;
            u_1 = 0;
            u_2 = 0;
            I = 0;
            D = 0;
            Ts = 0;
            t_pre = 0;
            A = 2 * Kd / (Ts + 2 * Tu);
            B = (Ts - 2 * Tu) / (Ts + 2 * Tu);
        }
        void exec(int val)
        {
            Ts = micros() - t_pre;
            t_pre = micros();
            e_2 = e_1;
            e_1 = e;
            u_2 = u_1;
            u_1 = u;
            e = val - r;
            if (abs(I) < 1)
            {
                I += e * Ts / 1e9;
            }
            else
            {
                I -= 0.01 * I / abs(I);
            }
            D = Tu / (Tu + Ts) * D + Kd * (e - e_1) / (Tu + Ts);//不完全微分
            u = Kp * e + Ki * I + D; // ノートの計算式とちょっと変えた
            // u = (1 - A) * u_1 + A * u_2 + Kp * (e + (A - 1) * e_1 - A * e_2) + Ts * Ki / 2 * (e + (A + 1) * e_1 + A * e_2) + B * (e - 2 * e_1 + e_2);
        }
    };
}
#endif