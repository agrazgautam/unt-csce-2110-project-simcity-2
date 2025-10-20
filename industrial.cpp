#include "simulation.h"
#include "industrial.h"
#include "commercial.h"
#include "residential.h"
#include <vector>
#include <stdexcept>
#include <iostream>
#include <memory>


industrial::industrial() : zone("I")
{
    population = 0;
    goods = 0;
    job = 0;
}

industrial::~industrial()
{

}


industrial industrial::operator+ (const industrial& other)
{
    if (this->type != other.type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + this->type + " Type RHS: " + this->type);
    }

    zone sumBase;
    industrial sum;
    sumBase = zone::operator+(other);

    sum.type = this->type;
    sum.pollution = sumBase.pollution;
    sum.count = sumBase.count;

    sum.population = this->population + other.population;
    sum.goods = this->goods + other.goods;
    sum.job = this->job + other.job;

    return sum;

}

void industrial::derivedClassIdentifier () {/* This is just for identifying derived classes during runtime */}

int industrial::getPopulation()
{
    return population;
}

int industrial::getGoods()
{
    return goods;
}

int industrial::getJob()
{
    return job;
}


void industrial::setPopulation(int val)
{
    population = val;
}

void industrial::setGoods(int val)
{
    goods = val;
}

void industrial::setJob(int val)
{
    job = val;
}



unique_ptr<zone> industrial::operator+ (const unique_ptr<zone>& other)
{
    if (other != nullptr && type != other->type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + type + " Type RHS: " + other->type);
    }

    unique_ptr<industrial> sum = make_unique<industrial>();
    sum->type = type;


    industrial* d = dynamic_cast<industrial*>(other.get());

    if (d)
    {
        sum->pollution = pollution + other->pollution;
        sum->count = count + other->count;
        sum->population = population + d->population;
        sum->goods = goods + d->goods;
        sum->job = job + d->job;


        return sum;       
    }
    else
    {
        sum->pollution = pollution;
        sum->count = count;
        sum->population = population;
        sum->goods = goods;
        sum->job = job;


        return sum;

    }
    
    return sum;

}


unique_ptr<zone> industrial::clone()
{
    return make_unique<industrial>();
}





/*
Industrial

    If a cell has a population of 0, is adjacent to a powerline in the current time step, and there are at least 2 available workers, that cell’s population will increase by 1 in the next time step and the available workers are assigned to that job
    If a cell has a population of 0, is adjacent to at least one cell with a population of at least 1, and there are at least 2 available workers, that cell’s population will increase by 1 in the next time step and the available workers are assigned to that job
    If a cell has a population of 1, is adjacent to at least two cells with a population of at least 1, and there are at least 2 available workers, that cell’s population will increase by 1 in the next time step and the available workers are assigned to that job
    If a cell has a population of 2, is adjacent to at least four cells with a population of at least 2, and there are at least 2 available workers, that cell’s population will increase by 1 in the next time step and the available workers are assigned to that job
    A cell produces pollution equal to its population, and pollution spreads to all adjacent cells at a rate of one less unit of pollution per cell away from the source
    The industrial population provides goods to the commercial zones, at a rate of one good per population, but each good can only be sold at one commercial cell

*/

void updateIndustrial(vector<vector<zone*>>& grid, bool& state)
{   
    state = false;

    position largestCell = largest(grid, "I");
    position largestAdjacentCell = largestAdjacent(grid, "I");
    position cell;

    
    if (largestCell.row != -1)
    {
        updateIndustrialCondition(grid, largestCell, state);

    }

    if (state == true){return;}

    if (largestAdjacentCell.row != -1)
    {
        updateIndustrialCondition(grid, largestAdjacentCell, state);
    }

    if (state == true){return;}


    for (size_t row = 0; row < grid.size(); row++)
    {
        cell.row = row;

        for (size_t col = 0; col < grid.at(row).size(); col++)
        {   
            
            cell.col = col;

            if (grid.at(row).at(col)->type == "I")
            {
                updateIndustrialCondition(grid, cell, state);

                if (state == true){return;}

            }

        }
    }
    
    return;


}

