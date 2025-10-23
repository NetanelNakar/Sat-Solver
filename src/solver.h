#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <stdlib.h>
#include <stdio.h>
#include <random>

using namespace std;

vector<int> iterative_repair(vector<vector<int>> clauses, int num_variables, int num_clauses);
vector<int> backtrack_sat_solver(vector<vector<int>> clauses, int num_variables, int num_clauses);
int count_satisfied_clauses(vector<vector<int>> clauses, vector<int> assignment);