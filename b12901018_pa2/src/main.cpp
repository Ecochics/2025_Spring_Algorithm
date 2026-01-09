#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <utility>
#include <algorithm>
#include <cstring>   // for strncmp
#include <cstdlib>   // for exit()
#include <functional> // For function inside function

// #include <chrono>    // for CPU time testing

using namespace std;
bool flag_method = false;

// ========== FUNCTION DECLARATIONS ==========

void MPS_TopDown(const vector<int>& chordPair, int n, vector<pair<int,int>>& result);
void MPS_BottomUp(const vector<int>& chordPair, int n, vector<pair<int,int>>& result);


// ======================= MY DP IMPLEMENTATIONS =======================

void MPS_TopDown(const vector<int>& chordPair, int n, vector<pair<int,int>>& result) {
    
    int size = 2 * n;

    // For report
    
    int time = 1;
    int temp_ii = 0;
    int temp_jj = 0;
    
    // vector<vector<set<pair<int,int>>>> chordtable(size, vector<set<pair<int,int>>>(size));
    // This time I fill the -1 so that I can distinguish uncomputed entries (initialization -1)
    // vector<vector<int>> M(size, vector<int>(size, -1));
    static vector<vector<int>> M;
    M.assign(size, vector<int>(size, -1));

    // Using this inner defined function so that I can refer to the regional global
    // variables chordtable and M
    function<int(int,int)> solve = [&](int i, int j) -> int {
        // Base case
        if (i >= j){
            M[i][j] = 0;
            return 0;
        }
        // Check if already computed
        if (M[i][j] != -1) return M[i][j];

        // Go to this level, so I have to try to solve this problem
        // For report
        
        temp_ii = i;
        temp_jj = j;
        if (flag_method && time <= 3){
            cerr << "(" << i << "," << j << "), ";
            time ++;
        }
      
        int k = chordPair[j];
        // Case 1: k < i or k > j
        // Case 2: k == i
        // Case 3: i < k < j
        if (k < i || k > j) {
            M[i][j] = solve(i, j - 1);
            // chordtable[i][j] = chordtable[i][j - 1];
        } 
        else if (k == i) {
            M[i][j] = solve(i + 1, j - 1) + 1;
            // chordtable[i][j] = chordtable[i + 1][j - 1];
            // chordtable[i][j].insert({i, j});
        } 
        else { // i < k < j
            // Two options: include (k,j) or not
            int with_j = solve(i, k - 1) + solve(k + 1, j - 1) + 1;
            int without_j = solve(i, j - 1);
            
            
            
            if (with_j > without_j) {
                // with_j wins, chordtable needs to include three part,
                // kj itself, left part, right part
                M[i][j] = with_j;
                // chordtable[i][j] = chordtable[i][k - 1]; // left part
                // chordtable[i][j].insert({k, j});         // itself
                // chordtable[i][j].insert(chordtable[k + 1][j - 1].begin(), chordtable[k + 1][j - 1].end());  // right part
            } 
            else {
                M[i][j] = without_j;
                // chordtable[i][j] = chordtable[i][j - 1];
            }
        }
        return M[i][j];
    };


    int maxCount = solve(0, size - 1);
    (void)maxCount;  // to avoid unused variable warning
    // print the last subproblem for debugging
    if(flag_method) cerr << "..., (" << temp_ii << "," << temp_jj << ")" << "\n";




    // Now do the backtracking to find the actual chords, same in bottom-up
    vector<pair<int,int>> stk;
    stk.reserve(n);  // reserve so that no reallocation needed
    // emplace can help reduce the copy overhead (compared to push_back)
    stk.emplace_back(0, 2*n - 1);
    // the statck will store the intervals to be processed

    while (!stk.empty()) {
        auto [i, j] = stk.back();

        // Now deal with the interval [i, j]
        // We have remembered [i,j], so pop it first
        stk.pop_back();

        // Base case
        if (i >= j) continue;

        int k = chordPair[j];

        if (k < i || k > j) {
            // skip j, since it cannot be included
            stk.emplace_back(i, j - 1);
        } else if (k == i) {
            result.emplace_back(i, j);
            // print for debugging
            // cerr << "Including chord: (" << i << "," << j << ")\n";
            stk.emplace_back(i + 1, j - 1);
        } else {
            
            int without_j = M[i][j - 1];
            
            int with_j = M[i][k - 1] + 1 + M[k + 1][j - 1];
            // print for debugging
            // cerr << "M[i][k - 1]: " << M[i][k - 1] << ", M[k + 1][j - 1]: " << M[k + 1][j - 1] << "\n";
            // cerr << "k+1: " << k+1 << ", j-1: " << j-1 << "\n";

            // print without_j and with_j for debugging
            // cerr << "without_j: " << without_j << ", with_j: " << with_j << "\n";
            if (with_j > without_j) {
                result.emplace_back(k, j);
                // print for debugging
                // cerr << "Including chord: (" << k << "," << j << ")\n";
                // push subintervals to process both sides
                // push in reverse order if you want left processed before right,
                // but order doesn't matter for correctness.
                stk.emplace_back(k + 1, j - 1);
                stk.emplace_back(i, k - 1);
            } else {
                stk.emplace_back(i, j - 1);
            }
        }
    }

    // return maxCount; 
}


