#include <output.h>
#include <PID.h>
#include <correction.h>
#include <string>
// クラス作りすぎじゃね

float val1;
float val2;
float val3;
uint8_t INPIN0 = 34;
uint8_t INPIN1 = 35;
uint8_t INPUT2 = 36;

using namespace output;
using namespace pid;
using namespace correction;

Output output1(32, 33, 25, 26);
PID PIDx(200.0, 20.0, 8.0e4, 0.0, 8.0e4/20.0 * 0.1);
PID PIDy(40.0, 20.0, 8.0e4, 0.0, 8.0e4/20.0 * 0.1);
PID PIDz(1200.0, 5.0, 2.0e4, 0.0, 8.0e4/20.0 * 0.1);
Correction Corx(1788.765730,0.010895,-0.005348,-0.017500,0.027084);
Correction Cory(1746.150346,-0.020950,-0.018692,0.005211,0.009948);
Correction Corz(1580.971920,-0.039068,-0.030135,-0.044385,-0.055798);

int i = 0;

float clamp(float x)
{
  if (x > 2048)
    return 2048;
  if (x < 0)
    return 0;
  return x;
}

void setup()
{
  Serial.begin(921600);
  output1.setup(15000, 11);
}

void loop()
{
  Corx.exec(output1.out);
  Cory.exec(output1.out);
  Corz.exec(output1.out);
  val1 = analogRead(INPIN0);
  val2 = analogRead(INPIN1);
  val3 = analogRead(INPUT2);
  PIDx.exec(val1 - Corx.cor);
  PIDy.exec(val2 - Cory.cor);
  PIDz.exec(val3 - Corz.cor);
  /*
  3 0
  2 1 ↓y
  ←x
  */
  // - PIDy.u -++-
  output1.out[0] = clamp(1024 + PIDx.u - PIDy.u + PIDz.u);
  output1.out[1] = clamp(1024 - PIDx.u - PIDy.u + PIDz.u);
  output1.out[2] = clamp(1024 - PIDx.u + PIDy.u + PIDz.u);
  output1.out[3] = clamp(1024 + PIDx.u + PIDy.u + PIDz.u);
  output1.output_exec();
  if (i == 500)
  {

    // Serial.print(">x:");
    // Serial.println(val1 - Corx.cor);
    // Serial.print(">y:");
    // Serial.println(val2 - Cory.cor);
    // Serial.print(">z:");
    // Serial.println(val3 - Corz.cor);
    // Serial.print(">ux:");
    // Serial.println(PIDx.u);
    // Serial.print(">uy:");
    // Serial.println(PIDy.u);
    // Serial.print(">uz:");
    // Serial.println(PIDz.u);
    // for (int i = 0; i<4; i++){
    //   Serial.print(">u" + String(i) + ":");
    //   Serial.println(output1.out[i]);
    // }
    i = 0;
  }
  i++;
  // Serial.print(">trajectory:");
  // Serial.print(val1);
  // Serial.print(":");
  // Serial.print(val2);
  // Serial.println("|xy");

  delayMicroseconds(100);
}