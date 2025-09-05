#include "graph.h"

void reduce_graph_to_sat(graph g, int k){
    // Implementation of the graph to SAT reduction
    // This is a placeholder for the actual implementation
    vector<vector<int>> clauses;

    for(int i = 0; i < g.vertices; i++){
        vector<int> clause1;
        for(int j = 0; j < k; j++){
            clause1.push_back(i * k + j + 1);
            
            for(int m = j + 1; m < k; m++){
                vector<int> clause2;
                
                clause2.push_back(-(i * k + j + 1));
                clause2.push_back(-(i * k + m + 1));
                clauses.push_back(clause2);
            }
        }

        clauses.push_back(clause1);

        for(int neighbor : g.adj[i]){
            for(int j = 0; j < k; j++){
                vector<int> clause3;
                clause3.push_back(-(i * k + j + 1));
                clause3.push_back(-(neighbor * k + j + 1));
                clauses.push_back(clause3);
            }
        }
    }

    int num_vertices = g.vertices;

    vector<int> assignment = iterative_repair(clauses, g.vertices * k, clauses.size());

    cout << "---------------" << "Final Coloring:" << endl;

    vector<int> coloring(num_vertices, -1);

    for(int v = 0; v < num_vertices; v++){
        for(int c = 0; c < k; c++){
            int var_id = v * k + c + 1;  // 1-based
            if(assignment[var_id]){     // if this literal is True
                coloring[v] = c;        // assign color c to vertex v
                cout << "Vertex " << v << " is assigned color " << c << endl;
                break;
            }
        }
    }
}

void generate_complex_graph() {
    graph g;
    g.vertices = 7;
    g.adj = vector<vector<int>>(7, vector<int>());

    // Vertex 0
    g.adj[0].push_back(1);
    g.adj[0].push_back(2);
    g.adj[0].push_back(3);

    // Vertex 1
    g.adj[1].push_back(0);
    g.adj[1].push_back(2);
    g.adj[1].push_back(4);

    // Vertex 2
    g.adj[2].push_back(0);
    g.adj[2].push_back(1);
    g.adj[2].push_back(3);
    g.adj[2].push_back(5);

    // Vertex 3
    g.adj[3].push_back(0);
    g.adj[3].push_back(2);
    g.adj[3].push_back(4);
    g.adj[3].push_back(6);

    // Vertex 4
    g.adj[4].push_back(1);
    g.adj[4].push_back(3);
    g.adj[4].push_back(5);

    // Vertex 5
    g.adj[5].push_back(2);
    g.adj[5].push_back(4);
    g.adj[5].push_back(6);

    // Vertex 6
    g.adj[6].push_back(3);
    g.adj[6].push_back(5);

    int k = 3; // Try coloring with 3 colors

    reduce_graph_to_sat(g, k);
}

int main() {
    generate_complex_graph();
    return 0;
}