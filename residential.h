#ifndef RESIDENTIAL
#define RESIDENTIAL

#include "simulation.h"
#include "zone.h"
#include "commercial.h"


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

    unique_ptr<zone> operator+ (const unique_ptr<zone>& other) override;

    unique_ptr<zone> clone() override;
};

void updateResidential(vector<vector<zone*>>& grid, bool& state); // uses the original grid to make changes through pass by reference

void updateResidentialCondition(vector<vector<zone*>>& grid, const position& cell, bool& state);

#endif