#include<iostream>
#include<algorithm>
#include<cmath>
#include<memory>
#include<string>
#include<vector>
// #include<unique_ptr>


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
            name = "Shoulder";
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

// Class to define a vector of joints
class RobotArm
{
    public:

        // declaring a unique_ptr and other variables
        std::unique_ptr<std::vector<Joint>> joints;

        // constructor
        RobotArm()
        {
            joints = std::make_unique<std::vector<Joint>>();
        };

        // parameterized constructor
        RobotArm(std::vector<Joint> j){
            joints = std::make_unique<std::vector<Joint>>(j);
        };


        // Print arm state function
        void printArmState()
        {
            for (Joint& j: *joints){
                j.printState();

            } ;
        };

};


int main(){

    RobotArm Arm_info; // default call
    Arm_info.printArmState();
    std::cout<<std::endl; //new line
    std::cout<<"-------------------------------------------"<<std::endl;
    std::cout<<std::endl; //new line
    // building vector
    std::vector<Joint> joints ={
        Joint("shoulder",0.0,0.0,10.0),
        Joint("elbow",1.2,0.5,10.0),
        Joint("Wrist",3.14,1.0,15.0),
    };

    RobotArm Arm_info1(joints); // call info for following joints names
    Arm_info1.printArmState();
}