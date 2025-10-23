#include "graph.h"

bool reduce_graph_to_sat(graph g, int k, std::vector<int>& coloring_result){
    std::vector<std::vector<int>> clauses;
    coloring_result.assign(g.vertices, -1); // Clear previous results

    if (k <= 0) {
        std::cerr << "Number of colors (k) must be positive." << std::endl;
        return false;
    }

    // --- Clause Generation (same as your logic) ---
    for(int i = 0; i < g.vertices; i++){
        std::vector<int> clause1;
        for(int j = 0; j < k; j++){
            clause1.push_back(i * k + j + 1);
            // for(int m = j + 1; m < k; m++){
            //     std::vector<int> clause2;
            //     clause2.push_back(-(i * k + j + 1));
            //     clause2.push_back(-(i * k + m + 1));
            //     clauses.push_back(clause2);
            // }
        }
        clauses.push_back(clause1);
    }
    for(int i = 0; i < g.vertices; i++) {
        for(int neighbor : g.adj[i]){
            if (i < neighbor) { // Avoid duplicate edge constraints
                for(int j = 0; j < k; j++){
                    std::vector<int> clause3;
                    clause3.push_back(-(i * k + j + 1));
                    clause3.push_back(-(neighbor * k + j + 1));
                    clauses.push_back(clause3);
                }
            }
        }
    }
    
    std::vector<int> assignment = backtrack_sat_solver(clauses, g.vertices * k, clauses.size());

    if(assignment.empty()){
        return false;
    }

    // std::cout << "---------------" << "Final Coloring:" << std::endl;

    for(int v = 0; v < g.vertices; v++){
        for(int c = 0; c < k; c++){
            int var_id = v * k + c;

            if(var_id < assignment.size() && assignment[var_id]){
                coloring_result[v] = c;
                // std::cout << "Vertex " << v << " is assigned color " << c << std::endl;
                break;
            }
        }
    }

    return true;
}