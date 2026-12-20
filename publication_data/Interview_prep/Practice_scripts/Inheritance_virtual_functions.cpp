#include<iostream>
#include<cmath>
#include<algorithm>

// defining command namespace
using namespace std;

class Actuator
{
    public:
    // defining variables
    string name;
    double max_force;

    // constructor
    Actuator(){ 
        name = "Knee Joint"; // Default joint 
        max_force = 0;  // Default torque
        };

        // parameterization
        Actuator(string n, double f): name(n), max_force(f){}; 

        // virtual functions
        double applyForce(double force){
            cout<< "Actuator: " << name << " applying force: " << force << "N "<< endl;
            return force;
        };

        //virtual destructor
        void MotorActuator(double joint_force){
            double clamped_force;
            double applied_force = applyForce(joint_force);
            clamped_force = max(min(applied_force, max_force), -max_force);

            cout<< "Motor: "<<name<< " applying clamped force: "<< clamped_force<<endl; 
        };

        void ThrusterActuator(double thrust_force){
            double clamped_thrust_force;
            double applied_force = applyForce(thrust_force);
            clamped_thrust_force = max(min(applied_force, max_force), 0.0); // thruster cannot be negative
            
            cout<< "Thruster: " <<"applying force: " << clamped_thrust_force <<"N"<<endl;
        };
};


int main(){
double force = -20.0;
Actuator A1("elbow", 10);
cout<<endl;

cout<< "-----------------------------------------------------" <<endl;
A1.MotorActuator(force);
cout<<endl;

cout<< "-----------------------------------------------------" <<endl;
A1.ThrusterActuator(force);

};