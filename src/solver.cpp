#include "solver.h"
using namespace std;

int count_satisfied_clauses(vector<vector<int>> clauses, vector<int> assignment){
    int counter = 0;
    
    for(vector<int> clause : clauses){
        for(int literal : clause){
            if(literal < 0 && assignment[-literal - 1] == 0){
                // cout << "Clause " << counter + 1 << " is satisfied Using literal: " << -literal << " With this assigments: " << assignment[-literal - 1] << endl;
                counter++;
                break;
            } else if(literal > 0 && assignment[literal - 1] == 1){
                // cout << "Clause " << counter + 1 << " is satisfied Using literal: " << literal << " With this assigments: " << assignment[literal - 1] << endl;
                counter++;
                break;
            }
        }
    }

    return counter;
}

vector<int> iterative_repair(vector<vector<int>> clauses, int num_variables, int num_clauses) {
    vector<int> assignment;

    for(int i = 0; i < num_variables; i++) {
        assignment.push_back(rand() % 2);
    }

    int max_iterations = 100000;
    int iteration = 0;

    while(true) {
        // for(int i = 0; i < num_variables; i++) {
        //     cout << "Variable " << i + 1 << " Assigned to be: " << assignment[i] << endl;
        // }

        int current_variable = rand() % num_variables;
        assignment[current_variable] = 1 - assignment[current_variable];

        int stasified_clauses = count_satisfied_clauses(clauses, assignment);

        // cout << "Currently satisfied clauses: " << stasified_clauses << " out of " << num_clauses << endl;

        if(stasified_clauses == num_clauses) break;

        iteration++;
        if(iteration >= max_iterations) {
            cout << "Max iterations reached. No solution found." << endl;
            return assignment;
        }
    }

    cout << endl;

    for(int i = 0; i < num_variables; i++) {
        cout << "Variable " << i + 1 << " Assigned to be: " << assignment[i] << endl;
    }

    return assignment;
}

vector<int> backtrack_sat_solver(vector<vector<int>> clauses, int num_variables, int num_clauses) {
    vector<int> assignment;
    int var = 0;
    bool clause_unsatisfied;
    bool formula_unsatisfied = false;

    while (var < num_variables) {
        if(!formula_unsatisfied){
            assignment.push_back(0);
        } else{
            if(assignment[var] == 0){
                formula_unsatisfied = false;
                assignment[var] = 1;
            } else {
                if(var > 0){
                    assignment[var] = 0;
                    var--;
                    continue;
                } else {
                    return assignment;
                }
                
            }
        }
        // cout << "Trying to give " << var << " This value: " << assignment[var] << endl;

        for(vector<int> clause : clauses){
            clause_unsatisfied = true;
            for(int literal : clause){
                if(abs(literal) > (var + 1)){
                    clause_unsatisfied = false;
                }
                else if(literal < 0 && assignment[-literal - 1] == 0){
                    clause_unsatisfied = false;
                } else if(literal > 0 && assignment[literal - 1] == 1){
                    clause_unsatisfied = false;
                }
            }
            if(clause_unsatisfied){
                formula_unsatisfied = true;
                var--;
            }
        }
        var++;
    }

    return assignment;
}

void test_sat_solver() {
    // string temp;
    int num_variables, num_clauses;
    vector<vector<int>> clauses;

    // cout << "Please write: <num_variables> <num_clauses>" << endl; 
    // cin >> num_variables >> num_clauses;

    // cout << "Enter the first clause like this: 1 -3 0 (0 to end the clause)" << endl;
    // for(int i = 0; i < num_clauses; i++) {
    //     vector<int> clause;
    //     while(true) {
    //         cin >> temp;
    //         int literal = stoi(temp);
    //         if(literal == 0) break;
    //         if(literal > num_variables || literal < -num_variables) {
    //             cout << "Literal out of range. Please enter a literal between " << -num_variables << " and " << num_variables << endl;
    //             continue;
    //         }
    //         clause.push_back(literal);
    //     }
    //     clauses.push_back(clause);
    //     if(i != num_clauses - 1){
    //         cout << "Enter the next clause" << endl;
    //     }
    // }

    // cout << endl;

    for(int i = 0; i < 10; i++){
        int num_variables = rand() % 10 + 1;;
        int num_clauses = rand() % 10 + 1;
        vector<vector<int>> clauses;

        for(int j = 0; j < num_clauses; j++) {
            vector<int> clause;
            int clause_size = rand() % min(7, num_variables) + 1;
            for(int k = 0; k < clause_size; k++) {
                int literal = rand() % num_variables + 1;
                if(rand() % 2 == 0) literal = -literal;
                clause.push_back(literal);
            }
            clauses.push_back(clause);
        }

        for(int j = 0; j < num_clauses; j++) {
            cout << "Clause " << j + 1 << ": ";
            for(int literal : clauses[j]) {
                cout << literal << " ";
            }
            cout << endl;
        }

        cout << endl;

        iterative_repair(clauses, num_variables, num_clauses);

        cout << endl << "----------------------------------------" << endl << endl;
    }

    // for(int i = 0; i < num_clauses; i++) {
    //     cout << "Clause " << i + 1 << ": ";
    //     for(int literal : clauses[i]) {
    //         cout << literal << " ";
    //     }
    //     cout << endl;
    // }

    // cout << endl;

    // iterative_repair(clauses, num_variables, num_clauses);
}