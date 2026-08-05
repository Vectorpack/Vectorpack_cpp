#include "instance.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm> // For std::shuffle
#include <random> // For the random generator

using namespace std;
using namespace vectorpack;

auto RANDOM_SEED = 23; // For deterministic shuffles

Instance::Instance(const std::string instance_name,
                   const std::string& filename,
                   const bool shuffle_items,
                   bool with_conflicts):
    name(instance_name),
    items_shuffled(shuffle_items),
    with_conflicts(with_conflicts)
{
    ifstream ifile(filename.c_str());
    if(!ifile.is_open())
    {
        string s = "Could not open instance file " + filename;
        throw runtime_error(s);
    }
    try {
        string line;

        // Retrieve the number of dimensions
        getline(ifile, line);
        this->dimensions = stoi(line);

        // Retrieve the list of bin capacities
        getline(ifile, line);
        this->capacity_list = retrieveCapacityList(line);

        if (this->capacity_list.size() != this->dimensions)
        {
            std::string err("Bin capacity list does not have the required dimension! Found " + to_string(this->capacity_list.size()) + " but given d=" + to_string(this->dimensions));
            throw runtime_error(err);
        }

        // Retrieve number of items
        getline(ifile, line);
        this->nb_items = stoi(line);

        // Retrieve the item list
        item_list.reserve(this->nb_items);
        
        // Resize the adjacency vector
        if (with_conflicts)
        {
            adjacency_list.resize(nb_items);
        }

        // For each row create one Item
        for(int internal_id = 0; internal_id < this->nb_items; internal_id++)
        {
            getline(ifile, line);
            SizeList sizes;
            FloatList norm_sizes;
            retrieveSizeLists(this, line, sizes, norm_sizes, internal_id, with_conflicts);

            if (sizes.size() != this->dimensions)
            {
                std::string err("Size list of item " + to_string(internal_id) + " does not have the required dimension! Found " + to_string(sizes.size()) + " but given d=" + to_string(this->dimensions));
                throw runtime_error(err);
            }

            item_list.push_back(new Item(internal_id, sizes, norm_sizes));
        }

        // If needed, shuffle the list of items
        // Just to break optimality on handcrafted instances (such as Falkenauer's triplets)
        if (shuffle_items)
        {
            std::shuffle(item_list.begin(), item_list.end(), std::default_random_engine(RANDOM_SEED));
        }
    }
    catch (exception& e)
    {
        string s = "Problem while loading instance file " + filename + ": " + e.what();
        throw runtime_error(s);
    }
}


Instance::~Instance()
{
    for (Item* item : item_list)
    {
        if (item != nullptr)
        {
            delete item;
        }
    }
}

const std::string& Instance::getName() const
{
    return name;
}

const int Instance::getDimensions() const
{
    return dimensions;
}

const int Instance::getNbItems() const
{
    return nb_items;
}

const SizeList& Instance::getBinCapacities() const
{
    return capacity_list;
}

const ItemList& Instance::getItems() const
{
    return item_list;
}

const bool Instance::getItemsShuffled() const
{
    return items_shuffled;
}

const bool Instance::getWithConflicts() const 
{
    return with_conflicts;
}

const std::vector<std::vector<int>>& Instance::getAdjacencyList() const
{
    return adjacency_list;
}

SizeList vectorpack::retrieveCapacityList(std::string resource_str)
{
    SizeList vect;
    int val;
    std::string str_val;
    std::istringstream splitStream(resource_str);

    while(std::getline(splitStream, str_val, ' '))
    {
        val = std::stoi(str_val);
        vect.push_back(val);
    }
    return vect;
}

void vectorpack::retrieveSizeLists(Instance* instance, std::string resource_str,
                       SizeList& sizes, FloatList& norm_sizes, int item_id, bool with_conflicts)
{
    int val;
    std::string str_val;
    std::istringstream splitStream(resource_str);

    int d = (int)instance->capacity_list.size();
    sizes.reserve(d);
    norm_sizes.reserve(d);

    int value;
    // Read sizes
    for (int i = 0; (i < d) and (splitStream.good()); i++) {
        splitStream >> value;

        sizes.push_back(value);
        norm_sizes.push_back((float)value / (float)instance->capacity_list[i]);
    }

    // Omit b_i value (the multiplicity value for CSP problems)
    splitStream >> value;

    // Read list of conflicts if with_conflicts is true
    if (with_conflicts) 
    {
        int conflict_id;
        while (splitStream >> conflict_id) 
        {
            instance->adjacency_list.at(item_id).push_back(conflict_id);
            instance->adjacency_list.at(conflict_id).push_back(item_id); // For conflicts symmetry
        }
    }
}
