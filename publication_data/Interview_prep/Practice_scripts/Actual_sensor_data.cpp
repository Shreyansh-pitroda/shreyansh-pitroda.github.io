#include<iostream>

using namespace std;

//template<int N>

class SensorData{
    public:

        // Defining the variables
        double imu_accel[3];
        double joint_angle[6];
        double timestamp;

        // constructor
        SensorData(){
            for(int i=0; i < 3;i++ ) imu_accel[i] = 0.0;
            for(int i=0; i < 6;i++ ) joint_angle[i] = 0.0;
            timestamp = 0;
        };

        void printData(){
        cout << "Timestamp: " << timestamp << endl;
        cout << "IMU: ";
        for(int i = 0; i < 3; i++) cout << imu_accel[i] << " ";
        cout << endl;
        cout << "Joints: ";
        for(int i = 0; i < 6; i++) cout << joint_angle[i] << " ";
        cout << endl;
    };


};


class SensorBuffer{
    public:
        // defining variables
        SensorData buffer[100];

        int n;
        int head;
        int tail;
        int count;
        
        // constructor
        SensorBuffer(): n(100), head(0), tail(0), count(0) {};

        // parameterization
        SensorBuffer(int cap): n(cap), head(0), tail(0), count(0) {};

        bool isFull(){
            return count == n;
        };

        void push(SensorData data){
            buffer[head] = data;
            head = (head + 1) % n;
            if (count < n){
                count++;
            } else {
                tail = (tail + 1) % n;
            };
        };

        SensorData getLatest(){
            if (count == 0) return SensorData();
            int latest = (head - 1 + n) % n;
            return buffer[latest];
        };
};


int main() {
    SensorBuffer buf(5);

    SensorData s1;
    s1.timestamp = 1.0;
    s1.imu_accel[0] = 5.8;

    SensorData s2;
    s2.timestamp = 2.0;
    s2.imu_accel[0] = 6.9;

    buf.push(s1);
    buf.push(s2);

    SensorData latest = buf.getLatest();
    latest.printData();  // should print s2
};