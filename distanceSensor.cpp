#include <iostream>
#include <memory>

class DistanceSensor{
    public:
        virtual double readDistance() = 0;
        virtual ~DistanceSensor(){}
};

class UltrasonicSensor : public DistanceSensor {
    public:
        double readDistance() override {
            std::cout<<"[ULTRASONIC] is firing!!!!!"<<std::endl;
            return 4.8;
        }

};

class LidarSensor : public DistanceSensor{
    public:
        double readDistance() override {
            std::cout<<"[LIDAR] is firing!!!"<<std::endl;
            return 4.6;
        }

};


int main() {
    DistanceSensor* currentSensorPointer = nullptr;
    std::cout<<"First lets load Ultrasoinc sensor!"<<std::endl;
    currentSensorPointer = new UltrasonicSensor;
    std::cout<<"Printing the sensor reading of UltrasonicSensor "<< currentSensorPointer->readDistance() << std::endl;
    delete currentSensorPointer;


    //DistanceSensor* currentSensorPointer = nullptr;   we cannot redifine the same variable again n again in the same function!
    std::cout<<"First lets load Ultrasoinc sensor!"<<std::endl;
    currentSensorPointer = new LidarSensor;
    std::cout<<"Printing the sensor reading of UltrasonicSensor "<< currentSensorPointer->readDistance() << std::endl;
    delete currentSensorPointer;
    
    return 0;
}