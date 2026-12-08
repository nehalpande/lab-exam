
#include <bits/stdc++.h>
using namespace std;

const int N = 8;
const int ANTS = 20;

int road[N][N] = {
    {0,4,3,0,0,0,0,0},
    {4,0,2,5,0,0,0,0},
    {3,2,0,3,4,0,0,0},
    {0,5,3,0,2,6,0,0},
    {0,0,4,2,0,3,5,0},
    {0,0,0,6,3,0,2,4},
    {0,0,0,0,5,2,0,3},
    {0,0,0,0,0,4,3,0}
};

double pher[N][N];

int pathCost(vector<int> path) {
    int total = 0;

    for(int i = 0; i+1 < path.size(); i++)
        total += road[path[i]][path[i+1]];

    return total;
}

bool findPath(int u, vector<int>& path,
              bool visited[]) {
    if(u == 7) return true;

    for(int v = 0; v < N; v++) {
        if(road[u][v] > 0 && !visited[v]) {
            visited[v] = true;
            path.push_back(v);

            if(findPath(v,path,visited))
                return true;

            path.pop_back();
            visited[v] = false;
        }
    }

    return false;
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

            while(path.back() != 7) {
                int u = path.back();
                vector<double> prob(N,0);
                double sum = 0;

                for(int v = 0; v < N; v++) {
                    if(road[u][v] && !visited[v]) {
                        prob[v] = pow(pher[u][v],alpha)
                            * pow(1.0/road[u][v],beta);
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

            if(path.back() == 7) {
                int cost = pathCost(path);

                paths.push_back(path);

                if(cost < bestCost) {
                    bestCost = cost;
                    bestPath = path;
                }
            }
        }

        // Evaporation
        for(int i = 0; i < N; i++)
            for(int j = 0; j < N; j++)
                pher[i][j] *= (1-rho);

        // Deposition
        for(auto path : paths) {
            int cost = pathCost(path);

            for(int i = 0; i+1 < path.size(); i++) {
                int u = path[i], v = path[i+1];
                pher[u][v] += Q/cost;
                pher[v][u] += Q/cost;
            }
        }
    }

    if(bestPath.empty()) {
        cout << "No route found";
        return 0;
    }

    cout << "Best Ambulance Route:\n";

    for(int x : bestPath)
        cout << x << " -> ";

    cout << "\nMinimum Travelling Time: "
         << bestCost << " minutes";

    return 0;
}



/*
=====================================================================
PROBLEM 48: AMBULANCE ROUTE OPTIMIZATION USING ANT COLONY
            OPTIMIZATION (ACO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- An ambulance needs to travel from a Hospital (Node 0) to an
  Emergency Location (Node 7) through a city road network of
  N = 8 intersections (Nodes 0 to 7).
- Each road between two intersections has a travelling time in
  minutes (0 means there is NO direct road between them).
- Unlike Problem 47 (TSP, where the vehicle must visit EVERY node
  and return to 0), here the ambulance only needs the SHORTEST-TIME
  PATH from Node 0 to Node 7—it does NOT need to visit every
  intersection!
- We use ANT COLONY OPTIMIZATION (ACO) to find the fastest route.

HOW DOES ACO WORK FOR SHORTEST-PATH ROUTING?
- In every iteration, 20 ants start at the Hospital (Node 0) and
  walk intersection by intersection until they reach the Emergency
  Location (Node 7) or hit a dead end.
- At each intersection u, an ant chooses the next unvisited
  connected intersection v using:
    1. PHEROMONE INTENSITY (pher[u][v]^alpha): how many ants used
       this road successfully in earlier iterations.
    2. HEURISTIC VISIBILITY ((1 / road[u][v])^beta): shorter-time
       roads look more attractive right away.
    3. ROULETTE WHEEL SELECTION: picks the next intersection
       probabilistically so better roads are chosen more often
       while still allowing exploration.
- After all 20 ants finish:
    * PHEROMONE EVAPORATION: multiplies all pheromones by
      (1 - rho) = 0.5 so old bad routes fade away.
    * PHEROMONE DEPOSITION: only ants that successfully reached
      Node 7 deposit (Q / cost) pheromone along their road edges.
      Faster routes have a smaller cost, so they get MORE pheromone!


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, vector, pow, srand, rand,
  time, INT_MAX) and skips writing std::.

SECTION 1: ROAD NETWORK DATA
- const int N = 8; 8 intersections (0 = Hospital, 7 = Emergency).
- const int ANTS = 20; 20 ants per iteration.
- int road[N][N]: an 8 x 8 symmetric adjacency matrix storing
  travelling time in minutes (0 = no direct road).
- double pher[N][N]: stores pheromone intensity on every road.

SECTION 2: pathCost(vector<int> path)
- Sums road[path[i]][path[i+1]] for all consecutive intersections
  in the path and returns total travelling time in minutes.
- (Note: findPath() is a helper DFS function defined in the file,
  though main() builds paths directly using ACO probabilities.)

SECTION 3: main() — PARAMETERS & INITIALIZATION
- srand(time(0)); seeds the random number generator.
- Sets ACO parameters:
    * alpha = 1 (pheromone importance)
    * beta  = 2 (travel-time heuristic importance)
    * rho   = 0.5 (50% pheromone evaporation per iteration)
    * Q     = 100 (pheromone deposit constant)
- Initializes pher[i][j] = 1 for all roads and sets
  bestCost = INT_MAX.

SECTION 4: MAIN ACO LOOP (100 ITERATIONS)
- For each iteration t (0..99):
    1. ANT ROUTE CONSTRUCTION (for each of the 20 ants):
       - Starts path = {0} and marks visited[0] = true.
       - Loops while path.back() != 7:
           * Checks all unvisited neighbors v where road[u][v] > 0
             and computes transition weights prob[v] and their sum.
             (Note for viva awareness: in the standard ACO formula,
             prob[v] = pow(pher[u][v], alpha) * pow(1.0/road[u][v],
             beta) uses multiplication "*"; if a "-" typo appears in
             the file, it should be "*" for proper probabilities.)
           * If sum == 0 (dead end—no unvisited roads left), breaks
             out of the while loop.
           * Uses Roulette Wheel Selection (random r in [0, sum))
             to pick the next intersection "next", with a fallback
             loop in case of floating-point rounding.
           * Adds next to path and marks visited[next] = true.
       - If the ant actually reached Node 7 (path.back() == 7):
           * Computes cost = pathCost(path), saves path into paths,
             and updates bestCost and bestPath if cost < bestCost.
    2. PHEROMONE EVAPORATION:
       - Multiplies every pher[i][j] by (1 - rho) = 0.5.
    3. PHEROMONE DEPOSITION:
       - For every successful path in paths, adds Q / cost to both
         pher[u][v] and pher[v][u] (symmetric two-way roads).

SECTION 5: DISPLAY OUTPUT
- If bestPath is empty, prints "No route found".
- Otherwise prints "Best Ambulance Route:" with all intersections
  in bestPath, followed by "Minimum Travelling Time: ... minutes".


=====================================================================
PART 3: DRY RUN (shortest route in this 8-node road network)
=====================================================================

Let's trace the fastest route from Hospital (0) to Emergency (7):
- Possible routes ants explore:
    * 0 -> 1 (4) -> 3 (5) -> 5 (6) -> 7 (4)  = 19 minutes
    * 0 -> 2 (3) -> 4 (4) -> 6 (5) -> 7 (3)  = 15 minutes
    * 0 -> 2 (3) -> 4 (4) -> 5 (3) -> 7 (4)  = 14 minutes (FASTEST!)
- Over 100 iterations:
    * Ants that find the 14-minute route deposit Q / 14 = 7.14
      pheromone per edge, whereas a 19-minute route deposits only
      Q / 19 = 5.26.
    * Evaporation fades slower routes, and the swarm converges on
      the 14-minute optimal ambulance route.

EXPECTED OUTPUT:
  Best Ambulance Route:
  0 -> 2 -> 4 -> 5 -> 7 ->
  Minimum Travelling Time: 14 minutes


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have used Ant Colony Optimization to find the
minimum-time ambulance route from the hospital at Node 0 to the
emergency location at Node 7 across an 8-intersection road network.
Road travelling times are stored in an 8 by 8 adjacency matrix,
and pheromone values start at 1. In each of the 100 iterations,
20 ants walk from Node 0 toward Node 7, selecting the next
unvisited connected intersection via roulette wheel selection based
on pheromone intensity (alpha = 1) and inverse travelling time
(beta = 2). After all ants finish, pheromones evaporate by 50% and
only ants that successfully reached Node 7 deposit Q divided by
travel time onto their edges. Over 100 iterations, the colony
converges to the shortest-time route of 14 minutes."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(ITER = 100 iterations, ANTS = 20 ants, N = 8 intersections)

TIME COMPLEXITY: O(ITER * ANTS * N^2)
- In each of the ITER iterations, each of the ANTS ants takes at
  most N steps, and at each step scans up to N neighbors to compute
  transition probabilities, taking O(N^2) per ant. Evaporation
  takes O(N^2) and deposition takes O(ANTS * N).

SPACE COMPLEXITY: O(N^2 + ANTS * N)
- Storing the road and pheromone matrices takes O(N^2), and
  storing up to ANTS successful paths (each of length <= N) takes
  O(ANTS * N) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is this ambulance routing problem (Problem 48) different
    from the logistics delivery problem (Problem 47)?
A1. Problem 47 is a TSP (must visit ALL nodes and return to 0).
    Problem 48 is a point-to-point shortest path problem (start at
    Node 0 and stop as soon as Node 7 is reached, without needing
    to visit every intersection).

Q2. Why do we check "if (sum == 0) break;" inside the ant's while
    loop?
A2. Because in a sparse road network, an ant might walk into a dead
    end where all neighboring intersections are already visited.
    When sum == 0, no valid move exists, so the ant stops early.

Q3. Why do we check "if (path.back() == 7)" before saving a path
    and depositing pheromone?
A3. Only ants that actually reached the emergency location (Node 7)
    completed a valid route. Ants that got stuck in a dead end
    must NOT deposit pheromone or update bestPath.

Q4. What do alpha, beta, rho, and Q control in this program?
A4. alpha (1) weights pheromone intensity, beta (2) weights the
    inverse travel-time heuristic (1 / road[u][v]), rho (0.5) is
    the evaporation rate, and Q (100) scales the pheromone
    deposited (Q / cost).

Q5. Why does pheromone deposition update both pher[u][v] and
    pher[v][u]?
A5. Because the city roads in road[N][N] are two-way (undirected
    symmetric graph), so pheromone is deposited symmetrically on
    the road segment.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(ITER * ANTS * N^2) and space complexity
    is O(N^2 + ANTS * N).
*/
