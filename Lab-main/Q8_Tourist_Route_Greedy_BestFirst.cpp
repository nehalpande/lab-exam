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
                 << "(h=" << h[i] << ") ";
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

// 3. Greedy Best First Search algorithm
void bestFirst(int start, int goal)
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

        // Select minimum f = h
        for (int i = 0; i < N; i++)
        {
            if (!closed[i] && g[i] != INT_MAX)
            {
                int f = h[i];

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
            if (graph[current][i] > 0 &&
                g[i] == INT_MAX)
            {
                g[i] = g[current]
                       + graph[current][i];

                parent[i] = current;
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

    cout << "\nTotal Distance: "
         << g[goal] << " km\n";
}

// 5. Main function
int main()
{
    int start = 0;
    int goal = 5;

    bestFirst(start, goal);

    return 0;
}


/*
=====================================================================
PROBLEM 8: TOURIST ROUTE RECOMMENDATION SYSTEM USING GREEDY BEST
           FIRST SEARCH
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A tourist is at a Hotel and wants to reach a destination (Fort)
  in the city.
- The city has tourist spots (NODES) connected by roads (EDGES)
  with different travel distances in km.
- We need to recommend a route from Hotel to Fort using GREEDY
  BEST FIRST SEARCH.

WHAT IS GREEDY BEST FIRST SEARCH (GBFS)?
- Greedy Best First Search is an INFORMED search algorithm.
- Unlike A* (which uses f(n) = g(n) + h(n)), Greedy Best First
  Search uses ONLY the heuristic value:
      f(n) = h(n)
- It completely IGNORES g(n) (the actual distance already travelled)
  and always picks the node that LOOKS closest to the goal right now.
- Simple way to say it: "Greedy Best First Search always rushes
  towards the node with the smallest h(n), without caring how far
  it has already travelled."

WHY IS IT CALLED "GREEDY"?
- Because at every step it makes the locally best-looking choice
  (smallest h(n)) hoping it will lead to the goal quickly.

GREEDY BEST FIRST SEARCH vs A* (very important for the viva):
- Evaluation function:
    * Greedy BFS uses f(n) = h(n)
    * A* uses f(n) = g(n) + h(n)
- Speed:
    * Greedy BFS is usually FASTER (explores fewer nodes). Here it
      finishes in 4 iterations, while A* (Problem 7) took 6.
- Optimality (shortest path):
    * Greedy BFS is NOT optimal. It may give a longer route. Here it
      gives 9 km, while A* found the optimal 8 km route.
- Updating g[i]:
    * In Greedy BFS, once a node is discovered, we do NOT update its
      parent even if a shorter path is found later. We only keep
      g[] here to print the total distance at the end.

OPEN LIST AND CLOSED LIST:
- OPEN list   = discovered tourist spots waiting to be checked.
- CLOSED list = tourist spots already checked (explored).
- In each iteration: pick the node with the smallest h(n) from OPEN,
  move it to CLOSED, add its undiscovered neighbours to OPEN.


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
- int graph[N][N] is an ADJACENCY MATRIX storing road distances in
  km (0 means no direct road). The roads are:
      Hotel-Museum = 2,   Hotel-Garden = 4,   Museum-Garden = 1,
      Museum-Mall  = 3,   Garden-Lake  = 2,   Mall-Fort     = 4,
      Lake-Fort    = 3
- int h[N] = {8, 6, 5, 3, 3, 0}; stores the heuristic (estimated
  distance to the Fort) for each location.

SECTION 2: display(g[], closed[])
- Prints the OPEN and CLOSED lists after each iteration.
- A node is in OPEN if it is NOT closed (!closed[i]) and has been
  discovered (g[i] != INT_MAX). For each, it prints the name and
  its heuristic value h[i].
- A node is in CLOSED if closed[i] is true.

SECTION 3: bestFirst(start, goal)
Variables:
- g[N]      : stores the road distance from Hotel to each node when
              it is first discovered (used to know if a node is
              discovered and to print Total Distance at the end).
- parent[N] : stores which location we came from, to rebuild the
              final route.
- closed[N] : true if the location is already explored.
- iteration : counts iterations (1, 2, 3, ...).

Initialisation:
- Set all g[i] = INT_MAX (not discovered yet) and parent[i] = -1.
- Set g[start] = 0 (Hotel is at distance 0).

Main loop (while(true)):
 1. SELECT BEST NODE: Scan all nodes in OPEN (not closed and
    g != INT_MAX) and pick the one with the smallest h[i] (f = h[i]).
    Store it in "current".
 2. NO PATH CHECK: If current == -1, OPEN is empty and Fort was
    never reached. Print "No path found!" and return.
 3. CLOSE NODE: Mark closed[current] = true and print the iteration
    number and selected node.
 4. GOAL CHECK: If current == goal (Fort), print the final OPEN and
    CLOSED lists and break out of the loop.
 5. EXPAND NEIGHBOURS: For every neighbour i of current where
    graph[current][i] > 0 AND g[i] == INT_MAX (not discovered yet):
      - Set g[i] = g[current] + graph[current][i]
      - Set parent[i] = current
    Notice: unlike A*, we do NOT check "if (newG < g[i])" and we
    never reopen closed nodes. Each node is discovered only once.
 6. PRINT: Call display() to show OPEN and CLOSED lists.

SECTION 4: CONSTRUCT FINAL PATH
- Starts at goal (Fort) and follows parent[] backwards until -1
  (Hotel).
- Calls reverse() to flip the route into Hotel-to-Fort order.
- Prints the route with " -> " and prints g[goal] as Total Distance
  in km.

SECTION 5: main()
- Sets start = 0 (Hotel) and goal = 5 (Fort), and calls
  bestFirst(start, goal).


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

Roads: Hotel-Museum=2, Hotel-Garden=4, Museum-Garden=1,
       Museum-Mall=3, Garden-Lake=2, Mall-Fort=4, Lake-Fort=3
h values: Hotel=8, Museum=6, Garden=5, Mall=3, Lake=3, Fort=0

Iteration 1: Select Hotel (h=8).
   Expand Hotel: Museum discovered (g=2, parent=Hotel),
   Garden discovered (g=4, parent=Hotel).
   OPEN: Museum(h=6) Garden(h=5)        CLOSED: Hotel

Iteration 2: Garden has smaller h (5 < 6). Select Garden.
   Expand Garden: Lake discovered (g=4+2=6, parent=Garden).
   (Hotel and Museum are already discovered, so skipped.)
   OPEN: Museum(h=6) Lake(h=3)          CLOSED: Hotel Garden

Iteration 3: Lake has smaller h (3 < 6). Select Lake.
   Expand Lake: Fort discovered (g=6+3=9, parent=Lake).
   OPEN: Museum(h=6) Fort(h=0)          CLOSED: Hotel Garden Lake

Iteration 4: Fort has smaller h (0 < 6). Select Fort. Goal reached!
   OPEN: Museum(h=6)                    CLOSED: Hotel Garden Lake Fort

FINAL OUTPUT:
   Recommended Tourist Route: Hotel -> Garden -> Lake -> Fort
   Total Distance: 9 km

IMPORTANT OBSERVATION:
- Greedy BFS reached the Fort in only 4 iterations (faster than A*,
  which took 6 iterations in Problem 7).
- However, it gave a 9 km route instead of the shortest 8 km route
  (Hotel -> Museum -> Garden -> Lake -> Fort), because it ignored
  the actual road distance g(n) and jumped straight to Garden.


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have developed a tourist route recommendation
system using Greedy Best First Search. The city locations are
represented as nodes and road distances as edges in an adjacency
matrix, with heuristic values h[] giving the estimated distance to
the Fort. Unlike A*, Greedy Best First Search uses only f(n) = h(n)
and ignores the actual distance travelled so far. In each iteration,
it picks the node with the smallest h(n) from the OPEN list, moves
it to the CLOSED list, and adds its undiscovered neighbours. It
reaches the Fort in 4 iterations and recommends Hotel -> Garden ->
Lake -> Fort with a total distance of 9 km. This is faster than A*,
which took 6 iterations, but it is not optimal because A* found an
8 km route."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = number of tourist locations/nodes, E = number of roads/edges)

TIME COMPLEXITY: O(N^2)
- In each iteration, the code scans all N nodes to find the minimum
  h(n) and scans N nodes to check neighbours. With up to N
  iterations, this takes O(N^2). (Using a priority queue and
  adjacency list improves it to O((N + E) log N).)

SPACE COMPLEXITY: O(N^2)
- The adjacency matrix graph[N][N] takes O(N^2) memory, while the
  arrays g[], h[], parent[], and closed[] take O(N) each.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is Greedy Best First Search?
A1. It is an informed search algorithm that always expands the node
    that appears closest to the goal, using only the heuristic
    function f(n) = h(n).

Q2. What is the main difference between Greedy Best First Search
    and A* search?
A2. Greedy Best First Search uses only h(n), while A* uses
    f(n) = g(n) + h(n). Greedy is usually faster, but A* is
    guaranteed to find the shortest (optimal) path when h(n) is
    admissible.

Q3. Is Greedy Best First Search optimal?
A3. No. Because it ignores g(n) (the actual cost travelled so far),
    it can miss shorter routes. In my program, it gave a 9 km route
    instead of the optimal 8 km route.

Q4. Why did you still use the g[] array in Greedy Best First Search?
A4. For two simple reasons: to check whether a node has been
    discovered yet (g[i] == INT_MAX), and to track and print the
    Total Distance of the final recommended route. It is NOT used
    to select the next node.

Q5. Why does your code check "g[i] == INT_MAX" instead of
    "newG < g[i]" like in A*?
A5. Because Greedy Best First Search does not try to optimise the
    path cost g(n). Once a node is discovered, it is added to OPEN
    once and never updated or reopened.

Q6. Is Greedy Best First Search complete?
A6. In a finite graph with a CLOSED list (to avoid loops), yes, it
    is complete—it will find a path if one exists. Without a CLOSED
    list, it can get stuck in infinite loops.

Q7. Why did Greedy BFS finish faster than A* on this same map?
A7. Greedy BFS went straight from Hotel -> Garden -> Lake -> Fort
    in 4 iterations without ever expanding Museum or Mall. A* had
    to expand Museum and Mall too (6 iterations) to be sure it
    found the shortest 8 km route.

Q8. What are the OPEN and CLOSED lists?
A8. OPEN holds discovered nodes waiting to be expanded. CLOSED
    holds nodes that have already been expanded.

Q9. What is the role of the parent[] array?
A9. It records from which location each node was first discovered,
    so we can trace backwards from Fort to Hotel to print the route.

Q10. When would you choose Greedy Best First Search over A*?
A10. When finding ANY path quickly is more important than finding
     the absolute shortest path, or when memory and time are very
     limited.

Q11. What is the time and space complexity of your code?
A11. Both time and space complexity are O(N^2) due to the adjacency
     matrix and scanning all N nodes in each iteration.

Q12. What is the final output of your program?
A12. Recommended Tourist Route: Hotel -> Garden -> Lake -> Fort,
     with a Total Distance of 9 km.
*/
