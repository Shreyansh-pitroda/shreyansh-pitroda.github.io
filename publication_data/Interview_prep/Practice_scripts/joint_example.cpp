#include<iostream>
#include<cmath>


class Joint
{
    public:
        // initializing the variables
        std::string name;
        double position;
        double velocity;
        double max_torque;
        
        // Default constructor 
        Joint(){
            // default constructor values
            name = "Dummy joint";
            position = 0.0; // home position (rad)
            velocity = 0.0; // initial velocity (m/s)
            max_torque = 10; // max torque limits (Nm)
        };
            
        // parameterized constructor
        Joint(std::string n, double pos, double vel, double max_tor): name(n), position(pos),velocity(vel),max_torque(max_tor) {};

        double applyTorque(double torque){
            torque = std::max(std::min(torque,max_torque),-max_torque);
            std::cout<< "\n Torque limit exceeded." << "\n clamped torque value:" << torque << std::endl;
            return torque;
        };

        void printState(){
            std::cout<< "Joint: " << name << " | " << "pos:" << position << " | " << "vel:" << velocity << std::endl;
        };
};


int main(){
    Joint j1;
    j1.printState();

    Joint j2("Knee",0.5,1.2,10.0);
    j2.printState();
    j2.applyTorque(20);
};