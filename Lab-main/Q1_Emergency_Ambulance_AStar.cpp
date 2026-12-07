#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;

char nodes[N] = {'S', 'A', 'B', 'C', 'D', 'G'};

// Adjacency matrix (0 means no edge)
int graph[N][N] = {
    {0, 2, 4, 0, 0, 0},
    {2, 0, 1, 3, 0, 0},
    {4, 1, 0, 0, 2, 0},
    {0, 3, 0, 0, 0, 4},
    {0, 0, 2, 0, 0, 3},
    {0, 0, 0, 4, 3, 0}
};

// Heuristic values
int h[N] = {7, 6, 5, 3, 2, 0};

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

// 3. A* Search Algorithm
void aStar(int start, int goal)
{
    int g[N], parent[N];
    bool closed[N] = {false};

    // Initialize arrays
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

        // Select node having minimum f = g + h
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

        // Check whether path exists
        if (current == -1)
        {
            cout << "No path found!";
            return;
        }

        // Move current node to CLOSED list
        closed[current] = true;

        cout << "Iteration " << iteration++ << endl;
        cout << "Selected Node: "
             << nodes[current] << endl;

        // Check goal condition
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

                    // Reopen if a better path is found
                    closed[i] = false;
                }
            }
        }

        display(g, closed);
    }

    // 4. Construct final path
    vector<int> path;

    for (int i = goal; i != -1; i = parent[i])
    {
        path.push_back(i);
    }

    reverse(path.begin(), path.end());

    cout << "Optimal Ambulance Path: ";

    for (int i = 0; i < path.size(); i++)
    {
        cout << nodes[path[i]];

        if (i != path.size() - 1)
            cout << " -> ";
    }

    cout << "\nMinimum Travel Time: "
         << g[goal] << " minutes\n";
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
PROBLEM 1: EMERGENCY AMBULANCE DISPATCH USING A* SEARCH
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A city has intersections (we call them NODES) joined by roads (we call
  them EDGES). Each road has a travel time in minutes.
- An ambulance is at node S (Start). The accident is at node G (Goal).
- We need the path that takes the LEAST TIME. A* search does this.

WHAT IS A GRAPH?
- A graph is a set of points (nodes) joined by lines (edges).
- "Undirected" means a road works in both directions. If A to B takes
  1 minute, then B to A also takes 1 minute.
- "Weighted" means every road has a number (here, minutes).

WHAT IS A HEURISTIC?
- A heuristic h(n) is an ESTIMATE (a guess) of how far a node n is from
  the goal.
- In real life it is the straight-line distance on the map, calculated
  from the GPS coordinates. Here the values are given directly:
  S=7, A=6, B=5, C=3, D=2, G=0.
- The goal always has h = 0 (you are already there).

WHAT IS A*?
- A* is an informed search algorithm. "Informed" means it uses a
  heuristic to decide which node to explore next.
- For every node it calculates three things:
      g(n) = the ACTUAL cost from Start to node n (known, already travelled)
      h(n) = the ESTIMATED cost from node n to Goal (a guess)
      f(n) = g(n) + h(n) = the estimated TOTAL cost of a path through n
- A* always picks the node with the SMALLEST f value next.
- Simple way to say it: "A* considers both how far I have come and
  how far I still have to go."

OPEN LIST AND CLOSED LIST:
- OPEN list   = nodes that are discovered but not yet explored.
                 These are the candidates for the next step.
- CLOSED list = nodes that are already explored (finished).
- Each iteration: take the node with the lowest f from OPEN, move it to
  CLOSED, look at its neighbours, and update OPEN.

WHEN IS A* GUARANTEED TO GIVE THE BEST (OPTIMAL) PATH?
- When the heuristic is ADMISSIBLE: it never overestimates the real
  cost. (h(n) <= real cost from n to goal.)
- In this program the heuristic is admissible. Example: the real cost
  from S to G is 8 and h(S) = 7, which is not more than 8.