// Update the values according to given instruction
void updateIndustrialCondition(vector<vector<zone*>>& grid, const position& cell, bool& state)
{   
    unique_ptr<zone> worker = available(grid, "R"); // Returns pointer to Residential class

    unique_ptr<zone> update = make_unique<residential>();
    update->type = "R";
    update->setJob(-worker->getJob());

    int population = grid.at(cell.row).at(cell.col)->getPopulation();

    switch (population)

    {
    case 0:
        if ((adjacent(grid, cell, "T")->count > 0 || adjacent(grid, cell, "#")->count > 0) && worker->getJob() >= 2)
        {
            state = true;
            grid.at(cell.row).at(cell.col)->setPopulation(grid.at(cell.row).at(cell.col)->getPopulation() + 1);
            grid.at(cell.row).at(cell.col)->pollution = grid.at(cell.row).at(cell.col)->pollution + 1;
            grid.at(cell.row).at(cell.col)->setJob(grid.at(cell.row).at(cell.col)->getJob() + worker->getJob());
            grid.at(cell.row).at(cell.col)->setGoods(grid.at(cell.row).at(cell.col)->getGoods() + 1);
            grid.at(cell.row).at(cell.col)->count = 1;

            updatePollution(grid, cell);

            updateAvailableZone(grid, update, "R");

            update.reset();
            worker.reset();

            return;

        }

        else if (adjacent(grid, cell, "I")->count >= 1 && adjacent(grid, cell, "I")->getPopulation() >= 1 && worker->getJob() >= 2)
        {
            state = true;
            grid.at(cell.row).at(cell.col)->setPopulation(grid.at(cell.row).at(cell.col)->getPopulation() + 1);
            grid.at(cell.row).at(cell.col)->pollution = grid.at(cell.row).at(cell.col)->pollution + 1;
            grid.at(cell.row).at(cell.col)->setJob(grid.at(cell.row).at(cell.col)->getJob() + worker->getJob());
            grid.at(cell.row).at(cell.col)->setGoods(grid.at(cell.row).at(cell.col)->getGoods() + 1);
            grid.at(cell.row).at(cell.col)->count = 1;

            updatePollution(grid, cell);

            updateAvailableZone(grid, update, "R");

            update.reset();
            worker.reset();

            return;

        }

    break;


    
    case 1:

        if (adjacent(grid, cell, "I")->count >= 2 && adjacent(grid, cell, "I")->getPopulation() >= 1 && worker->getJob() >= 2)
        {
            state = true;
            grid.at(cell.row).at(cell.col)->setPopulation(grid.at(cell.row).at(cell.col)->getPopulation() + 1);
            grid.at(cell.row).at(cell.col)->pollution = grid.at(cell.row).at(cell.col)->pollution + 1;
            grid.at(cell.row).at(cell.col)->setJob(grid.at(cell.row).at(cell.col)->getJob() + worker->getJob());
            grid.at(cell.row).at(cell.col)->setGoods(grid.at(cell.row).at(cell.col)->getGoods() + 1);
            grid.at(cell.row).at(cell.col)->count = 1;

            updatePollution(grid, cell);

            updateAvailableZone(grid, update, "R");

            update.reset();
            worker.reset();

            return;

        }

    break;


    case 2:

        if (adjacent(grid, cell, "I")->count >= 4 && adjacent(grid, cell, "I")->getPopulation() >= 2 && worker->getJob() >= 2)
        {
            state = true;
            grid.at(cell.row).at(cell.col)->setPopulation(grid.at(cell.row).at(cell.col)->getPopulation() + 1);
            grid.at(cell.row).at(cell.col)->pollution = grid.at(cell.row).at(cell.col)->pollution + 1;
            grid.at(cell.row).at(cell.col)->setJob(grid.at(cell.row).at(cell.col)->getJob() + worker->getJob());
            grid.at(cell.row).at(cell.col)->setGoods(grid.at(cell.row).at(cell.col)->getGoods() + 1);
            grid.at(cell.row).at(cell.col)->count = 1;

            updatePollution(grid, cell);

            updateAvailableZone(grid, update, "R");

            update.reset();
            worker.reset();

            return;

        }
    break;




    default:
    break;

    }

    update.reset();
    worker.reset();

    return;

}