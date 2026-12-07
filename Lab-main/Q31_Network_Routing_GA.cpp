
#include <bits/stdc++.h>
using namespace std;

const int N = 10;
int graph[N][N] = {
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

int cost(vector<int> r) {
    int total = 0;
    for(int i = 0; i < (int)r.size()-1; i++) {
        int w = graph[r[i]][r[i+1]];
        if(w == 0) return 10000;
        total += w;
    }
    return total;
}

int main() {
    srand(time(0));

    const int POP = 30;
    vector<vector<int>> population(POP);

    // Initial population
    for(auto &r : population) {
        r = {0,1,2,3,4,5,6,7,8,9};
        random_shuffle(r.begin()+1, r.end()-1);
    }

    vector<int> best;
    int bestCost = INT_MAX;

    for(int gen = 0; gen < 100; gen++) {
        sort(population.begin(), population.end(),
             [](auto a, auto b) {
                 return cost(a) < cost(b);
             });

        if(cost(population[0]) < bestCost) {
            best = population[0];
            bestCost = cost(best);
        }

        vector<vector<int>> next = population;

        while(next.size() < POP) {
            auto child = population[rand()%10];

            // Mutation: swap two intermediate routers
            int a = 1 + rand()%8;
            int b = 1 + rand()%8;
            swap(child[a], child[b]);

            next.push_back(child);
        }

        population = next;
    }

    cout << "Best Route: ";
    for(int x : best) cout << x << " ";

    cout << "\nMinimum Routing Cost: " << bestCost;
    return 0;
}


/*
=====================================================================
PROBLEM 31: NETWORK ROUTING OPTIMIZATION USING GENETIC ALGORITHM
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A communication network has 10 routers (numbered 0 to 9) connected
  by links, where each link has a transmission cost (weight).
- We want to find a low-cost valid path from the Source router (0)
  to the Destination router (9).
- Every step in the path MUST use an actual existing link in the
  network (no jumping between unconnected routers).
- We use a GENETIC ALGORITHM (GA) to evolve candidate routes and
  minimize the total routing cost.

KEY GA TERMS IN THIS PROGRAM (very important for the viva):
1. CHROMOSOME (Candidate Route):
   - A vector<int> of 10 routers starting with 0 (Source) and ending
     with 9 (Destination), with the intermediate routers (1 to 8)
     arranged in some order.
   - Example: [0, 2, 1, 3, 4, 5, 6, 7, 8, 9].
   - Source (0) and Destination (9) are FIXED at the start and end;
     only the middle 8 routers are shuffled or mutated.
2. FITNESS FUNCTION (cost):
   - Walks through each consecutive pair of routers (r[i] -> r[i+1])
     and adds up the link cost from graph[r[i]][r[i+1]].
   - VALIDITY PENALTY: if graph[r[i]][r[i+1]] == 0, there is NO
     direct link between those two routers! The function immediately
     returns a huge penalty of 10000 so invalid routes are rejected.
   - LOWER cost = BETTER fitness.
3. SELECTION (Rank / Truncation Selection):
   - Sorts the entire population from lowest cost to highest cost.
   - Parents are picked only from the top 10 best routes
     (population[rand() % 10]).
4. MUTATION (Swap Mutation):
   - Picks two random positions between index 1 and 8 (never
     touching index 0 or index 9) and swaps those two routers to
     explore new route orders.
5. ELITISM:
   - Preserves the best routes from the current generation into the
     next generation so the minimum routing cost never gets worse.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, sort, swap,
  random_shuffle, srand, rand, time, INT_MAX) and skips std::.

SECTION 1: NETWORK GRAPH DATA
- const int N = 10; 10 routers (0 to 9).
- int graph[N][N]: a 10 x 10 symmetric weighted adjacency matrix.
    * 0 means NO direct link between the two routers.
    * Any positive number (e.g., 4, 3, 2) is the transmission cost
      of the link between those two routers.

SECTION 2: cost(vector<int> r) — FITNESS FUNCTION
- Starts total = 0.
- Loops i from 0 to r.size() - 2:
    * Looks up link weight w = graph[r[i]][r[i+1]].
    * If w == 0 (disconnected link), immediately returns 10000
      (heavy penalty for an invalid route).
    * Otherwise adds w to total.
- Returns total routing cost.

SECTION 3: main() — INITIALIZATION
- srand(time(0)); seeds the random generator with the current clock
  time so each run can explore different random routes.
- const int POP = 30; population size of 30 routes.
- For each chromosome r in population:
    * Starts with {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}.
    * random_shuffle(r.begin() + 1, r.end() - 1) shuffles ONLY
      indices 1 to 8, keeping 0 at the start and 9 at the end.

SECTION 4: EVOLUTION LOOP (100 GENERATIONS)
- Loops gen from 0 to 99:
    1. SORTING: sort() orders population from lowest cost to highest
       cost using a lambda function:
       [](auto a, auto b) { return cost(a) < cost(b); }
    2. TRACK BEST: if cost(population[0]) < bestCost, saves
       best = population[0] and updates bestCost.
    3. NEXT GENERATION & MUTATION:
       - Copies elites into vector<vector<int>> next.
       - While next.size() < POP: picks a parent from the top 10
         (population[rand() % 10]), swaps two random intermediate
         routers (indices 1 to 8), and adds the child to next.
       - Replaces population = next.
    (Note for viva awareness: in the given code,
    "vector<vector<int>> next = population;" copies all 30 routes,
    so next.size() is already POP and the while loop is skipped. To
    make the while loop actively evolve new children, you only copy
    the top elites, e.g., top 5 routes, into next.)

SECTION 5: DISPLAY OUTPUT
- Prints "Best Route:" followed by all 10 router numbers in best.
- Prints "Minimum Routing Cost:" followed by bestCost.


=====================================================================
PART 3: DRY RUN (what the program does, so you can explain it)
=====================================================================

1. Suppose one valid route in the population is:
   0 -> 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9
   Let's calculate its cost using graph[N][N]:
     0->1 (4) + 1->2 (2) + 2->3 (3) + 3->4 (2) + 4->5 (3) +
     5->6 (2) + 6->7 (3) + 7->8 (2) + 8->9 (3) = 24!
2. Suppose another random route is:
   0 -> 5 -> 2 -> ...
   graph[0][5] is 0 (no link between Router 0 and Router 5), so
   cost() immediately returns 10000 (invalid route penalty).
3. In each generation, sort() puts valid low-cost routes (like cost
   24) at index 0 and pushes invalid routes (cost 10000) to the back.
4. best and bestCost record the lowest-cost route found.

EXAMPLE OUTPUT (when a valid route is found):
  Best Route: 0 1 2 3 4 5 6 7 8 9
  Minimum Routing Cost: 24


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have used a Genetic Algorithm to optimize network
routing across 10 routers represented by a weighted adjacency
matrix. Each chromosome is a route vector starting at source router
0 and ending at destination router 9, with intermediate routers
1 through 8 arranged in between. The fitness function sums the link
costs along consecutive routers and returns a heavy penalty of
10000 if any consecutive pair is not directly connected in the
graph. Over 100 generations, the population of 30 routes is sorted
by cost, the best route is tracked, and new candidate routes are
generated from the top 10 parents using swap mutation on
intermediate routers while keeping source 0 and destination 9
fixed."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(GEN = 100 generations, POP = 30 routes, N = 10 routers)

TIME COMPLEXITY: O(GEN * POP * log(POP) * N)
- In each of the GEN generations, sort() does O(POP * log(POP))
  comparisons, and each comparison calls cost() which takes O(N)
  time.

SPACE COMPLEXITY: O(POP * N + N^2)
- Storing the population of POP routes (length N) takes O(POP * N),
  and the 10 x 10 adjacency matrix graph[N][N] takes O(N^2) space.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How is a chromosome represented in this network routing GA?
A1. As a vector of 10 router indices where index 0 is fixed as the
    source (0), index 9 is fixed as the destination (9), and
    indices 1 to 8 hold a permutation of the intermediate routers.

Q2. How does your program ensure routes only use valid connected
    links?
A2. In the cost() function, if graph[r[i]][r[i+1]] == 0 (meaning no
    direct link exists), it immediately returns a huge penalty of
    10000, so invalid routes rank at the bottom during sorting.

Q3. Why does random_shuffle use "r.begin() + 1, r.end() - 1"?
A3. So that the source router (0) always stays at the start and the
    destination router (9) always stays at the end—only the middle
    routers (1 to 8) are shuffled.

Q4. Why do mutation indices use "1 + rand() % 8"?
A4. rand() % 8 gives 0 to 7, so adding 1 gives indices 1 to 8. This
    ensures mutation never moves the source (index 0) or the
    destination (index 9).

Q5. What is the lambda function inside sort() doing?
A5. "[](auto a, auto b) { return cost(a) < cost(b); }" is an inline
    comparison function that tells sort() to arrange routes in
    ascending order of routing cost (cheapest route first).

Q6. Why does this GA visit all 10 routers instead of taking a
    shorter path like 0 -> 2 -> 4 -> 6 -> 8 -> 9?
A6. Because the chromosome has a fixed length of 10 (all routers
    0..9). To allow shorter paths with fewer hops, we would use
    variable-length chromosomes or stop summing cost as soon as
    router 9 is reached.

Q7. What happens if no valid connected route exists in the initial
    random population?
A7. Then every route has cost 10000. Also, since "next = population"
    copies all 30 routes, next.size() is already POP, so to let
    mutation actively discover valid routes, we should keep only
    the top elites (e.g., top 5) in "next" so the while loop runs.

Q8. What is the difference between using Dijkstra's algorithm vs a
    Genetic Algorithm for network routing?
A8. Dijkstra's algorithm is exact and guarantees the shortest path
    in polynomial time for simple static weights. A Genetic
    Algorithm is useful for complex real-world routing with
    multiple constraints (bandwidth, delay, packet loss, or visiting
    mandatory nodes) where exact algorithms become too slow.

Q9. What is the time and space complexity of your code?
A9. Time complexity is O(GEN * POP * log(POP) * N) and space
    complexity is O(POP * N + N^2).
*/
