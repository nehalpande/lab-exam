
#include <bits/stdc++.h>
using namespace std;

const int N = 10;
const int ANTS = 20;

int cost[N][N] = {
    {0,4,3,0,0,0,0,0,0,0},
    {4,0,2,5,0,0,0,0,0,0},
    {3,2,0,3,4,0,0,0,0,0},
    {0,5,3,0,2,6,0,0,0,0},
    {0,0,4,2,0,3,5,0,0,0},
    {0,0,0,6,3,0,2,4,0,0},
    {0,0,0,0,5,2,0,3,4,0},
    {0,0,0,0,0,4,3,0,2,5},
    {0,0,0,0,0,0,4,2,0,3},
    {0,0,0,0,0,0,0,5,3,0}
};

double pher[N][N];

int pathCost(vector<int> path) {
    int total = 0;

    for(int i = 0; i+1 < path.size(); i++)
        total += cost[path[i]][path[i+1]];

    return total;
}

int main() {
    srand(time(0));

    double alpha = 1, beta = 2;
    double rho = 0.5, Q = 100;

    for(int i = 0; i < N; i++)
        for(int j = 0; j < N; j++)
            pher[i][j] = 1;

    vector<int> bestPath;
    int bestCost = INT_MAX;

    for(int t = 0; t < 100; t++) {
        vector<vector<int>> paths;

        for(int a = 0; a < ANTS; a++) {
            vector<int> path = {0};
            bool visited[N] = {};
            visited[0] = true;

            while(path.back() != 9) {
                int u = path.back();
                vector<double> prob(N,0);
                double sum = 0;

                for(int v = 0; v < N; v++) {
                    if(cost[u][v] > 0 && !visited[v]) {
                        prob[v] =
                            pow(pher[u][v],alpha) *
                            pow(1.0/cost[u][v],beta);

                        sum += prob[v];
                    }
                }

                if(sum == 0) break;

                double r = (rand()%10000)/10000.0*sum;
                int next = -1;

                for(int v = 0; v < N; v++) {
                    r -= prob[v];

                    if(prob[v] > 0 && r <= 0) {
                        next = v;
                        break;
                    }
                }

                if(next == -1)
                    for(int v = 0; v < N; v++)
                        if(prob[v] > 0) {
                            next = v;
                            break;
                        }

                path.push_back(next);
                visited[next] = true;
            }

            if(path.back() == 9) {
                int c = pathCost(path);
                paths.push_back(path);

                if(c < bestCost) {
                    bestCost = c;
                    bestPath = path;
                }
            }
        }

        // Pheromone evaporation
        for(int i = 0; i < N; i++)
            for(int j = 0; j < N; j++)
                pher[i][j] *= (1-rho);

        // Pheromone deposition
        for(auto path : paths) {
            int c = pathCost(path);

            for(int i = 0; i+1 < path.size(); i++) {
                int u = path[i], v = path[i+1];

                pher[u][v] += Q/c;
                pher[v][u] += Q/c;
            }
        }
    }

    if(bestPath.empty()) {
        cout << "No valid route found";
        return 0;
    }

    cout << "Best Network Route:\n";

    for(int x : bestPath)
        cout << x << " -> ";

    cout << "\nMinimum Routing Cost: " << bestCost;

    return 0;
}



