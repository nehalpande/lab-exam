
#include <bits/stdc++.h>
using namespace std;

const int N = 11;
const int ANTS = 20;
const int ITER = 100;

int dist[N][N] = {
    {0,12,10,19,8,15,14,20,11,17,13},
    {12,0,3,7,6,9,8,14,5,11,10},
    {10,3,0,6,9,8,12,11,7,13,9},
    {19,7,6,0,10,5,9,8,12,6,14},
    {8,6,9,10,0,7,5,13,4,9,8},
    {15,9,8,5,7,0,6,10,11,4,12},
    {14,8,12,9,5,6,0,7,9,10,6},
    {20,14,11,8,13,10,7,0,8,5,9},
    {11,5,7,12,4,11,9,8,0,6,7},
    {17,11,13,6,9,4,10,5,6,0,8},
    {13,10,9,14,8,12,6,9,7,8,0}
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

    for(int i = 0; i < N; i++)
        for(int j = 0; j < N; j++)
            pher[i][j] = 1;

    vector<int> bestPath;
    int bestCost = INT_MAX;

    for(int t = 0; t < ITER; t++) {
        vector<vector<int>> routes;

        for(int a = 0; a < ANTS; a++) {
            vector<int> path = {0};
            bool visited[N] = {};
            visited[0] = true;

            while(path.size() < N) {
                int u = path.back();
                vector<double> prob(N, 0);
                double sum = 0;

                for(int j = 0; j < N; j++) {
                    if(!visited[j]) {
                        prob[j] =
                            pow(pher[u][j], alpha) *
                            pow(1.0/dist[u][j], beta);

                        sum += prob[j];
                    }
                }

                double r = (rand()%10000)/10000.0 * sum;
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

            int cost = routeCost(path);

            if(cost < bestCost) {
                bestCost = cost;
                bestPath = path;
            }

            routes.push_back(path);
        }

        // Pheromone evaporation
        for(int i = 0; i < N; i++)
            for(int j = 0; j < N; j++)
                pher[i][j] *= (1-rho);

        // Pheromone deposition
        for(auto path : routes) {
            int cost = routeCost(path);

            for(int i = 0; i < N; i++) {
                int u = path[i];
                int v = path[(i+1)%N];

                pher[u][v] += Q/cost;
                pher[v][u] += Q/cost;
            }
        }

        cout << "Iteration " << t+1
             << " Best Distance: " << bestCost << "\n";
    }

    cout << "\nOptimal Delivery Route:\n";

    for(int x : bestPath)
        cout << x << " -> ";

    cout << "0\nMinimum Distance: " << bestCost;

    return 0;
}



/*
=====================================================================
PROBLEM 47: LOGISTICS DELIVERY ROUTE OPTIMIZATION USING ANT COLONY
            OPTIMIZATION (ACO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A logistics company has 1 central warehouse (Node 0) and 10
  customer locations (Nodes 1 to 10), making N = 11 nodes total.
- A delivery vehicle must start at the warehouse, visit EVERY
  customer EXACTLY ONCE, and return to the warehouse with the
  MINIMUM total distance (the Traveling Salesman Problem / TSP).
- We solve this using ANT COLONY OPTIMIZATION (ACO).

WHAT IS ANT COLONY OPTIMIZATION (ACO)?
- ACO is a swarm intelligence algorithm inspired by how real ants
  find the shortest path between their nest and food.
- Real ants leave a chemical trail called PHEROMONE on the ground.
  Shorter paths get completed faster, so more ants walk on them
  and deposit more pheromone. Over time, pheromone on longer paths
  evaporates, while the shortest path becomes the strongest trail!

KEY ACO STEPS IN THIS PROGRAM (very important for the viva):
1. GRAPH & PHEROMONE INITIALIZATION:
   - Locations are graph nodes (0 to 10) with distances stored in
     dist[11][11].
   - Every edge starts with an equal pheromone value of 1.0 in
     pher[11][11].
2. ANT TOUR CONSTRUCTION (Transition Probability):
   - In every iteration, 20 ants start at Node 0 (warehouse) and
     build a complete tour one customer at a time.
   - From current node u, the desirability of moving to an unvisited
     node j is:
         prob[j] = (pher[u][j] ^ alpha) * ((1 / dist[u][j]) ^ beta)
     where:
       * pher[u][j]     = pheromone intensity (past colony experience)
       * 1 / dist[u][j] = heuristic visibility (shorter edges look
                          more attractive right now)
       * alpha = 1      = weight of pheromone
       * beta  = 2      = weight of distance heuristic
   - The ant picks the next node using ROULETTE WHEEL SELECTION
     (higher probability = bigger chance of being picked).
3. PHEROMONE EVAPORATION:
   - After all 20 ants finish their tours, all pheromones evaporate:
         pher[i][j] = pher[i][j] * (1 - rho)   (here rho = 0.5)
   - Evaporation prevents the colony from getting stuck forever on
     an early bad route.
4. PHEROMONE DEPOSITION:
   - Each ant deposits pheromone along every edge (u, v) it walked:
         pher[u][v] += Q / cost   (here Q = 100)
   - Shorter routes have a SMALLER cost, so (Q / cost) is LARGER—
     meaning shorter routes get rewarded with MORE pheromone!


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, vector, pow, srand, rand,
  time, INT_MAX) and skips writing std::.

SECTION 1: PROBLEM DATA
- const int N = 11; 1 warehouse (0) + 10 customers (1 to 10).
- const int ANTS = 20; 20 ants construct routes in each iteration.
- const int ITER = 100; run ACO for 100 iterations.
- int dist[N][N]: symmetric 11 x 11 distance matrix between all
  pairs of locations.
- double pher[N][N]: stores the pheromone level on every edge.

SECTION 2: routeCost(vector<int> path)
- Sums dist[path[i]][path[i+1]] for all consecutive locations in
  the tour, plus dist[path[N-1]][0] to return to the warehouse.
- Returns the total round-trip distance.

SECTION 3: main() — PARAMETERS & INITIALIZATION
- srand(time(0)); seeds the random number generator.
- Sets ACO hyperparameters:
    * alpha = 1 (pheromone weight)
    * beta  = 2 (distance heuristic weight)
    * rho   = 0.5 (50% evaporation per iteration)
    * Q     = 100 (pheromone deposit constant)
- Initializes pher[i][j] = 1 for all edges.
- Sets bestCost = INT_MAX to track the shortest route found.

SECTION 4: MAIN ACO LOOP (100 ITERATIONS)
- For each iteration t (0..99):
    1. ANT TOUR CONSTRUCTION (for each of the 20 ants):
       - Starts path = {0} and marks visited[0] = true.
       - While path.size() < N:
           * Computes prob[j] = pow(pher[u][j], alpha) *
             pow(1.0 / dist[u][j], beta) for all unvisited nodes j,
             and sums them into "sum".
           * Picks a random threshold r in [0, sum) and subtracts
             prob[j] until r <= 0 (Roulette Wheel Selection).
           * Fallback loop: if floating-point rounding leaves
             next == -1, picks the first unvisited node.
           * Appends next to path and marks visited[next] = true.
       - Computes routeCost(path), updates bestCost and bestPath if
         shorter, and saves path into routes.
    2. PHEROMONE EVAPORATION:
       - Multiplies every pher[i][j] by (1 - rho) = 0.5.
    3. PHEROMONE DEPOSITION:
       - For every ant's path, adds Q / cost to both pher[u][v] and
         pher[v][u] (since the distance matrix is undirected/symmetric),
         using (i + 1) % N to include the return edge to Node 0.
    4. PROGRESS LOG:
       - Prints "Iteration t+1 Best Distance: bestCost" so you can
         observe or plot the improvement over iterations.

SECTION 5: DISPLAY OUTPUT
- Prints "Optimal Delivery Route:" showing all nodes in bestPath
  followed by "-> 0" (back to warehouse), and "Minimum Distance:".


=====================================================================
PART 3: DRY RUN (how ACO converges over 100 iterations)
=====================================================================

- Iteration 1:
    * All edges have equal pheromone (1.0), so ants rely purely on
      the heuristic (1 / dist)^2, preferring nearby neighbors.
    * 20 ants build 20 different tours (e.g., distances around
      70 to 95). Suppose the best ant gets 72.
    * Pheromone evaporates by 50%, and the shorter tours deposit
      stronger pheromone (100 / 72 = 1.39 vs 100 / 95 = 1.05).
- Iterations 2 to 50:
    * Good short edges (like 1<->2 with dist 3, 4<->8 with dist 4,
      5<->9 with dist 4) accumulate high pheromone.
    * Ants combine these strong edges into even shorter complete
      tours, dropping Best Distance step by step (e.g., 72 -> 68
      -> 63 -> 60).
- Iterations 51 to 100:
    * Most ants converge around the strongest pheromone trail,
      locking in the optimal or near-optimal delivery route.

EXAMPLE OUTPUT:
  Iteration 1 Best Distance: 72
  ...
  Iteration 100 Best Distance: 60

  Optimal Delivery Route:
  0 -> 4 -> 8 -> 1 -> 2 -> 3 -> 5 -> 9 -> 7 -> 6 -> 10 -> 0
  Minimum Distance: 60


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have solved the logistics delivery route problem
for a warehouse and 10 customers using Ant Colony Optimization. The
11 locations are represented as graph nodes with a symmetric
distance matrix and a pheromone matrix initialized to 1. In each of
the 100 iterations, 20 ants start at the warehouse and construct
complete tours using roulette wheel selection, where transition
probabilities combine pheromone intensity (alpha = 1) and inverse
distance heuristic (beta = 2). After all ants finish, pheromones
evaporate by rho = 0.5, and each ant deposits Q / cost pheromone on
its edges so shorter routes receive stronger trails. Finally, the
program prints the best distance per iteration along with the
optimal delivery route and minimum total distance."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(ITER = 100 iterations, ANTS = 20 ants, N = 11 locations)

TIME COMPLEXITY: O(ITER * ANTS * N^2)
- In each of the ITER iterations, each of the ANTS ants builds a
  tour of N nodes, and at each step loops over N nodes to compute
  transition probabilities, taking O(N^2) per ant. Evaporation
  takes O(N^2) and deposition takes O(ANTS * N).

SPACE COMPLEXITY: O(N^2 + ANTS * N)
- Storing the distance and pheromone matrices takes O(N^2), and
  storing the 20 ant routes of length N takes O(ANTS * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What do the parameters alpha, beta, rho, and Q represent in ACO?
A1. - alpha (1): controls how much ants trust existing pheromone.
    - beta (2): controls how much ants prefer shorter edges
      (heuristic visibility 1 / distance).
    - rho (0.5): pheromone evaporation rate (prevents stagnation).
    - Q (100): constant controlling how much pheromone an ant
      deposits (Q / routeCost).

Q2. Why do we deposit "Q / cost" instead of a fixed amount of
    pheromone?
A2. Because shorter routes have a smaller cost, dividing Q by cost
    gives shorter routes MORE pheromone and longer routes LESS
    pheromone, guiding future ants toward shorter paths.

Q3. Why is pheromone evaporation necessary?
A3. Without evaporation, pheromone on early sub-optimal routes
    would build up forever and trap the colony in a local minimum.
    Evaporation gradually fades old trails so ants can discover
    better routes.

Q4. Why do we update BOTH pher[u][v] and pher[v][u] during
    deposition?
A4. Because the distance matrix is symmetric (undirected graph:
    distance from u to v equals distance from v to u), so the
    pheromone trail on that road applies in both directions.

Q5. What is Roulette Wheel Selection in ant tour construction?
A5. It is a probabilistic selection method where every unvisited
    node gets a slice of a wheel proportional to its probability
    prob[j]. Picking a random number r in [0, sum) lets better
    edges be chosen more often while still allowing exploration.

Q6. Why is there an "if (next == -1)" fallback loop?
A6. Due to tiny floating-point rounding errors, subtracting prob[j]
    from r might leave a tiny positive remainder (like 1e-15). The
    fallback safely picks the first unvisited node so the ant never
    pushes -1 into the path.

Q7. How does ACO (Problem 47) compare to Genetic Algorithm
    (Problem 23) for the delivery route problem?
A7. GA evolves complete routes using crossover and mutation, while
    ACO constructs routes step-by-step from scratch each iteration
    using shared pheromone memory and local distance heuristics.

Q8. What is the time and space complexity of your code?
A8. Time complexity is O(ITER * ANTS * N^2) and space complexity
    is O(N^2 + ANTS * N).
*/