COMPARISON WITH OTHER ALGORITHMS:
- BFS ignores edge weights, so it can't find the least-time path.
- Dijkstra uses only g(n). It explores in all directions, so it is slower.
- Greedy Best First uses only h(n). It is fast but may give a wrong
  (non-optimal) path.
- A* uses g(n) + h(n), so it is both smart and optimal.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- The first line brings in all standard C++ tools (cout, vector,
  reverse, INT_MAX, etc.) in one go.
- The second line lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 6; means there are 6 nodes in total.
- char nodes[N] = {'S','A','B','C','D','G'}; stores the names.
  Node 0 is S, node 1 is A, node 2 is B, node 3 is C, node 4 is D,
  node 5 is G. The program works with numbers (0 to 5) and uses this
  array only to print the letters.
- int graph[N][N] is an ADJACENCY MATRIX. It is a table where
  graph[i][j] is the road time between node i and node j.
  0 means there is no road. The table is symmetric because roads
  work both ways. Roads in this graph:
      S-A = 2,  S-B = 4,  A-B = 1,  A-C = 3,
      B-D = 2,  C-G = 4,  D-G = 3
- int h[N] stores the heuristic value of every node, in the same
  order as nodes[]. So h[0]=7 is for S, h[5]=0 is for G.

SECTION 2: display() FUNCTION
- It prints the OPEN and CLOSED lists. It is called after every iteration.
- A node is in OPEN if it is NOT closed and its g value is not
  INT_MAX. INT_MAX means "infinity" (not discovered yet), so
  g != INT_MAX means "we have discovered this node".
- For each open node it prints the name and f = g + h.
- A node is in CLOSED if closed[i] is true. It prints those names.
- Note: the program does not keep a separate list. It uses arrays
  (g[] and closed[]) to work out the lists each time.

SECTION 3: aStar() FUNCTION (the main algorithm)
Variables:
- g[N]       : the best known cost from Start to each node.
- parent[N]  : remembers from which node we reached each node.
               It is used at the end to rebuild the path.
- closed[N]  : true if the node is already explored.
- iteration  : a counter for printing the iteration number.

Initialisation:
- Every g is set to INT_MAX (infinity = not reached yet).
- Every parent is set to -1 (no parent yet).
- g[start] = 0 because the cost of reaching the start is zero.

The main loop (while(true)) does these steps again and again:
 Step A. FIND THE BEST NODE:
    It scans all nodes that are not closed and already discovered
    (g != INT_MAX), calculates f = g + h, and remembers the node
    with the smallest f. This node is "current".
    (If two nodes have the same f, the one with the smaller index is
    picked, because the check is "f < minF" and not "<=".)
 Step B. CHECK IF NO PATH EXISTS:
    If current is still -1, the open list is empty and the goal was
    never reached. So it prints "No path found!" and stops.
 Step C. CLOSE THE NODE:
    closed[current] = true moves it from OPEN to CLOSED.
    It then prints the iteration number and the selected node.
 Step D. CHECK THE GOAL:
    If current is the goal, it shows the final lists and breaks out
    of the loop. A* stops when the goal is SELECTED (not when it is
    first discovered). This is important for optimality.
 Step E. EXPAND NEIGHBOURS:
    For every node i with graph[current][i] > 0 (a road exists):
      newG = g[current] + road time  (cost of reaching i via current)
      If newG < g[i], we found a BETTER path to i, so:
          g[i] = newG          (save the better cost)
          parent[i] = current  (remember we came from current)
          closed[i] = false    (if i was closed, REOPEN it)
    This step is also called "relaxation".
 Step F. PRINT:
    display() prints the OPEN and CLOSED lists for this iteration.

