#ifndef ZONE
#define ZONE


#include <string>
#include <vector>

#include <memory>


using namespace std;

/*
This is the zone class. It will store the properties of a zone cell.
R represents a residential zone
I represents an industrial zone
C represents a commercial zone
- represents a road
T represents a powerline
# represents a powerline over a road
P represents a power plant

The zone class has its type, population, pollution, and goods.

*/

// Defining zone as Base Class and deriving other classes from it for easier feature addition and implementation

class zone // Base Class
{
    public:
        zone(); // Base class Constructor
        zone(string name);

        virtual ~zone();

        // These are the basic property of a zone type.
        
        string type;
        int pollution;
        int count;
     
    // This must be overwritten in each derived class
    virtual void derivedClassIdentifier ();

    virtual int getPopulation();
    virtual int getGoods();
    virtual int getJob();

    virtual void setPopulation(int val);
    virtual void setGoods(int val);
    virtual void setJob(int val);


    zone operator+ (const zone& other);
    virtual unique_ptr<zone> operator+ (const unique_ptr<zone>& other);
    virtual unique_ptr<zone> clone();
};



#endif