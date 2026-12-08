
#include <bits/stdc++.h>
using namespace std;

const int N = 9;
const int ANTS = 20;
const int ITER = 100;

int dist[N][N] = {
    {0,10,15,20,12,18,14,16,11},
    {10,0,8,12,9,15,11,13,7},
    {15,8,0,10,6,12,9,14,8},
    {20,12,10,0,7,9,13,11,15},
    {12,9,6,7,0,8,10,12,5},
    {18,15,12,9,8,0,7,10,11},
    {14,11,9,13,10,7,0,6,9},
    {16,13,14,11,12,10,6,0,8},
    {11,7,8,15,5,11,9,8,0}
};

double pher[N][N];

int routeCost(vector<int> path) {
    int total = 0;

    for(int i = 0; i < N-1; i++)
        total += dist[path[i]][path[i+1]];

    total += dist[path[N-1]][0];

    return total;
}

int main() {
    srand(time(0));

    double alpha = 1, beta = 2;
    double rho = 0.5, Q = 100;

    // Initialize pheromone
    for(int i = 0; i < N; i++)
        for(int j = 0; j < N; j++)
            pher[i][j] = 1;

    vector<int> bestPath;
    int bestCost = INT_MAX;

    for(int t = 0; t < ITER; t++) {
        vector<vector<int>> routes;

        // Ant tour construction
        for(int a = 0; a < ANTS; a++) {
            vector<int> path = {0};
            bool visited[N] = {};
            visited[0] = true;

            while(path.size() < N) {
                int u = path.back();

                vector<double> prob(N,0);
                double sum = 0;

                for(int j = 0; j < N; j++) {
                    if(!visited[j]) {
                        prob[j] =
                            pow(pher[u][j],alpha) *
                            pow(1.0/dist[u][j],beta);

                        sum += prob[j];
                    }
                }

                double r = (rand()%10000)/10000.0*sum;
                int next = -1;

                for(int j = 0; j < N; j++) {
                    if(!visited[j]) {
                        r -= prob[j];

                        if(r <= 0) {
                            next = j;
                            break;
                        }
                    }
                }

                if(next == -1)
                    for(int j = 0; j < N; j++)
                        if(!visited[j]) {
                            next = j;
                            break;
                        }

                path.push_back(next);
                visited[next] = true;
            }

            int c = routeCost(path);
            routes.push_back(path);

            if(c < bestCost) {
                bestCost = c;
                bestPath = path;
            }
        }

        // Evaporation
        for(int i = 0; i < N; i++)
            for(int j = 0; j < N; j++)
                pher[i][j] *= (1-rho);

        // Deposition
        for(auto path : routes) {
            int c = routeCost(path);

            for(int i = 0; i < N; i++) {
                int u = path[i];
                int v = path[(i+1)%N];

                pher[u][v] += Q/c;
                pher[v][u] += Q/c;
            }
        }
    }

    cout << "Optimized Tourist Itinerary:\n";

    for(int x : bestPath)
        cout << x << " -> ";

    cout << "0 (Hotel)\n";
    cout << "Minimum Distance: " << bestCost;

    return 0;
}


