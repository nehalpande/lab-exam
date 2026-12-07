#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;

char nodes[N] = {'S', 'A', 'B', 'C', 'D', 'G'};

int graph[N][N] = {
    {0, 2, 4, 0, 0, 0},
    {2, 0, 1, 3, 0, 0},
    {4, 1, 0, 0, 2, 0},
    {0, 3, 0, 0, 0, 4},
    {0, 0, 2, 0, 0, 3},
    {0, 0, 0, 4, 3, 0}
};

// Estimated straight-line distances
int h[N] = {8, 6, 5, 3, 3, 0};

// 2. Display OPEN and CLOSED lists
void display(int g[], bool closed[])
{
    cout << "OPEN: ";

    for (int i = 0; i < N; i++)
    {
        if (!closed[i] && g[i] != INT_MAX)
        {
            cout << nodes[i]
                 << "(f=" << g[i] + h[i] << ") ";
        }
    }

    cout << "\nCLOSED: ";

    for (int i = 0; i < N; i++)
    {
        if (closed[i])
            cout << nodes[i] << " ";
    }

    cout << "\n\n";
}

// 3. A* Search algorithm
void aStar(int start, int goal)
{
    int g[N], parent[N];
    bool closed[N] = {false};

    for (int i = 0; i < N; i++)
    {
        g[i] = INT_MAX;
        parent[i] = -1;
    }

    g[start] = 0;
    int iteration = 1;

    while (true)
    {
        int current = -1;
        int minF = INT_MAX;

        // Select minimum f = g + h
        for (int i = 0; i < N; i++)
        {
            if (!closed[i] && g[i] != INT_MAX)
            {
                int f = g[i] + h[i];

                if (f < minF)
                {
                    minF = f;
                    current = i;
                }
            }
        }

        if (current == -1)
        {
            cout << "No path found!";
            return;
        }

        closed[current] = true;

        cout << "Iteration " << iteration++ << endl;
        cout << "Selected Node: "
             << nodes[current] << endl;

        if (current == goal)
        {
            display(g, closed);
            break;
        }

        // Explore neighbouring nodes
        for (int i = 0; i < N; i++)
        {
            if (graph[current][i] > 0)
            {
                int newG = g[current]
                           + graph[current][i];

                if (newG < g[i])
                {
                    g[i] = newG;
                    parent[i] = current;
                    closed[i] = false;
                }
            }
        }

        display(g, closed);
    }

    // 4. Construct final path
    vector<int> path;

    for (int i = goal; i != -1; i = parent[i])
        path.push_back(i);

    reverse(path.begin(), path.end());

    cout << "Optimal City Route: ";

    for (int i = 0; i < path.size(); i++)
    {
        cout << nodes[path[i]];

        if (i != path.size() - 1)
            cout << " -> ";
    }

    cout << "\nMinimum Distance: "
         << g[goal] << " km\n";
}

// 5. Main function
int main()
{
    int start = 0;
    int goal = 5;

    aStar(start, goal);

    return 0;
}


