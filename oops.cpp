#include<iostream>
#include<string>
#include<vector>
class Human{
    public:
        int age;
        char gender;
        std::string name;
};

int main(){
    Human p, p1;
    p.age = 12;
    p.gender = 'M';
    p.name = "James";


    p1.age = 21;
    p1.gender = 'F';
    p1.name = "Sato";

    std::cout<<"HI I'm "<<p.name<<" and I'm around "<<p.age<<" and i guess fall under "<<p.gender<<std::endl;
    std::cout<<"HI I'm "<<p1.name<<" and I'm around "<<p1.age<<" and i guess fall under "<<p1.gender<<std::endl;

    std::vector<int> v1 = {1,2,3,4};
    std::vector<char> v2;
    std::cout<<v1.size(); 
    std::cout<<v1.capacity();
    std::cout<<sizeof(v2)<<std::endl;


    return 0;
}