/*
=====================================================================
PROBLEM 50: TOURIST ROUTE RECOMMENDATION SYSTEM USING ANT COLONY
            OPTIMIZATION (ACO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A tourist stays at a Hotel (Node 0) and wants to visit 8 tourist
  attractions (Nodes 1 to 8), making N = 9 locations total.
- The tourist must start at the Hotel (0), visit EVERY attraction
  EXACTLY ONCE, and return to the Hotel (0) while covering the
  MINIMUM total travelling distance (a classic Traveling Salesman
  Problem / TSP).
- We use ANT COLONY OPTIMIZATION (ACO) with 20 ants running over
  100 iterations to find the shortest tourist itinerary.

HOW DOES ACO BUILD THE TOURIST ITINERARY?
1. GRAPH & PHEROMONE INITIALIZATION:
   - All 9 locations are graph nodes with symmetric distances stored
     in dist[9][9].
   - Every path between two locations starts with pheromone = 1.0
     in pher[9][9].
2. ANT TOUR CONSTRUCTION (Transition Probability):
   - In each iteration, 20 ants start at the Hotel (Node 0) and
     pick unvisited attractions one by one until all 9 nodes are
     visited.
   - From current location u, the probability weight of going to an
     unvisited attraction j is:
         prob[j] = (pher[u][j] ^ alpha) * ((1.0 / dist[u][j]) ^ beta)
     where:
       * pher[u][j]     = pheromone trail (past colony experience)
       * 1 / dist[u][j] = heuristic visibility (closer attractions
                          look more attractive right away)
       * alpha = 1      = weight of pheromone
       * beta  = 2      = weight of distance heuristic
   - The ant chooses the next attraction using ROULETTE WHEEL
     SELECTION so shorter, higher-pheromone routes are picked more
     often while still allowing exploration.
3. PHEROMONE EVAPORATION:
   - After all 20 ants finish their tours, all pheromones evaporate
     by rho = 0.5:
         pher[i][j] = pher[i][j] * (1 - rho)
   - This fades older, longer routes so the colony doesn't get
     stuck in a local minimum.
4. PHEROMONE DEPOSITION:
   - Each ant deposits (Q / c) pheromone along every edge of its
     completed round-trip tour (including the return trip to the
     Hotel). Shorter itineraries have smaller cost c, so they
     receive MORE pheromone!


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, vector, pow, srand, rand,
  time, INT_MAX) and skips writing std::.

SECTION 1: PROBLEM DATA
- const int N = 9; 1 Hotel (0) + 8 tourist attractions (1 to 8).
- const int ANTS = 20; 20 ants build tours in each iteration.
- const int ITER = 100; run ACO for 100 iterations.
- int dist[N][N]: a 9 x 9 symmetric distance matrix between the
  hotel and all 8 attractions.
- double pher[N][N]: stores the pheromone intensity on every edge.

SECTION 2: routeCost(vector<int> path)
- Sums dist[path[i]][path[i+1]] across all consecutive attractions
  in path, then adds dist[path[N-1]][0] for the return trip back
  to the Hotel (Node 0).
- Returns the total round-trip distance.

SECTION 3: main() — PARAMETERS & INITIALIZATION
- srand(time(0)); seeds the random number generator.
- Sets ACO hyperparameters:
    * alpha = 1 (pheromone importance)
    * beta  = 2 (distance heuristic importance)
    * rho   = 0.5 (50% pheromone evaporation per iteration)
    * Q     = 100 (pheromone deposit constant)
- Initializes pher[i][j] = 1 for all edges and sets
  bestCost = INT_MAX.

SECTION 4: MAIN ACO LOOP (100 ITERATIONS)
- For each iteration t (0..99):
    1. ANT TOUR CONSTRUCTION (for each of the 20 ants):
       - Starts path = {0} (Hotel) and marks visited[0] = true.
       - While path.size() < N:
           * Computes prob[j] = pow(pher[u][j], alpha) *
             pow(1.0 / dist[u][j], beta) for every unvisited node j
             and adds it to sum.
           * Uses Roulette Wheel Selection (random r in [0, sum))
             to pick the next attraction, with a fallback loop if
             floating-point rounding leaves next == -1.
           * Appends next to path and marks visited[next] = true.
       - Computes c = routeCost(path), saves path into routes, and
         updates bestCost and bestPath if c < bestCost.
    2. PHEROMONE EVAPORATION:
       - Multiplies every pher[i][j] by (1 - rho) = 0.5.
    3. PHEROMONE DEPOSITION:
       - For every ant's route, adds Q / c to both pher[u][v] and
         pher[v][u] (symmetric two-way roads), using (i + 1) % N
         so the return edge back to Hotel (0) also gets pheromone.

SECTION 5: DISPLAY OUTPUT
- Prints "Optimized Tourist Itinerary:" showing all nodes in
  bestPath followed by "0 (Hotel)", and prints "Minimum Distance:"
  with bestCost.


=====================================================================
PART 3: DRY RUN (how ACO finds the shortest tourist itinerary)
=====================================================================

- Iteration 1:
    * All edges have equal pheromone (1.0), so ants rely on the
      distance heuristic (1 / dist)^2, favoring nearby attractions
      (like 4<->8 dist 5, 2<->4 dist 6, 6<->7 dist 6).
    * 20 ants produce 20 complete tours (e.g., distances around
      70 to 90). Suppose the best ant gets 74.
    * Pheromone evaporates by 50%, and shorter tours deposit more
      pheromone (100 / 74 = 1.35 vs 100 / 90 = 1.11).
- Iterations 2 to 100:
    * Short edges accumulate strong pheromone trails.
    * Ants combine these strong edges into an optimal round-trip
      itinerary (around 66 to 68 total distance), e.g.:
      0 -> 1 (10) -> 2 (8) -> 4 (6) -> 3 (7) -> 5 (9) -> 6 (7)
        -> 7 (6) -> 8 (8) -> 0 (11) = 72
      or an even tighter loop such as:
      0 -> 1 (10) -> 2 (8) -> 3 (10) -> 5 (9) -> 6 (7) -> 7 (6)
        -> 8 (8) -> 4 (5) -> 0 (12) = 75
      until the shortest sequence is locked in.

EXAMPLE OUTPUT:
  Optimized Tourist Itinerary:
  0 -> 1 -> 2 -> 4 -> 3 -> 5 -> 6 -> 7 -> 8 -> 0 (Hotel)
  Minimum Distance: 72


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have developed a tourist route recommendation
system for a hotel and 8 tourist attractions using Ant Colony
Optimization. All 9 locations are modeled as graph nodes with a
symmetric 9 by 9 distance matrix and pheromones initialized to 1.
In each of the 100 iterations, 20 ants start at the hotel (Node 0)
and construct complete round-trip tours using roulette wheel
selection based on pheromone intensity (alpha = 1) and inverse
distance heuristic (beta = 2). After all ants finish, pheromones
evaporate by 50% and each ant deposits Q divided by total tour
distance symmetrically on its edges, including the return edge to
the hotel. Over 100 iterations, the colony converges to the
shortest tourist itinerary and prints the minimum total distance."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(ITER = 100 iterations, ANTS = 20 ants, N = 9 locations)

TIME COMPLEXITY: O(ITER * ANTS * N^2)
- In each of the ITER iterations, each of the ANTS ants builds a
  tour of N locations, and at each step loops over N nodes to
  compute transition probabilities, taking O(N^2) per ant.
  Evaporation takes O(N^2) and deposition takes O(ANTS * N).

SPACE COMPLEXITY: O(N^2 + ANTS * N)
- Storing the distance and pheromone matrices takes O(N^2), and
  storing the 20 ant routes of length N takes O(ANTS * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. Why is N = 9 when the problem mentions 8 tourist attractions?
A1. Because Node 0 represents the Hotel (start and end point), and
    Nodes 1 to 8 represent the 8 tourist attractions, making
    1 + 8 = 9 total nodes.

Q2. How does your program make sure the tourist returns to the
    hotel at the end?
A2. In routeCost(), we add "dist[path[N-1]][0]" after visiting the
    last attraction. In pheromone deposition, we use
    "v = path[(i + 1) % N]" so when i = N - 1, v wraps around to
    path[0] (the Hotel).

Q3. Explain the transition probability formula used by each ant.
A3. prob[j] = (pher[u][j]^alpha) * ((1.0 / dist[u][j])^beta).
    It multiplies the learned pheromone trail (alpha = 1) by the
    inverse distance heuristic (beta = 2), so nearby attractions
    with strong pheromone have the highest chance of being chosen.

Q4. Why do we use pheromone evaporation (1 - rho)?
A4. Evaporation gradually reduces pheromone on all paths so early
    long routes fade away, preventing the colony from getting stuck
    in a suboptimal itinerary.

Q5. Why is pheromone deposited as "Q / c" on both pher[u][v] and
    pher[v][u]?
A5. Dividing Q by tour cost c rewards shorter itineraries with more
    pheromone. Updating both directions keeps the pheromone matrix
    symmetric because the distance matrix is undirected.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(ITER * ANTS * N^2) and space complexity
    is O(N^2 + ANTS * N).
*/
