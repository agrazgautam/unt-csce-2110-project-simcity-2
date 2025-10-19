#include "simulation.h"
#include <vector>
#include <stdexcept>
#include <string>
#include <iostream>

using namespace std;


config::config()
{
    layout = "";
    limit = -1;
    rate = -1;
    timestep = -1;

};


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


zone* zone::operator+ (zone* other)
{
    if (other != nullptr && type != other->type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + type + " Type RHS: " + other->type);
    }

    zone* sum = new zone();

    zone* d = dynamic_cast<zone*>(other);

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

zone* zone::clone()
{
    return new zone();
}







commercial::commercial() : zone("C") // calling zone constructor
{
    population = 0;
    goods = 0;
    job = 0;

}

commercial::~commercial()
{

}

commercial commercial::operator+ (const commercial& other)
{
    if (this->type != other.type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + this->type + " Type RHS: " + this->type);
    }

    zone sumBase;
    commercial sum;
    sumBase = zone::operator+(other);

    sum.type = this->type;
    sum.pollution = sumBase.pollution;
    sum.count = sumBase.count;

    sum.population = this->population + other.population;
    sum.goods = this->goods + other.goods;
    sum.job = this->job + other.job;

    return sum;

}

void commercial::derivedClassIdentifier () {/* This is just for identifying derived classes during runtime */}


int commercial::getPopulation()
{
    return population;
}

int commercial::getGoods()
{
    return goods;
}

int commercial::getJob()
{
    return job;
}


void commercial::setPopulation(int val)
{
    population = val;
}

void commercial::setGoods(int val)
{
    goods = val;
}

void commercial::setJob(int val)
{
    job = val;
}


zone* commercial::operator+ (zone* other)
{
    if (other != nullptr && type != other->type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + type + " Type RHS: " + other->type);
    }

    commercial* sum = new commercial();

    sum->type = type;

    

    commercial* d = dynamic_cast<commercial*>(other);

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


zone* commercial::clone()
{
    return new commercial();
}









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



zone* industrial::operator+ (zone* other)
{
    if (other != nullptr && type != other->type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + type + " Type RHS: " + other->type);
    }

    industrial* sum = new industrial();
    sum->type = type;


    industrial* d = dynamic_cast<industrial*>(other);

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


zone* industrial::clone()
{
    return new industrial();
}










residential::residential() : zone("R")
{
    population = 0;
    job = 0;
}

residential::~residential()
{

}

residential residential::operator+ (const residential& other)
{
    if (this->type != other.type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + this->type + " Type RHS: " + this->type);
    }

    zone sumBase;
    residential sum;
    sumBase = zone::operator+(other);

    sum.type = this->type;
    sum.pollution = sumBase.pollution;
    sum.count = sumBase.count;

    sum.population = this->population + other.population;
    sum.job = this->job + other.job;

    return sum;

}

void residential::derivedClassIdentifier () {/* This is just for identifying derived classes during runtime */}

int residential::getPopulation()
{
    return population;
}

int residential::getJob()
{
    return job;
}



void residential::setPopulation(int val)
{
    population = val;
}


void residential::setJob(int val)
{
    job = val;
}



zone* residential::operator+ (zone* other)
{
    if (other != nullptr && type != other->type)
    {
        throw invalid_argument("The type must match for adding. Type LHS: " + type + " Type RHS: " + other->type);
    }

    residential* sum = new residential();
    sum->type = type;


    residential* d = dynamic_cast<residential*>(other);

    if (d)
    {
        sum->pollution = pollution + other->pollution;
        sum->count = count + other->count;
        sum->population = population + d->population;
        sum->job = job + d->job;


        return sum;       
    }
    else
    {
        sum->pollution = pollution;
        sum->count = count;
        sum->population = population;
        sum->job = job;


        return sum;

    }
    
    return sum;

}



zone* residential::clone()
{
    return new residential();
}





