#include <vector>
#include <SFML/Graphics.hpp>
#include "solver.h"
using namespace std; 

// Represents a node in the graph
struct Node {
    int id;
    sf::CircleShape circle;
    sf::Text label; // May be empty if font not loaded
};

// Represents a directed edge by storing the indices of the 'from' and 'to' nodes
struct Edge {
    int from;
    int to;
};

struct graph
{
    int vertices;
    vector<vector<int>> adj;
};

void reduce_graph_to_sat(graph g, int k, vector<int>& nodeColors);