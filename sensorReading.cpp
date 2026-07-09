//Sensor reading loading...

#include<iostream>

class SensorReading{
    private:
        double readings[3];
        int index;

    public:
        //constructor is here
        SensorReading(){
            //this->readings[3] = readings[3];
            index = 0;

            for(int i = 0; i<3; i++) 
            {
                readings[i] = 0.0;
            }
            
        }
        
        void readingsprinter(double value) //callback function similar to ROS2
        {
            readings[index] = value;
            index++;
            //std::cout<<"The current readings includes: " << readings << std::endl; cannot be done in cpp because it retur the address of the arry
            if (index==3){
                index = 0;
            }
                
        }

        void filtersValue(){
            double sum = 0.0;
            for(int i = 0; i<(sizeof(readings)/sizeof(readings[0])); i++) //sizeof(arr) retrns 3*4 ie the bytes occupied by double so we divide by sizeof(arr[0])
             {
                sum += readings[i];
            }

            double avg = sum/3;
            
            std::cout<<"The average value of the distance: "<< avg << std::endl;
        }

};

int main(){
    SensorReading sensor;
    sensor.readingsprinter(40.0);
    sensor.readingsprinter(40.0);
    sensor.readingsprinter(40.0);

    sensor.filtersValue();
    
    return 0;
}