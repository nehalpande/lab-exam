#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N=5, ants=30, iterations=100;
    int cost[N][N]={
        {0,4,3,0,0},
        {4,0,2,5,0},
        {3,2,0,3,6},
        {0,5,3,0,2},
        {0,0,6,2,0}
    };
    double pher[N][N];
    for(auto &r:pher) fill(r,r+N,1.0);

    vector<pair<int,int>> bestEdges;
    int bestCost=INT_MAX;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            bool used[N]={};
            used[0]=true;
            vector<pair<int,int>> edges;
            int total=0;

            while(edges.size()<N-1) {
                double sum=0, p[N][N]={};
                for(int i=0;i<N;i++) if(used[i])
                    for(int j=0;j<N;j++)
                        if(!used[j]&&cost[i][j]>0) {
                            p[i][j]=pher[i][j]/cost[i][j];
                            sum+=p[i][j];
                        }

                if(sum==0) break;
                double x=(double)rand()/RAND_MAX*sum;
                int u=-1,v=-1;

                for(int i=0;i<N&&u==-1;i++)
                    for(int j=0;j<N;j++) if(p[i][j]>0) {
                        x-=p[i][j];
                        if(x<=0) {u=i;v=j;break;}
                    }

                if(u==-1) break;
                used[v]=true;
                edges.push_back({u,v});
                total+=cost[u][v];
            }

            if(edges.size()==N-1 && total<bestCost) {
                bestCost=total;
                bestEdges=edges;
            }

            for(auto &r:pher)
                for(double &x:r) x*=0.8;

            if(edges.size()==N-1)
                for(auto [u,v]:edges)
                    pher[u][v]+=1.0/total, pher[v][u]+=1.0/total;
        }
    }

    if(bestEdges.empty()) cout<<"No connected network found";
    else {
        cout<<"Selected Pipeline Connections:\n";
        for(auto [u,v]:bestEdges)
            cout<<u<<" -- "<<v<<" Cost: "<<cost[u][v]<<"\n";
        cout<<"Total Installation Cost: "<<bestCost;
    }
}