/*
=====================================================================
PROBLEM 49: COMMUNICATION NETWORK ROUTING USING ANT COLONY
            OPTIMIZATION (ACO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A communication network has N = 10 routers (numbered 0 to 9)
  connected by communication links.
- Each link has a transmission cost (0 means NO direct link).
- We want to find the MINIMUM-COST routing path from Source
  Router 0 to Destination Router 9.
- We use ANT COLONY OPTIMIZATION (ACO) with 20 ants running over
  100 iterations to discover the most efficient path.

HOW DOES ACO FIND THE BEST NETWORK ROUTE?
- In each iteration, 20 ants start at Source Router 0 and build
  a path hop-by-hop until they reach Destination Router 9 (or hit
  a dead end).
- At current router u, an ant evaluates every unvisited connected
  neighbor v using the ACO transition formula:
      prob[v] = (pher[u][v] ^ alpha) * ((1.0 / cost[u][v]) ^ beta)
  where:
    * pher[u][v]     = pheromone level (collective past experience)
    * 1 / cost[u][v] = heuristic visibility (cheaper links are more
                       attractive immediately)
    * alpha = 1      = weight of pheromone
    * beta  = 2      = weight of link-cost heuristic
- The ant selects the next router using ROULETTE WHEEL SELECTION,
  giving cheaper and higher-pheromone links a higher probability
  while still allowing exploration of alternative paths.
- After all 20 ants finish:
    1. PHEROMONE EVAPORATION: multiplies all pheromones by
       (1 - rho) = 0.5 so old, suboptimal routes fade away.
    2. PHEROMONE DEPOSITION: only ants that successfully reached
       Router 9 deposit (Q / c) pheromone on their links. Lower-cost
       paths have smaller c, so they receive MORE pheromone!


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, vector, pow, srand, rand,
  time, INT_MAX) and skips writing std::.

SECTION 1: NETWORK GRAPH DATA
- const int N = 10; 10 routers (0 = Source, 9 = Destination).
- const int ANTS = 20; 20 ants per iteration.
- int cost[N][N]: a 10 x 10 symmetric adjacency matrix storing
  link transmission costs (0 = no direct link).
- double pher[N][N]: stores the pheromone level on every link.

SECTION 2: pathCost(vector<int> path)
- Loops through consecutive routers in path, sums
  cost[path[i]][path[i+1]], and returns the total routing cost.

SECTION 3: main() — PARAMETERS & INITIALIZATION
- srand(time(0)); seeds the random number generator.
- Sets ACO hyperparameters:
    * alpha = 1 (pheromone weight)
    * beta  = 2 (cost heuristic weight)
    * rho   = 0.5 (50% evaporation rate per iteration)
    * Q     = 100 (pheromone deposit constant)
- Initializes pher[i][j] = 1 for all links and sets
  bestCost = INT_MAX.

SECTION 4: MAIN ACO LOOP (100 ITERATIONS)
- For each iteration t (0..99):
    1. ANT ROUTE SELECTION (for each of the 20 ants):
       - Starts path = {0} and marks visited[0] = true.
       - Loops while path.back() != 9:
           * Scans all unvisited neighbors v with cost[u][v] > 0,
             computes prob[v] = pow(pher[u][v], alpha) *
             pow(1.0 / cost[u][v], beta), and adds to sum.
           * If sum == 0 (dead end—no unvisited neighbors left),
             breaks out of the while loop.
           * Uses Roulette Wheel Selection (random r in [0, sum))
             to pick the next router, with a fallback loop if
             floating-point rounding leaves next == -1.
           * Appends next to path and marks visited[next] = true.
       - If the ant reached Router 9 (path.back() == 9):
           * Computes c = pathCost(path), saves path into paths,
             and updates bestCost and bestPath if c < bestCost.
    2. PHEROMONE EVAPORATION:
       - Multiplies every pher[i][j] by (1 - rho) = 0.5.
    3. PHEROMONE DEPOSITION:
       - For every successful path in paths, adds Q / c to both
         pher[u][v] and pher[v][u] (undirected two-way links).

SECTION 5: DISPLAY OUTPUT
- If bestPath is empty, prints "No valid route found".
- Otherwise prints "Best Network Route:" with all routers in
  bestPath, followed by "Minimum Routing Cost:" and bestCost.


=====================================================================
PART 3: DRY RUN (shortest routes in this 10-router network)
=====================================================================

Let's trace candidate paths from Source (0) to Destination (9):
- Suboptimal path:
  0 -> 1 (4) -> 3 (5) -> 5 (6) -> 7 (4) -> 9 (5) = 24
- Optimal paths (Minimum Cost = 19):
  * 0 -> 2 (3) -> 4 (4) -> 6 (5) -> 8 (4) -> 9 (3) = 19
  * 0 -> 2 (3) -> 4 (4) -> 5 (3) -> 6 (2) -> 8 (4) -> 9 (3) = 19
- Over 100 iterations:
    * Ants that find a cost-19 route deposit Q / 19 = 5.26
      pheromone per link, whereas a cost-24 route deposits only
      Q / 24 = 4.17.
    * Evaporation fades higher-cost routes, and the colony
      converges on an optimal cost-19 route.

EXAMPLE OUTPUT:
  Best Network Route:
  0 -> 2 -> 4 -> 6 -> 8 -> 9 ->
  Minimum Routing Cost: 19


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented an Ant Colony Optimization
system for network routing across 10 routers stored in a weighted
adjacency matrix. All link pheromones are initialized to 1. In
each of the 100 iterations, 20 ants start at source router 0 and
select unvisited connected neighbors using roulette wheel
selection based on pheromone intensity (alpha = 1) and inverse
link cost (beta = 2). Ants that reach dead ends stop without
depositing pheromone, while ants that reach destination router 9
deposit Q divided by total path cost after a 50% global pheromone
evaporation. Over 100 iterations, the colony converges to an
optimal route with a minimum routing cost of 19."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(ITER = 100 iterations, ANTS = 20 ants, N = 10 routers)

TIME COMPLEXITY: O(ITER * ANTS * N^2)
- In each of the ITER iterations, each of the ANTS ants takes at
  most N hops, and at each hop loops over N routers to compute
  transition probabilities, taking O(N^2) per ant. Evaporation
  takes O(N^2) and deposition takes O(ANTS * N).

SPACE COMPLEXITY: O(N^2 + ANTS * N)
- Storing the cost and pheromone matrices takes O(N^2), and
  storing up to ANTS successful paths (each of length <= N) takes
  O(ANTS * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How does ACO choose the next router at each hop?
A1. It computes prob[v] = (pher[u][v]^alpha) * ((1 / cost[u][v])^beta)
    for every unvisited connected neighbor v, then uses Roulette
    Wheel Selection so cheaper links with stronger pheromone have
    a higher chance of being picked.

Q2. Why do we check "if (path.back() == 9)" before depositing
    pheromone?
A2. Because an ant might get stuck in a dead end where all
    neighbors are already visited (sum == 0). Only successful ants
    that actually reached destination router 9 should update
    bestPath and deposit pheromone.

Q3. What is the role of heuristic information (1.0 / cost[u][v])?
A3. It gives ants local visibility of link costs right from the
    first iteration when all pheromones are equal, biasing them
    toward lower-cost links.

Q4. Why is pheromone evaporation (1 - rho) needed?
A4. Evaporation gradually reduces pheromone on all links so early
    suboptimal paths fade away and the colony doesn't get trapped
    in a local minimum.

Q5. How does ACO routing (Problem 49) compare to GA routing
    (Problem 31) and PSO routing (Problem 45) on this same 10-node
    network?
A5. GA (Problem 31) used fixed-length 10-node permutations that
    visited all routers (cost 24), and PSO (Problem 45) used
    DFS-based discrete exploration. ACO naturally builds variable-
    length shortest paths hop-by-hop using link heuristics and
    shared pheromone trails, easily finding the optimal cost-19
    route!

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(ITER * ANTS * N^2) and space complexity
    is O(N^2 + ANTS * N).
*/
