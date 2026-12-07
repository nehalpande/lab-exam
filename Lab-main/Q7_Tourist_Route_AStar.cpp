#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;

string nodes[N] = {
    "Hotel", "Museum", "Garden",
    "Mall", "Lake", "Fort"
};

int graph[N][N] = {
    {0, 2, 4, 0, 0, 0},
    {2, 0, 1, 3, 0, 0},
    {4, 1, 0, 0, 2, 0},
    {0, 3, 0, 0, 0, 4},
    {0, 0, 2, 0, 0, 3},
    {0, 0, 0, 4, 3, 0}
};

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

    cout << "Recommended Tourist Route: ";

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
PROBLEM 7: TOURIST ROUTE RECOMMENDATION SYSTEM USING A* SEARCH
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A tourist is staying at a Hotel and wants to visit a destination
  (Fort) in the city.
- The city has several tourist spots (NODES) connected by roads
  (EDGES) with different travel distances in km.
- We need to recommend the SHORTEST (optimal) route from the Hotel
  to the Fort using the A* search algorithm, and display the OPEN
  and CLOSED lists after every iteration.

WHAT IS A GRAPH?
- A graph is a set of points (nodes) joined by lines (edges).
- Here, every tourist spot is a node, and every road is an edge.
- "Undirected" means every road can be travelled in both directions.
- "Weighted" means each road has a distance in km.

WHAT IS A HEURISTIC h(n)?
- A heuristic is an estimated remaining distance from a tourist
  location n to the destination (Fort).
- Here, the estimated distances to the Fort are:
  Hotel=8, Museum=6, Garden=5, Mall=3, Lake=3, Fort=0.
- The destination (Fort) always has h = 0 because we are already
  there.

WHAT IS A* SEARCH?
- A* is an INFORMED search algorithm. It uses both the distance
  already travelled and the estimated distance left to decide where
  to go next.
- For every location n, it calculates:
      g(n) = ACTUAL distance travelled from Hotel to n
      h(n) = ESTIMATED remaining distance from n to Fort
      f(n) = g(n) + h(n) = ESTIMATED TOTAL distance through n
- At every step, A* picks the location with the SMALLEST f(n).
- Simple way to say it: "A* checks both how far the tourist has
  already travelled and how far is left to reach the Fort."

OPEN LIST AND CLOSED LIST:
- OPEN list   = tourist spots discovered so far, waiting to be
                checked.
- CLOSED list = tourist spots already checked (finished).
- In each iteration: pick the node with the lowest f from OPEN,
  move it to CLOSED, check its neighbouring spots, and update OPEN.

WHY IS A* OPTIMAL HERE?
- Because the heuristic h(n) is ADMISSIBLE (it never overestimates
  the real road distance to the Fort). When h(n) is admissible, A*
  is guaranteed to find the shortest possible route.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, reverse, INT_MAX,
  string) and lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 6; there are 6 tourist locations.
- string nodes[N] stores the names:
  0 Hotel, 1 Museum, 2 Garden, 3 Mall, 4 Lake, 5 Fort.
  The program works with numbers 0 to 5 and uses this array only to
  print names.
- int graph[N][N] is an ADJACENCY MATRIX storing road distances in
  km (0 means no direct road). The roads are:
      Hotel-Museum = 2,   Hotel-Garden = 4,   Museum-Garden = 1,
      Museum-Mall  = 3,   Garden-Lake  = 2,   Mall-Fort     = 4,
      Lake-Fort    = 3
- int h[N] = {8, 6, 5, 3, 3, 0}; stores the heuristic (estimated
  distance to the Fort) for each location.

SECTION 2: display(g[], closed[])
- Prints the OPEN and CLOSED lists after every iteration.
- A location is in OPEN if it is NOT closed (!closed[i]) and has
  been reached (g[i] != INT_MAX). It prints the name and f = g + h.
- A location is in CLOSED if closed[i] is true.

