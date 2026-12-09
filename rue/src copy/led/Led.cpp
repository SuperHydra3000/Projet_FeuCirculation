// Auteur : 
// Charledmon Tremblay

#include "Led.h"

Led::Led(int pin, const char* name)
{
    _pin = pin;
    _name = name;
}

void Led::init()
{
    pinMode(_pin, OUTPUT);
    digitalWrite(_pin, LOW);
    _isOn = false;
    Serial.printf("LIGHT,%s,0\n", _name);
}

void Led::on()
{
    if (_isOn) return;
    digitalWrite(_pin, HIGH);
    _isOn = true;
    Serial.printf("Lumiere %s allumee\n", _name);
    Serial.printf("LIGHT,%s,1\n", _name);
}

void Led::off()
{
    if (!_isOn) return;
    digitalWrite(_pin, LOW);
    _isOn = false;
    Serial.printf("Lumiere %s eteinte\n", _name);
    Serial.printf("LIGHT,%s,0\n", _name);
}

const char* Led::getName()
{
    return _name;
}