SECTION 4: BUILDING THE FINAL PATH
- Starting from the goal, we follow the parent links backwards
  (goal, then its parent, then its parent's parent, ... until -1).
- This gives the path in reverse order (G, D, B, A, S), so
  reverse() flips it to (S, A, B, D, G).
- The loop prints each node name with " -> " between them.
- It finally prints g[goal], which is the total travel time.

SECTION 5: main()
- start = 0 (node S) and goal = 5 (node G).
- It calls aStar(start, goal).


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

Roads: S-A=2, S-B=4, A-B=1, A-C=3, B-D=2, C-G=4, D-G=3
h values: S=7, A=6, B=5, C=3, D=2, G=0

Iteration 1: OPEN has only S (f=0+7=7). Select S.
   Expand S: A gets g=2 (f=8), B gets g=4 (f=9).
   OPEN: A(8) B(9)          CLOSED: S

Iteration 2: Select A (f=8, the smallest).
   Expand A: B can be reached cheaper via A (2+1=3 < 4), so B
   is updated to g=3 (f=8), parent = A. C gets g=5 (f=8).
   OPEN: B(8) C(8)          CLOSED: S A

Iteration 3: B and C both have f=8. B is picked (smaller index).
   Expand B: D gets g=5 (f=7).
   OPEN: C(8) D(7)          CLOSED: S A B

Iteration 4: Select D (f=7).
   Expand D: G gets g=8 (f=8), parent = D.
   OPEN: C(8) G(8)          CLOSED: S A B D

Iteration 5: C and G both have f=8. C is picked (smaller index).
   Expand C: G via C would cost 5+4=9, which is worse than 8, so
   no change.
   OPEN: G(8)               CLOSED: S A B D C

Iteration 6: Select G. It is the goal, so stop.
   OPEN: (empty)            CLOSED: S A B D C G

FINAL ANSWER:
   Optimal Ambulance Path: S -> A -> B -> D -> G
   Minimum Travel Time: 8 minutes

Notice that the direct-looking route S -> B (cost 4) was not used.
The path S -> A -> B costs only 3 to reach B, which is cheaper.
This is exactly why A* keeps updating g values.


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have represented the city road network as a
weighted undirected graph using an adjacency matrix. I have used A*
search to find the fastest route for the ambulance from S to G. For
every node, A* calculates f(n) = g(n) + h(n), where g is the actual
time travelled so far and h is the estimated time remaining. In each
iteration, the node with the lowest f is taken from the OPEN list and
moved to the CLOSED list, and its neighbours are updated if a cheaper
path is found. The program prints the OPEN and CLOSED lists after
every iteration. In the end, it rebuilds the path using parent
pointers. The result is S -> A -> B -> D -> G with a total time of
8 minutes."

/*
=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = number of nodes, E = number of edges)

TIME COMPLEXITY: O(N^2)
- In every iteration, the code scans all N nodes to find the one with
  the smallest f. It also scans N nodes to check the neighbours of
  the selected node. There can be up to N iterations, so the total
  is N x N = N^2.
- If we use an adjacency list and a priority queue (min-heap), it
  becomes O((N + E) log N).
- Worst case for A* in general is O(b^d), where b = branching factor
  and d = depth of the solution. A good heuristic brings it much
  lower in practice.

SPACE COMPLEXITY: O(N^2)
- The adjacency matrix graph[N][N] takes N x N memory. The arrays g[],
  h[], parent[] and closed[] take only O(N) each.
- With an adjacency list, the space would be O(N + E).

=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is A* search?
A1. It is an informed search algorithm that finds the least-cost path
    from a start node to a goal node. It uses f(n) = g(n) + h(n) to
    decide which node to explore next.

Q2. What do g(n), h(n) and f(n) mean?
A2. g(n) is the actual cost from the start to n. h(n) is the estimated
    cost from n to the goal. f(n) is their sum, the estimated total
    cost of the best path through n.

Q3. What is a heuristic? Which heuristic is used here?
A3. A heuristic is an estimate of the remaining cost to the goal. Here
    the values are given in the h[] array. In real maps, it is
    normally the straight-line (Euclidean) distance calculated from
    GPS coordinates.

Q4. What are the OPEN and CLOSED lists?
A4. OPEN holds discovered nodes waiting to be explored. CLOSED holds
    nodes that are already explored.

Q5. When does A* stop?
A5. When the goal node is selected from the OPEN list (it has the
    lowest f), not when it is first discovered. If OPEN becomes empty,
    there is no path.

Q6. What is an admissible heuristic?
A6. A heuristic that never overestimates the true cost to the goal.
    If the heuristic is admissible, A* is guaranteed to find the
    optimal path.

Q7. What is a consistent (monotonic) heuristic?
A7. A heuristic where h(n) <= cost(n, n') + h(n') for every edge. With
    a consistent heuristic, a node is never needed to be reopened
    once it is closed.

Q8. Is the heuristic in your program consistent?
A8. It is admissible but NOT fully consistent. For edge B-D (cost 2),
    h(B)=5 is greater than 2 + h(D) = 4. This is why the code
    includes "closed[i] = false" to reopen a node if a better path to
    it is found later. This keeps the answer correct even when the
    heuristic is not consistent.

Q9. Why does the code set closed[i] = false?
A9. To reopen a node if a cheaper path to it is found after it was
    already closed. It makes the algorithm safe for admissible but
    inconsistent heuristics.

Q10. What is the role of the parent[] array?
A10. It stores from which node each node was reached with the best
     known cost. At the end, we follow it backwards from the goal to
     get the full path.

Q11. Why is INT_MAX used?
A11. It represents "infinity", meaning that the node has not been
     reached yet. Any real cost is smaller than it.

Q12. What is the difference between A* and Dijkstra?
A12. Dijkstra uses only g(n), so it explores in all directions. A*
     adds h(n), so it moves towards the goal and usually explores
     fewer nodes. If h(n) = 0 for all nodes, A* becomes Dijkstra.

Q13. What is the difference between A* and Greedy Best First Search?
A13. Greedy uses only h(n). It is fast but not guaranteed to be
     optimal. A* uses g(n) + h(n) and is optimal with an admissible
     heuristic.

Q14. What is the difference between A* and BFS?
A14. BFS finds the path with the fewest edges and ignores weights. A*
     finds the path with the lowest total cost.

Q15. What is the time complexity of your code?
A15. Each iteration scans all N nodes to find the minimum f, and there
     can be up to N iterations, so it is O(N^2) (V squared). With a
     priority queue (min-heap) and adjacency list, it can be improved
     to O((V + E) log V).

Q16. What is the space complexity?
A16. O(N^2) for the adjacency matrix and O(N) for the g, parent and
     closed arrays.

Q17. Why did you use an adjacency matrix?
A17. The graph is small (6 nodes) and a matrix is simple. Checking
     whether a road exists between two nodes takes O(1) time. For big
     graphs, an adjacency list saves memory.

Q18. Why is the graph undirected here?
A18. Roads can be travelled in both directions, so the matrix is
     symmetric: graph[i][j] equals graph[j][i].

Q19. What happens if two nodes have the same f value?
A19. The program picks the one with the smaller index, because the
     comparison is "f < minF" (strictly less). In the dry run, B is
     picked before C and C is picked before G.

Q20. What would happen if the heuristic overestimated?
A20. A* may skip the best path and return a non-optimal path, because
     the best route could look more expensive than it really is.

Q21. How would you use GPS coordinates for the heuristic?
A21. Calculate the straight-line distance from each node to the goal:
     sqrt((x1 - x2)^2 + (y1 - y2)^2). Straight-line distance never
     exceeds real road distance, so it is admissible. If you want
     travel time, divide by the maximum speed.

Q22. What is the final answer of your program?
A22. Path S -> A -> B -> D -> G with a minimum travel time of
     8 minutes.

Q23. What is "relaxation"?
A23. Checking whether going to a neighbour through the current node is
     cheaper than the best-known cost, and updating if yes. It is the
     "if (newG < g[i])" step in the code.

Q24. Give some real-life uses of A*.
A24. Google Maps and GPS navigation, video game character movement,
     robot path planning, and puzzle solving (like the 8-puzzle).
*/
