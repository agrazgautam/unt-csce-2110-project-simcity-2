#ifndef COMMERCIAL
#define COMMERCIAL

#include "simulation.h"
#include "zone.h"
#include <vector>
#include <memory>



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

    unique_ptr<zone> operator+ (const unique_ptr<zone>& other) override;

    unique_ptr<zone> clone() override;
};



void updateCommercial(vector<vector<zone*>>& grid, bool& state); // uses the original grid to make changes through pass by reference

void updateCommercialCondition(vector<vector<zone*>>& grid, const position& cell, bool& state);

#endif
