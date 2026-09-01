#ifndef ACTUATOR_SERVICE_H
#define ACTUATOR_SERVICE_H


#include <Arduino.h>

#include "models/ActuatorState.h"


class ActuatorService
{


public:


    bool begin();


    void setLED(
        bool state
    );


    void setLASER(
        bool state
    );
    bool getLED() const;
    bool getLASER() const;

    Models::ActuatorState getState() const;



private:


    Models::ActuatorState state;


};


#endif