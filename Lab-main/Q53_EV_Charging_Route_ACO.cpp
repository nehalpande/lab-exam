#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N=6, ants=50, iterations=100;
    const int battery=10;
    int dist[N][N]={
        {0,4,6,0,0,0},
        {4,0,0,3,5,0},
        {6,0,0,2,0,0},
        {0,3,2,0,0,4},
        {0,5,0,0,0,3},
        {0,0,0,4,3,0}
    };
    // Nodes 0 and 5 are start and destination.
    // Nodes 2 and 3 are charging stations.
    bool charger[N]={false,false,true,true,true,false};
    double pher[N][N];
    for(auto &row:pher) fill(row,row+N,1.0);

    vector<int> best;
    double bestCost=1e9;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            vector<int> path={0};
            bool visited[N]={};
            visited[0]=true;
            int u=0, remaining=battery, cost=0;

            for(int step=0;step<N*2 && u!=5;step++) {
                vector<int> choices;
                double total=0, p[N]={};

                for(int v=0;v<N;v++) {
                    if(dist[u][v]>0 && !visited[v] &&
                       dist[u][v]<=remaining) {
                        p[v]=pher[u][v]/dist[u][v];
                        total+=p[v];
                        choices.push_back(v);
                    }
                }
                if(choices.empty()) break;

                double x=(double)rand()/RAND_MAX*total;
                int v=choices.back();
                for(int j:choices) {
                    x-=p[j];
                    if(x<=0) {v=j;break;}
                }

                cost+=dist[u][v];
                remaining-=dist[u][v];
                u=v;
                path.push_back(u);
                visited[u]=true;
                if(charger[u]) remaining=battery;
            }

            if(u==5 && cost<bestCost) {
                bestCost=cost;
                best=path;
            }

            for(int i=0;i<N;i++)
                for(int j=0;j<N;j++) pher[i][j]*=0.8;

            if(u==5)
                for(int i=0;i+1<path.size();i++)
                    pher[path[i]][path[i+1]]+=1.0/cost;
        }
    }

    if(best.empty()) cout<<"No feasible route found";
    else {
        cout<<"Best EV Route: ";
        for(int x:best) cout<<x<<" ";
        cout<<"\nTotal Distance: "<<bestCost;
    }
}


