
#ifndef SIMULATION
#define SIMULATION


#include "zone.h"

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