void MPS_BottomUp(const vector<int>& chordPair, int n, vector<pair<int,int>>& result) {

    // Currently the Friend table is in "chordPair"
    // This table stores the chord "sets" for the subproblem [i][j]
    // vector<vector<set<pair<int,int>>>> chordtable(2*n, vector<set<pair<int,int>>>(2*n));
    // This table stores the maximum counts for the subproblem [i][j], 
    // Currently I initialize them to all 0
    vector<vector<int>> M(2*n, vector<int>(2*n, 0));
    
    // Strat to buid the table
    int time = 1;
    int temp_ss = 0;
    int temp_tt = 0;

    for (int l = 1; l < 2*n ; l++) {        // l is the length of the subproblem
        for (int s = 0; s < 2*n - l; s++) {
            int t = s + l;
            int k = chordPair[t]; // k is the friend of t
            if (flag_method && time <= 3){
                    cerr << "(" << s << "," << t << "), ";
                    time++;
                }
            temp_ss = s;
            temp_tt = t;
            // Now refer to the subproblem [s][t]
            // Where s <= t always holds
            
            // Case 1: k < s or k > t
            // Case 2: k == s
            // Case 3: s < k < t
            if ( k < s || k > t ){
                M[s][t] = M[s][t-1];
                // chordtable[s][t] = chordtable[s][t-1];
                
            }
            else if ( k == s ){
                M[s][t] = M[s+1][t-1] + 1;
                // chordtable[s][t] = chordtable[s+1][t-1];
                // chordtable[s][t].insert({s, t});
                
            }
            else{ // s < k < t
                int without_t = M[s][t-1];
                int with_t = M[s][k-1] + M[k+1][t-1] + 1;
                if ( with_t > without_t ){
                    M[s][t] = with_t;
                    // chordtable[s][t] = chordtable[s][k-1];
                    // chordtable[s][t].insert({k, t});
                    // chordtable[s][t].insert(chordtable[k+1][t-1].begin(), chordtable[k+1][t-1].end());
                }
                else{
                    M[s][t] = without_t;
                    // chordtable[s][t] = chordtable[s][t-1];
                }
            }        
        }
    }
    // print the last subproblem for debugging
    
    if(flag_method) cerr << "..., (" << temp_ss << "," << temp_tt << ")" << "\n";

    


    // Now do the backtracking to find the actual chords
    // Use iteration method for reconstruction so taht fewer recursive calls
    vector<pair<int,int>> stk;
    stk.reserve(n);  // reserve so that no reallocation needed
    // emplace can help reduce the copy overhead (compared to push_back)
    stk.emplace_back(0, 2*n - 1);
    // the statck will store the intervals to be processed

    while (!stk.empty()) {
        auto [i, j] = stk.back();

        // Now deal with the interval [i, j]
        // We have remembered [i,j], so pop it first
        stk.pop_back();

        // Base case
        if (i >= j) continue;

        int k = chordPair[j];

        if (k < i || k > j) {
            // skip j, since it cannot be included
            stk.emplace_back(i, j - 1);
        } else if (k == i) {
            result.emplace_back(i, j);
            stk.emplace_back(i + 1, j - 1);
        } else {
            int without_j = M[i][j - 1];
            int with_j = M[i][k - 1] + 1 + M[k + 1][j - 1];
            if (with_j > without_j) {
                result.emplace_back(k, j);
                // push subintervals to process both sides
                // push in reverse order if you want left processed before right,
                // but order doesn't matter for correctness.
                stk.emplace_back(k + 1, j - 1);
                stk.emplace_back(i, k - 1);
            } else {
                stk.emplace_back(i, j - 1);
            }
        }
    }

    
    // return M[0][2*n - 1]; // placeholder
}