/*
=====================================================================
PROBLEM 54: WATER DISTRIBUTION PIPELINE NETWORK DESIGN USING ANT
            COLONY OPTIMIZATION (ACO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A municipality wants to connect a central water reservoir (Node 0)
  to 4 residential areas (Nodes 1, 2, 3, 4), making N = 5 nodes.
- Each possible pipeline between two locations has an installation
  cost (0 means no direct pipeline can be laid between them).
- The goal is to connect ALL 5 locations into a single connected
  network with the MINIMUM total installation cost and NO redundant
  loops—this is the MINIMUM SPANNING TREE (MST) problem!
- A spanning tree connecting N nodes always needs exactly N - 1
  edges (here, 5 - 1 = 4 pipelines).
- We solve this using ANT COLONY OPTIMIZATION (ACO) combined with
  a Prim's-like tree-building process.

HOW DOES ACO BUILD A SPANNING TREE?
1. GROWING THE NETWORK FROM NODE 0:
   - Each ant starts with only the reservoir (Node 0) connected
     (used[0] = true) and 0 pipelines.
   - At each step, the ant looks at EVERY possible pipeline (i, j)
     that connects an ALREADY-CONNECTED node i (used[i] == true) to
     an UNCONNECTED node j (used[j] == false).
   - Connecting a connected node to an unconnected node guarantees
     the network stays connected and NEVER forms a cycle!
2. PHEROMONE + COST HEURISTIC:
   - For each valid candidate pipeline (i, j), its probability
     weight is:
         p[i][j] = pher[i][j] / cost[i][j]
   - Cheaper pipelines (smaller cost[i][j]) and stronger pheromone
     trails get higher chances in ROULETTE WHEEL SELECTION.
   - The ant repeats this until it has picked N - 1 = 4 pipelines
     (all 5 locations connected).
3. PHEROMONE EVAPORATION & DEPOSITION:
   - Evaporation: multiplies all pheromones by 0.8 (20% decay).
   - Deposition: if the ant successfully built a complete spanning
     tree (edges.size() == N - 1), it deposits (1.0 / total)
     pheromone symmetrically on both pher[u][v] and pher[v][u].
     Lower-cost networks deposit MORE pheromone!


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, vector, pair, fill, rand,
  RAND_MAX, INT_MAX) and skips writing std::.

SECTION 1: NETWORK GRAPH & PHEROMONE INITIALIZATION
- const int N = 5, ants = 30, iterations = 100;
  5 locations, 30 ants per iteration, 100 iterations.
- int cost[N][N]: 5 x 5 symmetric pipeline installation cost matrix
  (0 = no possible pipeline).
- double pher[N][N]; initialized to 1.0 for all pairs using
  fill(r, r + N, 1.0).
- vector<pair<int, int>> bestEdges; and int bestCost = INT_MAX;
  track the lowest-cost connected pipeline network found.

SECTION 2: MAIN ACO LOOP (100 ITERATIONS x 30 ANTS)
- For each iteration (it = 0..99) and each ant (a = 0..29):
    1. INITIALIZE TREE: sets used[N] = {}, marks used[0] = true
       (start from reservoir), empty edges list, and total = 0.
    2. TREE CONSTRUCTION (while edges.size() < N - 1):
       - Scans all pairs (i, j) where used[i] is true, used[j] is
         false, and cost[i][j] > 0.
       - Computes p[i][j] = pher[i][j] / cost[i][j] and adds to sum.
       - If sum == 0 (graph is disconnected), breaks early.
       - Uses Roulette Wheel Selection (random x in [0, sum]) to
         pick one pipeline (u, v).
       - Marks used[v] = true, pushes {u, v} to edges, and adds
         cost[u][v] to total.
    3. UPDATE BEST NETWORK:
       - If edges.size() == N - 1 (all nodes connected) and
         total < bestCost, updates bestCost and bestEdges = edges.
    4. PHEROMONE EVAPORATION:
       - Multiplies every pher[i][j] by 0.8 (20% decay).
    5. PHEROMONE DEPOSITION:
       - If edges.size() == N - 1, adds 1.0 / total to both
         pher[u][v] and pher[v][u] for every selected pipeline.

SECTION 3: DISPLAY OUTPUT
- If bestEdges is empty, prints "No connected network found".
- Otherwise prints "Selected Pipeline Connections:" listing each
  selected pipeline "u -- v Cost: cost[u][v]" using structured
  bindings (auto [u, v]), followed by "Total Installation Cost:".


=====================================================================
PART 3: DRY RUN (finding the optimal pipeline network)
=====================================================================

Available pipelines and costs:
  (0,1)=4, (0,2)=3, (1,2)=2, (1,3)=5, (2,3)=3, (2,4)=6, (3,4)=2

Tracing how an ant builds the Minimum Spanning Tree from Node 0:
1. Start: used = {0}.
   - Candidate edges: (0,1) cost 4, (0,2) cost 3.
   - (0,2) is cheaper (higher heuristic 1/3 > 1/4) -> picks 0 -- 2
     (Cost 3). Now used = {0, 2}.
2. Candidate edges from {0, 2} to {1, 3, 4}:
   - (0,1)=4, (2,1)=2, (2,3)=3, (2,4)=6.
   - (2,1) is cheapest (cost 2) -> picks 2 -- 1 (Cost 2).
     Now used = {0, 1, 2}.
3. Candidate edges from {0, 1, 2} to {3, 4}:
   - (1,3)=5, (2,3)=3, (2,4)=6.
   - (2,3) is cheapest (cost 3) -> picks 2 -- 3 (Cost 3).
     Now used = {0, 1, 2, 3}.
4. Candidate edges from {0, 1, 2, 3} to {4}:
   - (2,4)=6, (3,4)=2.
   - (3,4) is cheapest (cost 2) -> picks 3 -- 4 (Cost 2).
     Now used = {0, 1, 2, 3, 4} (all 5 nodes connected!).

Total Installation Cost = 3 + 2 + 3 + 2 = 10 (Optimal MST!).

EXPECTED OUTPUT:
  Selected Pipeline Connections:
  0 -- 2 Cost: 3
  2 -- 1 Cost: 2
  2 -- 3 Cost: 3
  3 -- 4 Cost: 2
  Total Installation Cost: 10


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have used Ant Colony Optimization to design a
minimum-cost water pipeline network connecting a central reservoir
at Node 0 to 4 residential areas, which is a Minimum Spanning Tree
problem. Pipeline installation costs are stored in a 5 by 5
symmetric matrix, and pheromones are initialized to 1.0. Over 100
iterations, 30 ants each grow a connected tree from Node 0 by
repeatedly selecting an edge from an already-connected node to an
unconnected node using roulette wheel selection with probability
pheromone divided by cost—preventing cycles. After 20% pheromone
evaporation, ants that connect all 5 nodes deposit 1 divided by
total cost symmetrically on their chosen pipelines. Finally, the
program outputs the optimal 4-pipeline network with a minimum
installation cost of 10."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(ITER = 100 iterations, ANTS = 30 ants, N = 5 locations)

TIME COMPLEXITY: O(ITER * ANTS * N^3)
- In each iteration, each ant adds N - 1 edges, and for each edge
  it scans the N x N matrix of candidate connections in O(N^2),
  taking O(N^3) per ant. Evaporation takes O(N^2).

SPACE COMPLEXITY: O(N^2)
- Storing the cost[N][N], pher[N][N], and probability p[N][N]
  matrices takes O(N^2) memory, while edges and used take O(N).


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What graph problem is this water distribution network actually
    solving?
A1. The Minimum Spanning Tree (MST) problem—connecting all N nodes
    with exactly N - 1 edges and no cycles at the lowest possible
    total cost.

Q2. How does your ACO prevent cycles (redundant loops) in the
    pipeline network?
A2. At every step, an ant only considers edges (i, j) where
    "used[i] == true" (already in the network) and "used[j] == false"
    (not yet in the network). Connecting a new node to an existing
    tree can never create a cycle.

Q3. Why does the while loop stop at "edges.size() < N - 1"?
A3. Because a spanning tree connecting N nodes always has exactly
    N - 1 edges (for 5 locations, 4 pipelines are sufficient to
    connect everything).

Q4. Explain the heuristic "pher[i][j] / cost[i][j]".
A4. It combines learned pheromone intensity (pher[i][j]) with the
    inverse installation cost (1 / cost[i][j]), so cheaper
    pipelines with stronger pheromone are chosen more frequently.

Q5. Why is pheromone updated on BOTH pher[u][v] and pher[v][u]?
A5. Because pipelines are undirected connections (laying a pipe
    between u and v is the same as between v and u), so the
    pheromone matrix stays symmetric.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(ITER * ANTS * N^3) and space complexity
    is O(N^2).
*/
