#include "zone.h"
#include "simulation.h"

#include <vector>
#include <stdexcept>
#include <string>
#include <iostream>

#include <memory>




zone::zone()
{
    type = "";
    pollution = 0;
    count = 0;

};

zone::zone(string name)
{
    type = name;
    pollution = 0;
    count = 0;
}

zone::~zone()
{
    // Does nothing because there is no pointer in member variable
}

zone zone::operator+ (const zone& other)
{
    if (this->type != other.type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + this->type + " Type RHS: " + this->type);
    }

    zone sum;
    sum.type = this->type;
    sum.pollution = this->pollution + other.pollution;
    sum.count = this->count + other.count;

    return sum;
}

void zone::derivedClassIdentifier() {/* This is the default virtual function for base classes. Must override this on derived classes. */}

int zone::getPopulation ()
{
    return 0;
}

int zone::getGoods()
{
    return 0;
}

int zone::getJob()
{
    return 0;
}


void zone::setPopulation(int val)
{
// Here, this function does nothing. This is just for updating values for derived classes
}
void zone::setGoods(int val){}
void zone::setJob(int val){}


unique_ptr<zone> zone::operator+ (const unique_ptr<zone>& other)
{
    if (other != nullptr && type != other->type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + type + " Type RHS: " + other->type);
    }

    unique_ptr<zone> sum = make_unique<zone>();

    zone* d = dynamic_cast<zone*>(other.get());

    if (d)
    {

        sum->type = type;
        sum->pollution = pollution + other->pollution;
        sum->count = count + other->count;


    }
    else
    {
        sum->type = type;
        sum->pollution = pollution;
        sum->count = count;

    }


    return sum;


}

unique_ptr<zone> zone::clone()
{
    return make_unique<zone>();
}