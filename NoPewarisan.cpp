#include <iostream>
using namespace std;

class baseClass final{
public:
    virtual void perkenalan() final{
        cout << "Hallo saya Function dari base class";
    }
};

class baseClass1 {
public:
    virtual void perkenalan1() final{
        cout << "Hallo saya Function dari base class";
    }
};