/************************************************************************************************************************************************************************************************/


position::position()
{
    row = -1;
    col = -1;    
};



// This function will return the x,y coordinate of the largest value. If the value is 0 or the type does not exist, it will return negative.
position largest(const vector<vector<zone*>>& grid, const string& type)
{
    position cell;
    int largest = 0;

    for (size_t row = 0; row < grid.size(); row++)
    {
        for (size_t col = 0; col < grid.at(row).size(); col++)
        {
            if ( grid.at(row).at(col)->type == type )
            {
                if ((grid.at(row).at(col)->getPopulation() > 0 )&& (grid.at(row).at(col)->getPopulation() > largest))
                {
                    cell.row = row;
                    cell.col = col;
                    largest = grid.at(row).at(col)->getPopulation();
                }
            }
        }
    }

    return cell;

}

zone* available(const vector<vector<zone*>>& grid, const string& type)
{
    zone* total = nullptr;
    //total->type = type;
    for (vector<vector<zone*>>::const_iterator row = grid.begin(); row != grid.end(); row++)
    {
        for (vector<zone*>::const_iterator cell = row->begin(); cell != row->end(); cell++)
        { 
            if ((*cell)->type == type)
            {   
                // The following condition can be used but unnecessary as operator + handles null cases during overloading
                // However, total must be after (*cell) as total will have cell's derived class
                // if (total == nullptr) {total = (*cell)->clone();}

                total = *(*cell) + total;

            }

        }
    }

    if (total == nullptr)
    {
        total = new zone();
    }

    return total;
}

// This function will return the total values of the adjacent cells from a given position
zone* adjacent(const vector<vector<zone*>>& grid, const position& cell, const string& type)
{
    zone* adjacentCell = nullptr;


    for (int row = (cell.row - 1); row <= (cell.row + 1); row++)
    {
        if ((row < 0) || (row > ( static_cast<int>(grid.size())-1 ))) {continue;}
        
        for (int col = (cell.col - 1); col <= (cell.col + 1); col++)
        {
            if ((col < 0) || ( col > (static_cast<int>(grid.at(row).size())-1) ) ) {continue;}

            if ((row == cell.row )&& (col == cell.col)){continue;}

            if (grid.at(row).at(col)->type == type)
            {
                adjacentCell = *(grid.at(row).at(col)) + adjacentCell;
            }

        }
    }

    if (adjacentCell == nullptr)
    {
        adjacentCell = new zone();
    }

    return adjacentCell;
}


// This function will return the x,y coordinate of the value with largest adjacent population. If the value is 0 or the type does not exist, it will return negative.
position largestAdjacent(const vector<vector<zone*>>& grid, const string& type)
{
    position cell, largestCell;
    int population = 0;
    zone* largestAdjacent = nullptr;

    for (size_t row = 0; row < grid.size(); row++)
    {
        cell.row = row;

        for (size_t col = 0; col < grid.at(row).size(); col++)
        {   
            cell.col = col;

            if (grid.at(row).at(col)->type == type)
            {
                largestAdjacent = adjacent(grid, cell, type);

                if (largestAdjacent != nullptr && largestAdjacent->getPopulation() > population)
                {
                    largestCell = cell;
                }

            }

        }
    }

    return largestCell;


}

// This function will update the pollution of adjacent cells for a given position
void updatePollution(vector<vector<zone*>>& grid, const position& cell)
{   
    int pollution = grid.at(cell.row).at(cell.col)->pollution;

    for (int row = (cell.row - 1); row <= (cell.row + 1); row++)
    {
        if ((row < 0) || (row > (static_cast<int>(grid.size())-1) )) {continue;}
        
        for (int col = (cell.col - 1); col <= (cell.col + 1); col++)
        {
            if ((col < 0) || ( col > (static_cast<int>(grid.at(row).size())-1) ) ) {continue;}

            if ((row == cell.row) && (col == cell.col)){continue;}

            grid.at(row).at(col)->pollution = pollution -1;

            if (grid.at(row).at(col)->pollution < 0) {grid.at(row).at(col)->pollution = 0;}

        }
    }

    return;

}

