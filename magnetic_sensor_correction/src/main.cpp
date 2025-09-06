#include <output.h>
#include <correction.h>

using namespace output;
using namespace correction;

uint16_t val1;
uint16_t val2;
uint16_t val3;
uint8_t INPIN0 = 34;
uint8_t INPIN1 = 35;
uint8_t INPUT2 = 36;
Output output1(32, 33, 25, 26);

Correction Corx(1788.765730,0.010895,-0.005348,-0.017500,0.027084);
Correction Cory(1746.150346,-0.020950,-0.018692,0.005211,0.009948);
Correction Corz(1580.971920,-0.039068,-0.030135,-0.044385,-0.055798);


void setup()
{
    Serial.begin(115200);
    output1.setup(15000, 11);
    delay(3000);
    Serial.println("u0,u1,u2,u3,v1,v2,cor1,cor2,cor3");
    for (int i = 0; i < 400; i++)
    {
        for (int p = 0; p < 4; p++)
        {
            if (p == i / 100)
            {
                output1.out[p] = -(i - (i / 100)*100) * (i - (i / 100 + 1)*100) * 4 / 5;
            }
            else
            {
                output1.out[p] = 0;
            }
        }
        output1.output_exec();
        Corx.exec(output1.out);
        Cory.exec(output1.out);
        Corz.exec(output1.out);

        val1 = analogRead(INPIN0);
        val2 = analogRead(INPIN1);
        val3 = analogRead(INPUT2);
        output1.showOut(false);
        Serial.print(val1);
        Serial.print(",");
        Serial.print(val2);
        Serial.print(",");
        Serial.print(val3);
        Serial.print(",");
        Serial.print(Corx.cor);
        Serial.print(",");
        Serial.print(Cory.cor);
        Serial.print(",");
        Serial.print(Corz.cor);
        Serial.print("\n");
        delay(50);
        // 二次関数とか
        // 同時にいろいろ
    }
    Serial.println("\t");
}
void loop()
{
}