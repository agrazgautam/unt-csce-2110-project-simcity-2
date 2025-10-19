
#ifndef SIMULATION
#define SIMULATION

#include <string>
#include <vector>

using namespace std;

// This is the config class which stores the basic simulation configuration data.

class config
{
    public:

        config();
        string layout;
        int limit;
        int rate;
        int timestep;

};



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

        ~zone();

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
    virtual zone* operator+ (zone* other);
    virtual zone* clone();
};


class commercial : public zone
{
    public:
    commercial();
    ~commercial();
    int population;
    int goods;
    int job;

    void derivedClassIdentifier () override;

    int getPopulation() override;
    int getGoods() override;
    int getJob() override;


    void setPopulation(int val) override;
    void setGoods(int val) override;
    void setJob(int val) override;

    commercial operator+ (const commercial& other);

    zone* operator+ (zone* other) override;

    zone* clone() override;
};


class industrial : public zone
{
    public:
    industrial();
    ~industrial();
    int population;
    int goods;
    int job;

    /*
        The industrial population provides goods to the commercial zones, at a rate of one good per population
        Only industrial type produces pollution. But it spreades across.
    */

    void derivedClassIdentifier () override;

    int getPopulation() override;
    int getGoods() override;
    int getJob() override;

    void setPopulation(int val) override;
    void setGoods(int val) override;
    void setJob(int val) override;

    industrial operator+ (const industrial& other);

    zone* operator+ (zone* other) override;

    zone* clone() override;
};


class residential : public zone
{
    public:
    residential();
    ~residential();
    int population;
    int job;

    void derivedClassIdentifier () override;

    residential operator+ (const residential& other);

    int getPopulation() override;
    int getJob() override;

    void setPopulation(int val) override;
    void setJob(int val) override;

    zone* operator+ (zone* other) override;

    zone* clone() override;
};


/**********************************************************************************************************************************************************/


struct position
{   
    position();
    int row, col;
};


position largest(const vector<vector<zone*>>& grid, const string& type); // It will return the position of the first largest value.


zone* available(const vector<vector<zone*>>& grid, const string& type);


zone* adjacent(const vector<vector<zone*>>& grid, const position& cell, const string& type);

zone* selectRegion(const vector<vector<zone*>>& grid, const position& cell, const string& type);

position largestAdjacent(const vector<vector<zone*>>& grid, const string& type); // Returns the position of the largest adjacent total population


void updatePollution(vector<vector<zone*>>& grid, const position& cell);

void updateAvailableZone(vector<vector<zone*>>& grid, zone* cell, const string& type);

string capitalizeString(const string text);

string whiteSpaceString(const string text);

#endif