/*
=====================================================================
PROBLEM 53: ELECTRIC VEHICLE (EV) ROUTE PLANNING WITH CHARGING
            STATIONS USING ANT COLONY OPTIMIZATION (ACO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- An electric vehicle (EV) must travel from a Start location
  (Node 0) to a Destination (Node 5) across a 6-node city network.
- The EV starts with a limited battery capacity of 10 units
  (1 unit of distance consumes 1 unit of battery).
- Certain nodes (Nodes 2, 3, and 4 in charger[]) have CHARGING
  STATIONS. Whenever the EV visits a charging station, its battery
  recharges back to full capacity (10 units).
- Because the shortest total distance to Node 5 is 11 units (which
  is GREATER than the battery capacity of 10!), the EV CANNOT reach
  Node 5 without stopping at a charging station along the way.
- We use ANT COLONY OPTIMIZATION (ACO) with 50 ants over 100
  iterations to find the shortest feasible EV route.

HOW DOES ACO HANDLE BATTERY CONSTRAINTS?
1. FEASIBLE NEIGHBOR FILTERING:
   - From current node u, an ant is ONLY allowed to move to an
     unvisited connected neighbor v if the EV has enough battery
     to reach it:
         dist[u][v] <= remaining
   - If no neighbor is reachable with the remaining battery, the
     ant stops (stranded / dead end).
2. PHEROMONE + DISTANCE HEURISTIC:
   - For every reachable neighbor v, the transition weight is:
         p[v] = pher[u][v] / dist[u][v]
   - Shorter roads (smaller dist[u][v]) and stronger pheromone
     trails get higher probabilities in ROULETTE WHEEL SELECTION.
3. BATTERY RECHARGING:
   - Moving from u to v reduces remaining battery by dist[u][v].
   - If charger[v] is true, remaining battery resets to 10
     (remaining = battery).
4. EVAPORATION & DEPOSITION:
   - All pheromones evaporate by 20% (* 0.8) so older trails fade.
   - ONLY ants that successfully reach Destination Node 5 deposit
     (1.0 / cost) pheromone along their directed route edges.
     Shorter routes have smaller cost, so they get MORE pheromone!


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, vector, fill, rand,
  RAND_MAX) and skips writing std::.

SECTION 1: CITY GRAPH, BATTERY & CHARGING STATIONS
- const int N = 6, ants = 50, iterations = 100;
  6 locations, 50 ants per iteration, 100 iterations.
- const int battery = 10; maximum battery capacity (in distance
  units).
- int dist[N][N]: 6 x 6 symmetric distance/energy matrix
  (0 = no direct road).
- bool charger[N] = {false, false, true, true, true, false};
  marks which nodes have charging stations (Nodes 2, 3, and 4).
- double pher[N][N]; initialized to 1.0 using fill(row, row+N, 1.0).
- vector<int> best; and double bestCost = 1e9; track the shortest
  feasible EV route.

SECTION 2: MAIN ACO LOOP (100 ITERATIONS x 50 ANTS)
- For each iteration (it = 0..99) and each ant (a = 0..49):
    1. INITIALIZE ANT: starts at u = 0, path = {0},
       visited[0] = true, remaining = battery (10), cost = 0.
    2. STEP LOOP (while step < N*2 and u != 5):
       - Checks all nodes v = 0..5: if there is a road
         (dist[u][v] > 0), v is unvisited, AND dist[u][v] <=
         remaining, computes p[v] = pher[u][v] / dist[u][v], adds
         to total, and saves v in choices.
       - If choices is empty (no reachable neighbor), breaks.
       - Uses Roulette Wheel Selection (random x in [0, total])
         to pick next node v (defaulting to choices.back() as a
         safe fallback).
       - Updates cost += dist[u][v], remaining -= dist[u][v],
         moves to u = v, adds u to path, and marks visited[u] = true.
       - If charger[u] is true, recharges: remaining = battery (10).
    3. UPDATE BEST ROUTE:
       - If the ant reached Destination 5 (u == 5) and
         cost < bestCost, updates bestCost and best = path.
    4. PHEROMONE EVAPORATION:
       - Multiplies every pher[i][j] by 0.8 (20% decay).
    5. PHEROMONE DEPOSITION:
       - If u == 5 (successful arrival), adds 1.0 / cost to
         pher[path[i]][path[i+1]] for every edge in the route.

SECTION 3: DISPLAY OUTPUT
- If best is empty, prints "No feasible route found".
- Otherwise prints "Best EV Route:" with all nodes in best,
  followed by "Total Distance:" and bestCost.


=====================================================================
PART 3: DRY RUN (tracing feasible routes from Node 0 to Node 5)
=====================================================================

Starting at Node 0 with battery = 10:

1. ROUTE A: 0 -> 1 -> 3 -> 5  (OPTIMAL!)
   - 0 -> 1: distance 4, remaining = 10 - 4 = 6.
   - 1 -> 3: distance 3, remaining = 6 - 3 = 3.
             Node 3 is a CHARGER -> recharges to 10!
   - 3 -> 5: distance 4, remaining = 10 - 4 = 6. Reached Node 5!
   - Total Distance = 4 + 3 + 4 = 11.

2. ROUTE B: 0 -> 1 -> 4 -> 5
   - 0 -> 1 (4, rem=6) -> 4 (5, rem=1 -> recharges to 10)
     -> 5 (3, rem=7).
   - Total Distance = 4 + 5 + 3 = 12.

3. ROUTE C: 0 -> 2 -> 3 -> 5
   - 0 -> 2 (6, rem=4 -> recharges to 10) -> 3 (2, rem=8 ->
     recharges to 10) -> 5 (4, rem=6).
   - Total Distance = 6 + 2 + 4 = 12.

- Because Route A (distance 11) is shorter than Routes B and C
  (distance 12), ants on Route A deposit more pheromone (1/11 >
  1/12), and ACO converges to 0 -> 1 -> 3 -> 5.

EXPECTED OUTPUT:
  Best EV Route: 0 1 3 5
  Total Distance: 11


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have developed an Ant Colony Optimization route
planner for an electric vehicle with a battery capacity of 10 units
traveling from Node 0 to Node 5 across a 6-node city graph. Road
distances are stored in a 6 by 6 matrix, charging stations are
marked in a boolean array, and pheromones start at 1.0. In each of
the 100 iterations, 50 ants build routes by only considering
unvisited neighbors within their remaining battery range, choosing
the next node via roulette wheel selection using pheromone divided
by distance. Whenever an ant visits a charging station, its
remaining battery resets to 10. After 20% pheromone evaporation,
only ants that reach Node 5 deposit 1 divided by total distance on
their path, converging to the optimal route 0 -> 1 -> 3 -> 5 with
a total distance of 11."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(ITER = 100 iterations, ANTS = 50 ants, N = 6 locations)

TIME COMPLEXITY: O(ITER * ANTS * N^2)
- In each iteration, each ant takes at most N steps (since visited[]
  prevents revisiting nodes), scanning N neighbors per step in
  O(N^2), and evaporates the N x N pheromone matrix in O(N^2).

SPACE COMPLEXITY: O(N^2)
- Storing the distance matrix dist[N][N] and pheromone matrix
  pher[N][N] takes O(N^2) memory, while path, visited, and charger
  arrays take O(N).


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. How does your program enforce the EV's battery capacity
    constraint?
A1. Before adding any neighbor v to "choices", it checks
    "dist[u][v] <= remaining". If the road requires more energy
    than the battery currently has, the EV is not allowed to take
    that road.

Q2. What happens when the EV reaches a charging station?
A2. After moving to node u and subtracting dist[u][v] from
    remaining battery, the line "if (charger[u]) remaining = battery;"
    recharges the battery back to full capacity (10 units).

Q3. Why is pheromone deposited ONLY when "u == 5"?
A3. Because an ant that runs out of battery or hits a dead end
    never reached the destination. Only ants that successfully
    arrive at Node 5 should reinforce their route with pheromone.

Q4. Explain the transition probability "pher[u][v] / dist[u][v]".
A4. It combines learned pheromone intensity (pher[u][v]) with the
    inverse distance heuristic (1 / dist[u][v]), making shorter
    roads with stronger pheromone trails more likely to be selected.

Q5. Why couldn't the EV reach Node 5 without charging?
A5. The shortest possible path from Node 0 to Node 5 has a total
    distance of 11 units, which exceeds the EV's maximum battery
    capacity of 10 units—so at least one charging stop (at Node 3)
    is mandatory.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(ITER * ANTS * N^2) and space complexity
    is O(N^2).
*/
