#pragma once
#ifndef ACTUATOR_STATE_H
#define ACTUATOR_STATE_H


namespace Models
{

struct ActuatorState
{

    bool led = false;

    bool laser = false;

    int servoAngle = 0;

};


}


#endif