SECTION 3: aStar(start, goal)
Variables:
- g[N]      : shortest known distance from Hotel to each location.
- parent[N] : stores which location we came from, to rebuild the
              recommended route at the end.
- closed[N] : true if the location is already explored.
- iteration : counts iterations (1, 2, 3, ...).

Initialisation:
- Set all g[i] = INT_MAX (infinity = not reached yet).
- Set all parent[i] = -1 (no parent yet).
- Set g[start] = 0 (distance from Hotel to Hotel is 0).

Main loop (while(true)):
 1. SELECT BEST NODE: Scan all nodes in OPEN (not closed and
    g != INT_MAX), compute f = g + h, and pick the one with the
    smallest f as "current". (On a tie, the smaller index is picked
    because the check is strictly '<'.)
 2. NO PATH CHECK: If current == -1, OPEN is empty and the Fort was
    never reached. Print "No path found!" and return.
 3. CLOSE NODE: Mark closed[current] = true and print the iteration
    number and selected location.
 4. GOAL CHECK: If current == goal (Fort), print the final OPEN and
    CLOSED lists and break out of the loop.
 5. EXPAND NEIGHBOURS: For every location i connected to current
    (graph[current][i] > 0):
      - Calculate newG = g[current] + graph[current][i].
      - If newG < g[i], we found a shorter road to i, so update:
          g[i] = newG
          parent[i] = current
          closed[i] = false  (reopen if a shorter path is found)
 6. PRINT: Call display() to show OPEN and CLOSED lists.

SECTION 4: CONSTRUCT FINAL PATH
- Starts at goal (Fort) and follows parent[] backwards until -1
  (Hotel).
- Calls reverse() to put the route in Hotel-to-Fort order.
- Prints the route with " -> " and prints g[goal] as Minimum
  Distance in km.

SECTION 5: main()
- Sets start = 0 (Hotel) and goal = 5 (Fort), and calls
  aStar(start, goal).


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

Roads: Hotel-Museum=2, Hotel-Garden=4, Museum-Garden=1,
       Museum-Mall=3, Garden-Lake=2, Mall-Fort=4, Lake-Fort=3
h values: Hotel=8, Museum=6, Garden=5, Mall=3, Lake=3, Fort=0

Iteration 1: Select Hotel (f = 0+8 = 8).
   Expand Hotel: Museum gets g=2 (f=8), Garden gets g=4 (f=9).
   OPEN: Museum(f=8) Garden(f=9)        CLOSED: Hotel

Iteration 2: Select Museum (f = 8).
   Expand Museum: Garden updated to g=3 (f=8, parent=Museum);
   Mall gets g=5 (f=8, parent=Museum).
   OPEN: Garden(f=8) Mall(f=8)          CLOSED: Hotel Museum

Iteration 3: Garden and Mall tie at f=8. Pick Garden (smaller index).
   Expand Garden: Lake gets g=5 (f=8, parent=Garden).
   OPEN: Mall(f=8) Lake(f=8)            CLOSED: Hotel Museum Garden

Iteration 4: Mall and Lake tie at f=8. Pick Mall (smaller index).
   Expand Mall: Fort gets g=9 (f=9, parent=Mall).
   OPEN: Lake(f=8) Fort(f=9)            CLOSED: Hotel Museum Garden Mall

Iteration 5: Select Lake (f = 8).
   Expand Lake: Fort via Lake costs 5+3 = 8, which is less than 9!
   So Fort is updated to g=8 (f=8, parent=Lake).
   OPEN: Fort(f=8)                      CLOSED: Hotel Museum Garden Mall Lake

Iteration 6: Select Fort (f = 8). Goal reached, so stop!
   OPEN: (empty)                        CLOSED: Hotel Museum Garden Mall Lake Fort

FINAL OUTPUT:
   Recommended Tourist Route: Hotel -> Museum -> Garden -> Lake -> Fort
   Minimum Distance: 8 km

