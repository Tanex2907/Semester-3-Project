#include "gate.h"

void setupGate()
{
    pinMode(GATEPIN, OUTPUT);
    digitalWrite(GATEPIN, HIGH);
}