// It willl update the values for available zones
void updateAvailableZone(vector<vector<zone*>>& grid, zone* cell, const string& type)
{

    for (size_t row = 0; row < grid.size(); row++)
    {

        for (size_t col = 0; col < grid.at(row).size(); col++)
        {   
            if ((cell->getPopulation() == 0) && (cell->pollution == 0) && (cell->getGoods() == 0) && (cell->getJob() == 0)) {return;}


            if (grid.at(row).at(col)->type == type)
            {

                if (grid.at(row).at(col)->getPopulation() + cell->getPopulation() < 0)
                {
    
                    cell->setPopulation(cell->getPopulation() + grid.at(row).at(col)->getPopulation());
                    grid.at(row).at(col)->setPopulation(0);
                }

                else
                {
                    grid.at(row).at(col)->setPopulation(grid.at(row).at(col)->getPopulation() + cell->getPopulation());
                    cell->setPopulation(0);

                }
                ///////////////////////////////////////////////////////////////


                if (grid.at(row).at(col)->pollution + cell->pollution < 0)
                {
    
                    cell->pollution = cell->pollution + grid.at(row).at(col)->pollution;
                    grid.at(row).at(col)->pollution = 0;
                }
                
                else
                {
                    grid.at(row).at(col)->pollution = grid.at(row).at(col)->pollution + cell->pollution;
                    cell->pollution = 0;

                }
                ///////////////////////////////////////////////////////////////////


                if (grid.at(row).at(col)->getGoods() + cell->getGoods() < 0)
                {
    
                    cell->setGoods(cell->getGoods() + grid.at(row).at(col)->getGoods());
                    grid.at(row).at(col)->setGoods(0);
                }
                
                else
                {
                    grid.at(row).at(col)->setGoods( grid.at(row).at(col)->getGoods() + cell->getGoods());
                    cell->setGoods(0);

                }
                ///////////////////////////////////////////////////////////////////



                if (grid.at(row).at(col)->getJob() + cell->getJob() < 0)
                {
    
                    cell->setJob( cell->getJob() + grid.at(row).at(col)->getJob());
                    grid.at(row).at(col)->setJob(0);
                }
                
                else
                {
                    grid.at(row).at(col)->setJob(grid.at(row).at(col)->getJob() + cell->getJob());
                    cell->setJob(0);

                }
                ///////////////////////////////////////////////



            }

        }
    }

    return;

}

// This function will return the total values of and adjacent region for a given position
zone* selectRegion(const vector<vector<zone*>>& grid, const position& cell, const string& type)
{

    zone* adjacentCell = nullptr;



    for (int row = (cell.row - 1); row <= (cell.row + 1); row++)
    {
        if ((row < 0) || (row > ( static_cast<int>(grid.size())-1 ))) {continue;}
        
        for (int col = (cell.col - 1); col <= (cell.col + 1); col++)
        {
            if ((col < 0) || ( col > (static_cast<int>(grid.at(row).size())-1) ) ) {continue;}

            if (grid.at(row).at(col)->type == type)
            {
                adjacentCell = *(grid.at(row).at(col)) + adjacentCell;
            }

        }
    }

    if (adjacentCell == nullptr)
    {
        adjacentCell = new zone();
    }

    return adjacentCell;


}


// This function is to capitalize a given string
string capitalizeString(const string text)
{
    string value = text;

    for (unsigned long int i = 0; i < text.length(); i++)
    {
        value[i] = toupper(text[i]);
    }

    return value;
}

string whiteSpaceString(const string text)
{
    string value = text;

    for (unsigned long int i = 0; i < text.length(); i++)
    {
        if (isspace(value[i]) || value[i] == '\0') {value[i] = ' ';}
    }

    return value;
}