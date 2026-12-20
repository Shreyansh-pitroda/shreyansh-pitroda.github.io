#include <iostream>
#include <algorithm>


void clampTorque(double& torque, double max_value, double min_value)
{
    torque = std::max(std::min(torque,max_value),min_value);
}


int main()
{
    double torque = 15.0;
    double max_torque_value = 10.0;
    double min_torque_value = -5.0;

    clampTorque(torque, max_torque_value, min_torque_value);

    std::cout << "Clamped Torque: " << torque << std::endl;
    return 0;

}

