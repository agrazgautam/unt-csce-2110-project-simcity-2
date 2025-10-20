#ifndef INDUSTRIAL
#define INDUSTRIAL

#include "simulation.h"
#include "zone.h"
#include "commercial.h"
#include "residential.h"
#include <memory>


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

    unique_ptr<zone> operator+ (const unique_ptr<zone>& other) override;

    unique_ptr<zone> clone() override;
};


void updateIndustrial(vector<vector<zone*>>& grid, bool& state); // uses the original grid to make changes through pass by reference

void updateIndustrialCondition(vector<vector<zone*>>& grid, const position& cell, bool& state);


#endif