Notice that even though Hotel -> Garden is a direct road (4 km),
going Hotel -> Museum -> Garden takes only 3 km. Also, Fort was
first seen via Mall (9 km), but A* waited and found the shorter
8 km route via Lake.


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have developed a tourist route recommendation
system using the A* search algorithm. The city's tourist locations
are represented as nodes and the connecting roads with their
distances as edges in an adjacency matrix. For every location, A*
calculates f(n) = g(n) + h(n), where g(n) is the actual distance
travelled from the Hotel and h(n) is the estimated remaining
distance to the Fort. In each iteration, the location with the
lowest f value is moved from the OPEN list to the CLOSED list, and
its neighbours are updated if a shorter path is found. The program
prints the OPEN and CLOSED lists after every iteration. In the end,
it reconstructs the optimal route using the parent array, giving
Hotel -> Museum -> Garden -> Lake -> Fort with a minimum distance
of 8 km."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = number of tourist locations/nodes, E = number of roads/edges)

TIME COMPLEXITY: O(N^2)
- In each iteration, the code scans all N nodes to find the minimum
  f and scans N nodes to check neighbours. With up to N iterations,
  this takes O(N^2). (Using a priority queue and adjacency list
  improves it to O((N + E) log N).)

SPACE COMPLEXITY: O(N^2)
- The adjacency matrix graph[N][N] takes O(N^2) memory, while the
  arrays g[], h[], parent[], and closed[] take O(N) each.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is A* search?
A1. A* is an informed search algorithm that finds the shortest path
    from a start node to a goal node by minimising f(n) = g(n) + h(n).

Q2. What do g(n), h(n), and f(n) represent in this tourist problem?
A2. g(n) is the actual road distance from the Hotel to location n.
    h(n) is the estimated remaining distance from location n to the
    Fort. f(n) is their sum, the estimated total distance of the
    trip through n.

Q3. What are the OPEN and CLOSED lists?
A3. OPEN holds discovered tourist locations waiting to be explored.
    CLOSED holds locations that have already been explored.

Q4. Why didn't the algorithm stop in Iteration 4 when Fort was
    first discovered via Mall?
A4. Because Fort had f = 9, while Lake in OPEN had f = 8. A* only
    stops when the goal is SELECTED as the lowest-f node from OPEN.
    Exploring Lake first revealed a shorter 8 km route to the Fort.

Q5. Why didn't the tourist take the direct road from Hotel to Garden?
A5. The direct road Hotel -> Garden costs 4 km, whereas going
    Hotel -> Museum -> Garden costs 2 + 1 = 3 km. A* automatically
    updates g[Garden] to 3 km when it expands Museum.

Q6. What is an admissible heuristic?
A6. A heuristic that never overestimates the true remaining distance
    to the goal. It guarantees that A* will find the optimal route.

Q7. Why does the code include "closed[i] = false"?
A7. To reopen a node if a shorter path to it is found after it was
    already closed. This keeps A* accurate even if an inconsistent
    heuristic is used.

Q8. How is a tie between two nodes with the same f value handled?
A8. The condition is "f < minF" (strictly less), so the location
    with the smaller array index is selected first.

Q9. What is the difference between A* and Greedy Best First Search
    (Problem 8)?
A9. Greedy Best First Search uses only h(n), so it is fast but may
    not find the shortest route. A* uses g(n) + h(n), so it finds
    the optimal route when h(n) is admissible.

Q10. What is the role of the parent[] array?
A10. It stores the previous location on the shortest path to each
     node. At the end, we follow it backwards from Fort to Hotel
     and reverse it to print the recommended route.

Q11. What is the time and space complexity of your code?
A11. Both time and space complexity are O(N^2) because we use an
     adjacency matrix and linearly scan all N nodes in each
     iteration.

Q12. What is the final recommended route and distance?
A12. Hotel -> Museum -> Garden -> Lake -> Fort, with a minimum
     distance of 8 km.
*/