/*
=====================================================================
PROBLEM 6: SMART CITY NAVIGATION SYSTEM USING A* SEARCH
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A smart city has different locations (NODES) connected by roads
  (EDGES). Each road has a travel distance in kilometres (km).
- We also know the estimated straight-line distance from each
  location to the destination (Goal G).
- We need to find the SHORTEST (optimal) route from Start (S) to
  Destination (G) using the A* search algorithm, and print the OPEN
  and CLOSED lists after every iteration.

WHAT IS A GRAPH?
- A graph is a set of points (nodes) joined by lines (edges).
- "Undirected" means every road works in both directions.
- "Weighted" means every road has a distance (cost) in km.

WHAT IS A HEURISTIC h(n)?
- A heuristic is a smart guess of the remaining distance from a
  location n to the destination G.
- Here, h(n) is the straight-line distance to G:
  S=8, A=6, B=5, C=3, D=3, G=0.
- The destination G always has h = 0 because we are already there.

WHAT IS A* SEARCH?
- A* is an INFORMED search algorithm. It uses both the actual
  distance travelled so far and the estimated distance remaining.
- For every location n, it calculates:
      g(n) = ACTUAL distance travelled from Start S to n
      h(n) = ESTIMATED straight-line distance from n to Goal G
      f(n) = g(n) + h(n) = ESTIMATED TOTAL distance through n
- At every step, A* picks the location with the SMALLEST f(n).
- Simple way to say it: "A* balances how far we have already driven
  with how far we still have to go."

OPEN LIST AND CLOSED LIST:
- OPEN list   = locations we have discovered, waiting to be checked.
- CLOSED list = locations we have already checked (explored).
- In each iteration: pick the node with the lowest f from OPEN, move
  it to CLOSED, check its neighbours, and update OPEN.

ADMISSIBLE AND CONSISTENT HEURISTIC:
- ADMISSIBLE means h(n) never overestimates the real distance.
  Straight-line distance is always <= actual road distance, so it
  is always admissible. This guarantees A* finds the optimal route.
- In this program, h[] is both admissible and consistent.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, reverse, INT_MAX)
  and lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 6; there are 6 city locations.
- char nodes[N] = {'S','A','B','C','D','G'}; stores the names for
  indices 0 to 5.
- int graph[N][N] is an ADJACENCY MATRIX storing road distances in
  km (0 means no direct road). The roads are:
      S-A = 2,  S-B = 4,  A-B = 1,  A-C = 3,
      B-D = 2,  C-G = 4,  D-G = 3
- int h[N] = {8, 6, 5, 3, 3, 0}; stores the estimated straight-line
  distance from each location to G.

SECTION 2: display(g[], closed[])
- Prints the OPEN and CLOSED lists after each iteration.
- A node is in OPEN if it is NOT closed (!closed[i]) and has been
  discovered (g[i] != INT_MAX). For each, it prints name and f = g+h.
- A node is in CLOSED if closed[i] is true.

SECTION 3: aStar(start, goal)
Variables:
- g[N]      : shortest known distance from S to each node.
- parent[N] : stores which node we came from, to rebuild the route.
- closed[N] : true if the node is already explored.
- iteration : counts iterations (1, 2, 3, ...).

Initialisation:
- Set all g[i] = INT_MAX (infinity = not reached yet).
- Set all parent[i] = -1 (no parent yet).
- Set g[start] = 0 (distance from S to S is 0).

Main loop (while(true)):
 1. FIND BEST NODE: Scan all nodes in OPEN (not closed, g != INT_MAX)
    and pick the one with the smallest f = g + h. Store it in
    "current". (On a tie, the smaller index is picked because of '<'.)
 2. NO PATH CHECK: If current == -1, OPEN is empty and G was never
    reached. Print "No path found!" and stop.
 3. CLOSE NODE: Mark closed[current] = true and print the iteration
    number and selected node.
 4. GOAL CHECK: If current == goal, print the final OPEN/CLOSED
    lists and break out of the loop.
 5. EXPAND NEIGHBOURS: For every node i connected to current
    (graph[current][i] > 0):
      - Calculate newG = g[current] + graph[current][i].
      - If newG < g[i], we found a shorter road to i, so update:
          g[i] = newG
          parent[i] = current
          closed[i] = false  (reopen if a better route is found)
 6. PRINT: Call display() to show OPEN and CLOSED lists.

SECTION 4: CONSTRUCT FINAL PATH
- Starts at goal (G) and follows parent[] backwards until -1 (S).
- Calls reverse() so the route is in start-to-goal order.
- Prints the route with " -> " and prints g[goal] as Minimum
  Distance in km.

SECTION 5: main()
- Sets start = 0 (S) and goal = 5 (G), and calls aStar(start, goal).


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

Roads: S-A=2, S-B=4, A-B=1, A-C=3, B-D=2, C-G=4, D-G=3
h values: S=8, A=6, B=5, C=3, D=3, G=0

Iteration 1: Select S (f = 0+8 = 8).
   Expand S: A gets g=2 (f=8), B gets g=4 (f=9).
   OPEN: A(f=8) B(f=9)         CLOSED: S

Iteration 2: Select A (f = 8).
   Expand A: B updated to g=3 (f=8, parent=A); C gets g=5 (f=8).
   OPEN: B(f=8) C(f=8)         CLOSED: S A

Iteration 3: B and C both have f=8. Pick B (smaller index).
   Expand B: D gets g=5 (f=8, parent=B).
   OPEN: C(f=8) D(f=8)         CLOSED: S A B

Iteration 4: C and D both have f=8. Pick C (smaller index).
   Expand C: G gets g=9 (f=9, parent=C).
   OPEN: D(f=8) G(f=9)         CLOSED: S A B C

Iteration 5: Select D (f = 8).
   Expand D: G via D costs 5+3 = 8, which is better than 9!
   So G is updated to g=8 (f=8, parent=D).
   OPEN: G(f=8)                CLOSED: S A B C D

Iteration 6: Select G (f = 8). Goal reached, so stop!
   OPEN: (empty)               CLOSED: S A B C D G

FINAL OUTPUT:
   Optimal City Route: S -> A -> B -> D -> G
   Minimum Distance: 8 km

Notice how in Iteration 4, G was first found with distance 9 (via C),
but A* did NOT stop early. In Iteration 5, it explored D and found a
shorter route to G of 8 km.


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented a smart city navigation system
using A* search. The city road network is represented as a weighted
undirected graph using an adjacency matrix, where each edge is a road
distance in km. The h[] array stores the estimated straight-line
distance from each location to the destination G. In each iteration,
A* selects the node from the OPEN list with the lowest f(n) = g(n) +
h(n), moves it to the CLOSED list, and updates its neighbours if a
shorter route is found. The program displays the OPEN and CLOSED
lists after every iteration. Even though G is first discovered with
distance 9 via C, A* waits until G is selected from OPEN, which lets
it find the better route through D. The final optimal route is
S -> A -> B -> D -> G with a minimum distance of 8 km."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = number of locations/nodes, E = number of roads/edges)

TIME COMPLEXITY: O(N^2)
- In each iteration, the code scans all N nodes to find the minimum f
  and scans N nodes to check neighbours. With up to N iterations,
  this takes O(N^2). (Using a priority queue and adjacency list
  improves it to O((N + E) log N).)

SPACE COMPLEXITY: O(N^2)
- The adjacency matrix graph[N][N] uses O(N^2) space, while the
  arrays g[], h[], parent[], and closed[] use O(N) space each.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is A* search?
A1. It is an informed search algorithm that finds the shortest path
    from a start node to a goal node using f(n) = g(n) + h(n).

Q2. What are g(n), h(n), and f(n) in this smart city problem?
A2. g(n) is the actual road distance travelled from S to n. h(n) is
    the estimated straight-line distance from n to G. f(n) is their
    sum, the estimated total distance of the route through n.

Q3. Why is straight-line distance a good heuristic for city roads?
A3. Because a straight line is the shortest possible distance between
    two points. It never overestimates the actual road distance, so
    it is admissible and guarantees A* finds the optimal route.

Q4. Why didn't A* stop in Iteration 4 when G was first discovered?
A4. In Iteration 4, G had f=9 (via C), while D in the OPEN list had
    f=8. A* only stops when the goal is SELECTED as the minimum f
    node from OPEN. Because it waited, it explored D and found the
    shorter 8 km route to G.

Q5. What are the OPEN and CLOSED lists?
A5. OPEN holds discovered locations waiting to be explored. CLOSED
    holds locations that have already been explored.

Q6. What happens when two nodes have the same f value (a tie)?
A6. My code uses strictly less than (f < minF), so it picks the node
    with the smaller index first (for example, B before C, and C
    before D).

Q7. Is the heuristic in your program admissible and consistent?
A7. Yes, it is both admissible (never overestimates the true shortest
    distance) and consistent (for every road u-v, h(u) <= dist(u,v)
    + h(v)).

Q8. Why does your code still have "closed[i] = false"?
A8. It is a safety step to reopen a closed node if a shorter path to
    it is found later. This ensures A* still works correctly even if
    someone tests it with an inconsistent heuristic.

Q9. What is the difference between A*, Dijkstra, and Greedy Best
    First Search?
A9. Dijkstra uses only g(n) (optimal, but explores more nodes).
    Greedy uses only h(n) (fast, but may miss the shortest route).
    A* uses g(n) + h(n) (both fast and optimal with an admissible h).

Q10. What is the role of the parent[] array?
A10. It remembers from which location each node was reached on the
     shortest path, so we can trace backwards from G to S to print
     the final route.

Q11. Why did you use INT_MAX for g[] initially?
A11. INT_MAX acts as infinity, meaning the location has not been
     reached yet. Any real road distance will be smaller than it.

Q12. What is the time and space complexity of your code?
A12. Both time and space complexity are O(N^2) because we use an
     adjacency matrix and scan all N nodes in each iteration.

Q13. What is the final output of your program?
A13. Optimal City Route: S -> A -> B -> D -> G, with a Minimum
     Distance of 8 km.
*/