// ========== HELPER FUNCTIONS ==========

// Read input file and return mapping pair[]
vector<int> readInput(const string& inputFile, int& n) {
    ifstream fin(inputFile);
    if (!fin.is_open()) {
        cerr << "Error: Cannot open input file.\n";
        exit(1);
    }

    int vertices;
    fin >> vertices;       // 2n endpoints
    n = vertices / 2;      // number of chords

    vector<int> chordPair(vertices, -1);
    int a, b;

    // read exactly n lines of (a,b)
    for (int i = 0; i < n; ++i) {
        if (!(fin >> a >> b)) {
            cerr << "Error: Unexpected end of input at line " << i + 2 << ".\n";
            exit(1);
        }
        chordPair[a] = b;
        chordPair[b] = a;
    }

    // read and discard the trailing single 0 line
    int sentinel;
    fin >> sentinel;  // should be 0
    fin.close();

    return chordPair;
}


// Write the output (sorted by first endpoint)
void writeOutput(const string& outputFile, const vector<pair<int,int>>& chords) {
    ofstream fout(outputFile);
    if (!fout.is_open()) {
        cerr << "Error: Cannot open output file.\n";
        exit(1);
    }

    fout << chords.size() << "\n";
    // sort the output here
    vector<pair<int,int>> sorted = chords;
    sort(sorted.begin(), sorted.end());

    for (auto [a, b] : sorted)
        fout << a << " " << b << "\n";

    fout.close();
}

// ========== MAIN FUNCTION ==========

int main(int argc, char* argv[]) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // for CPU time testing
    // auto start = chrono::high_resolution_clock::now();

    // ---- Parse command line arguments ----
    string method = "td";  // default bottom-up
    string inputFile, outputFile;

    if (argc == 3) {
        inputFile = argv[1];
        outputFile = argv[2];
    } 
    else if (argc == 4 && strncmp(argv[1], "--method=", 9) == 0) {
        flag_method = true;
        method = string(argv[1] + 9);  // "td" or "bu"
        inputFile = argv[2];
        outputFile = argv[3];
    } 
    else {
        cerr << "Usage:\n"
             << "  ./mps <input file> <output file>\n"
             << "  ./mps --method=td|bu <input file> <output file>\n";
        return 1;
    }

    // ---- Read input ----
    int n;
    // chordPair[i] gives the paired endpoint of i
    vector<int> chordPair = readInput(inputFile, n);
    // print for debugging
    /*
    for (int i = 0; i < 2*n; i++){
        cerr << i << "->" << chordPair[i] << "\n";
    }
    */

    vector<pair<int,int>> result;

    // Just for testing
    // result.push_back({-1, -1}); // dummy to make 1-based indexing easier

    // ---- Run chosen DP method ----
    // int maxCount;
    if (method == "td") {
        // cerr << "Running Top-Down DP...\n";
        MPS_TopDown(chordPair, n, result);
    } else {
        // cerr << "Running Bottom-Up DP...\n";
        MPS_BottomUp(chordPair, n, result);
    }

    // ---- Output result ----
    writeOutput(outputFile, result);

    // for CPU time testing
    // auto end = chrono::high_resolution_clock::now();
    // chrono::duration<double> elapsed = end - start;
    // cerr << "Elapsed time: " << elapsed.count() << " seconds.\n";

    // cerr << "Completed successfully. Max planar subset size = " << maxCount << "\n";
    return 0;
}


