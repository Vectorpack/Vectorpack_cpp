#ifndef VECTORPACK_INSTANCE_HPP
#define VECTORPACK_INSTANCE_HPP

#include "item.hpp"

#include <vector>

namespace vectorpack {
class Instance
{
public:
    Instance(const std::string instance_name,
             const std::string& filename,
             const bool shuffle_items = true,
             const bool with_conflicts = false);

    virtual ~Instance();

    const std::string& getName() const;
    const int getDimensions() const;
    const int getNbItems() const;
    const SizeList& getBinCapacities() const;
    const ItemList& getItems() const;
    const bool getItemsShuffled() const;
    const bool getWithConflicts() const;
    const std::vector<std::vector<int>>& getAdjacencyList() const;
    friend void retrieveSizeLists(Instance* instance, std::string resource_str, SizeList& sizes, 
                                    FloatList& norm_sizes, int item_id, bool with_conflicts);
private:
    const std::string name;    // The instance name
    const bool items_shuffled; // Whether the items were shuffled
    int nb_items;              // The number of items
    int dimensions;            // The number of dimensions
    bool with_conflicts;       // Whether to take conflict constraints into consideration

    std::vector<std::vector<int>> adjacency_list; // Adjacency lists for explicit conflicts of BPPC instances
    SizeList capacity_list;// The list of bin capacities
    ItemList item_list;   // The list of Items of this instance
};

SizeList retrieveCapacityList(std::string resource_str);
void retrieveSizeLists(Instance* instance, std::string resource_str, SizeList& sizes,
                        FloatList& norm_sizes, int item_id, bool with_conflicts);

} // namespace vectorpack
#endif // VECTORPACK_INSTANCE_HPP
