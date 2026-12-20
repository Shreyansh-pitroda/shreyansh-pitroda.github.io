#include<iostream>
#include<algorithm>
#include<cmath>
#include<memory>
#include<string>
#include<vector>
#include<ctime>
#include<cstdlib>

// Class for joint info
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

class createRandomValue
{
    public:
        createRandomValue(){
            srand(static_cast<unsigned int>(time(0)));
        };

        double GenerateRandomValue(){
            return (rand() % 100) / 100.0;
        };
};

// class to define the robot states
class RobotStateInfo
{
    public:
        createRandomValue rn1;
        createRandomValue rn2;
        createRandomValue rn3;

        std::vector<Joint> joints;

        RobotStateInfo()
        {
            // Defining a list of Joint vector (This will most run realtime and minic data from robot)
            joints ={
                Joint("shoulderFrontal",rn1.GenerateRandomValue(),rn2.GenerateRandomValue(),rn3.GenerateRandomValue()),
                Joint("shoulderSagittal",0.2,0.0,10.0),
                Joint("elbow",0.0,0.0,20.0),
                Joint("Wrist",3.14,1.0,15.0),
                Joint("Finger",0.0,0.0,30.0),
                Joint("Thumb",3.14,1.0,15.0),
            };
    };
    
};

class RobotArmInfo
{
    public:
        // declaring a vector
        // std::unique_ptr<std::vector<Joint>> joints;

        // declaring a string
        std::string j_id;

        // constructor
        RobotArmInfo()
        {
            j_id = "null";
        };

        // declaring joint variable
        RobotStateInfo RobotJoints;

        // variable assignment
        RobotArmInfo(std::string st): j_id(st){};

    void printJointInfo(){
        auto it = std::find_if(RobotJoints.joints.begin(),
                                RobotJoints.joints.end(),
                                 [&](const Joint& j){
                                    return j.name == j_id;
                                 });

        if(it != RobotJoints.joints.end()){
                 it->printState();
                } else{
                    std::cout<< "Joint " << j_id << " not found." << std::endl;
            };
    };

};


int main(){
    std::cout<<std::endl; //new line
    std::cout<<"-------------------------------------------"<<std::endl;
    std::cout<<std::endl; //new line
    
    RobotArmInfo info; //default call
    info.printJointInfo();
    
    std::cout<<std::endl; //new line
    std::cout<<"-------------------------------------------"<<std::endl;
    std::cout<<std::endl; //new line
    
    std::string st = "elbow";
    RobotArmInfo info2(st);
    info2.printJointInfo();

    std::cout<<std::endl; //new line
    std::cout<<"-------------------------------------------"<<std::endl;
    std::cout<<std::endl; //new line

};