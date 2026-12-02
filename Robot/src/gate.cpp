#include "gate.h"

void setupGate()
{
    pinMode(GATEPIN, OUTPUT);
    // this is high to constantly let current through cause idgaf about that switch
    digitalWrite(GATEPIN, HIGH);
}