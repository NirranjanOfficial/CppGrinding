//Robotmover

#include<iostream>
#include<memory>

class RobotTracker{
    protected:
        float posx;
    public:
        // RobotTracker(double posx){
        //     this->posx = posx;
        // }
        
        RobotTracker(){
            this->posx = posx = 0.0;

        }

        void frwd(double distance){
            posx += distance;
        }

        void posprint(){
            std::cout<<"Current position is: "<<posx<<std::endl;
            //return posx;
        }
};

int main(){
    //RobotTracker mover(0.0);
    RobotTracker mover;
    std::cout<<"Lets move our mover"<<std::endl;
    mover.posprint();
    mover.frwd(10.0);
    mover.posprint();
    return 0;
}