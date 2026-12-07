#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 7;

string nodes[N] = {
    "Reservoir", "Junction A", "Junction B",
    "Junction C", "Junction D",
    "Residential Area", "Junction E"
};

vector<int> graph[N] = {
    {1, 2},
    {0, 3},
    {0, 5},
    {1, 4},
    {3, 5},
    {2, 4},
    {}
};

// 2. Display path
int displayPath(int parent[], int goal)
{
    vector<int> path;

    for (int i = goal; i != -1; i = parent[i])
        path.push_back(i);

    reverse(path.begin(), path.end());

    cout << "Path: ";

    for (int i = 0; i < path.size(); i++)
    {
        cout << nodes[path[i]];

        if (i != path.size() - 1)
            cout << " -> ";
    }

    cout << "\nNumber of edges: "
         << path.size() - 1 << endl;

    return path.size() - 1;
}

// 3. Display unreachable junctions
void unreachable(bool visited[])
{
    cout << "Unreachable junctions: ";

    bool found = false;

    for (int i = 0; i < N; i++)
    {
        if (!visited[i])
        {
            cout << nodes[i] << " ";
            found = true;
        }
    }

    if (!found)
        cout << "None";

    cout << endl;
}

// 4. BFS algorithm
void BFS(int start, int goal)
{
    bool visited[N] = {false};
    int parent[N];

    fill(parent, parent + N, -1);

    queue<int> q;
    q.push(start);
    visited[start] = true;

    cout << "\nBFS Traversal: ";

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        cout << nodes[current] << " ";

        for (int next : graph[current])
        {
            if (!visited[next])
            {
                visited[next] = true;
                parent[next] = current;
                q.push(next);
            }
        }
    }

    cout << endl;

    if (visited[goal])
    {
        cout << "Water can reach target.\n";
        displayPath(parent, goal);
    }
    else
        cout << "Water cannot reach target.\n";

    unreachable(visited);
}

// 5. DFS supporting function
void dfsVisit(int current, bool visited[],
              int parent[])
{
    visited[current] = true;

    cout << nodes[current] << " ";

    for (int next : graph[current])
    {
        if (!visited[next])
        {
            parent[next] = current;
            dfsVisit(next, visited, parent);
        }
    }
}

// 6. DFS algorithm
void DFS(int start, int goal)
{
    bool visited[N] = {false};
    int parent[N];

    fill(parent, parent + N, -1);

    cout << "\nDFS Traversal: ";

    dfsVisit(start, visited, parent);

    cout << endl;

    if (visited[goal])
    {
        cout << "Water can reach target.\n";
        displayPath(parent, goal);
    }
    else
        cout << "Water cannot reach target.\n";

    unreachable(visited);
}

// 7. Main function
int main()
{
    int start = 0;
    int goal = 5;

    BFS(start, goal);
    DFS(start, goal);

    return 0;
}


/*
=====================================================================
PROBLEM 5: MUNICIPAL WATER SUPPLY NETWORK CONNECTIVITY (BFS AND DFS)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A city has a water supply network with a main Reservoir, several
  junctions, and a Residential Area connected by pipelines.
- We need to check two things using BFS and DFS:
   1. Can water reach the Residential Area from the Reservoir? If
      yes, show the path.
   2. Which junctions CANNOT get water at all (unreachable junctions)?

WHAT IS GRAPH CONNECTIVITY?
- A graph is CONNECTED if you can reach every node from every other
  node.
- A graph is DISCONNECTED if at least one node has no path to it
  from the starting node.
- Here, every junction is a NODE and every pipeline is an EDGE.
- The graph is undirected (water can flow both ways) and unweighted
  (every pipeline counts as 1 step).

THE WATER NETWORK IN THIS PROGRAM:
- Nodes: 0 Reservoir, 1 Junction A, 2 Junction B, 3 Junction C,
         4 Junction D, 5 Residential Area, 6 Junction E.
- Pipelines: Reservoir-A, Reservoir-B, A-C, B-Residential Area,
             C-D, D-Residential Area.
- Junction E has NO pipelines connected to it. It is completely
  isolated (disconnected).

        Reservoir --- Junction A --- Junction C
            |                            |
        Junction B -- Residential Area -- Junction D

        (Junction E is separate, with no pipes)

IMPORTANT DIFFERENCE FROM PROBLEMS 3 AND 4:
- In Problems 3 and 4, BFS and DFS STOPPED as soon as they found the
  goal.
- In THIS problem, BFS and DFS do NOT stop at the goal. They keep
  going until EVERY reachable junction is visited.
- Why? Because we must find ALL unreachable junctions. If we stopped
  early, a reachable junction might still have visited = false, and
  we would wrongly call it unreachable.

WHAT IS BFS (BREADTH FIRST SEARCH)?
- BFS explores LEVEL BY LEVEL using a QUEUE (First In, First Out).
- It visits all junctions 1 pipe away, then 2 pipes away, and so on.
- Because of this, the path it records in parent[] to the target is
  guaranteed to have the FEWEST pipelines (shortest path).

WHAT IS DFS (DEPTH FIRST SEARCH)?
- DFS goes as DEEP as possible along one pipeline path first. When
  it hits a dead end, it goes back (BACKTRACKS) and tries another
  branch.
- It uses recursion, which works like a STACK (Last In, First Out).
- DFS checks connectivity just as well as BFS, but the path it
  records is NOT guaranteed to be the shortest.

HOW DO WE FIND UNREACHABLE JUNCTIONS?
- After BFS or DFS finishes exploring everything reachable from the
  Reservoir, we check the visited[] array from 0 to N-1.
- Any junction where visited[i] is still FALSE was never reached, so
  water cannot reach it.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, queue, reverse,
  fill, string) and lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 7; there are 7 locations in total.
- string nodes[N] holds the names (0 = Reservoir, ..., 5 =
  Residential Area, 6 = Junction E). The program works with numbers
  0 to 6 and uses this array only to print names.
- vector<int> graph[N] is an ADJACENCY LIST:
      graph[0] = {1, 2}   Reservoir -> Junction A, Junction B
      graph[1] = {0, 3}   Junction A -> Reservoir, Junction C
      graph[2] = {0, 5}   Junction B -> Reservoir, Residential Area
      graph[3] = {1, 4}   Junction C -> Junction A, Junction D
      graph[4] = {3, 5}   Junction D -> Junction C, Residential Area
      graph[5] = {2, 4}   Residential Area -> Junction B, Junction D
      graph[6] = {}       Junction E -> empty (no pipelines)

SECTION 2: displayPath(parent[], goal)
- Rebuilds and prints the route from Reservoir to Residential Area.
- Starts at goal and follows parent[] backwards until it hits -1
  (the start node has no parent).
- Uses reverse() to flip the path from start-to-goal order.
- Prints the names with " -> " between them and prints the number of
  edges (nodes in path minus 1).

SECTION 3: unreachable(visited[])
- Loops through all N junctions (0 to 6).
- If visited[i] is false, it prints that junction's name and sets
  found = true.
- If found is still false after the loop, every junction was
  reached, so it prints "None".

SECTION 4: BFS(start, goal)
- Creates visited[N] (all false) and parent[N] (all -1).
- Pushes start into queue q and marks visited[start] = true.
- While the queue is not empty:
     a. Takes the front node (current), removes it, and prints it.
     b. For every unvisited neighbour: marks it visited, sets
        parent[next] = current, and pushes it to the queue.
- Notice there is NO "if (current == goal) break;" inside the loop,
  so BFS visits the entire connected part of the network.
- After the loop:
     * If visited[goal] is true, water can reach the target, so it
       calls displayPath(parent, goal).
     * Otherwise it prints "Water cannot reach target."
     * Finally it calls unreachable(visited).

SECTION 5: dfsVisit(current, visited[], parent[])
- A RECURSIVE function that visits every node reachable from current.
- Marks current as visited and prints its name.
- For every unvisited neighbour: sets parent[next] = current and
  calls dfsVisit() on that neighbour.
- Like BFS, it does NOT stop at the goal; it keeps going until all
  reachable junctions are visited.

SECTION 6: DFS(start, goal)
- Sets up visited[] and parent[], prints "DFS Traversal:", and calls
  dfsVisit(start, visited, parent).
- After traversal finishes, it checks visited[goal] to print whether
  water can reach the target (and prints the path if yes).
- Finally it calls unreachable(visited).

SECTION 7: main()
- start = 0 (Reservoir) and goal = 5 (Residential Area).
- Runs BFS(start, goal) and then DFS(start, goal).


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

BFS (start = Reservoir, goal = Residential Area):
- Queue: [Reservoir]. Pop Reservoir. Add Junction A, Junction B.
- Pop Junction A. Add Junction C.
- Pop Junction B. Add Residential Area (parent = Junction B).
- Pop Junction C. Add Junction D.
- Pop Residential Area. Neighbours already visited.
- Pop Junction D. Neighbours already visited. Queue is now empty.

  BFS Traversal: Reservoir Junction A Junction B Junction C
                 Residential Area Junction D
  Water can reach target.
  Path: Reservoir -> Junction B -> Residential Area
  Number of edges: 2
  Unreachable junctions: Junction E

DFS (start = Reservoir, goal = Residential Area):
- Visit Reservoir -> go to Junction A -> go to Junction C -> go to
  Junction D -> go to Residential Area -> go to Junction B.
- Junction B has no unvisited neighbours, so it backtracks all the
  way back to Reservoir and ends.

  DFS Traversal: Reservoir Junction A Junction C Junction D
                 Residential Area Junction B
  Water can reach target.
  Path: Reservoir -> Junction A -> Junction C -> Junction D ->
        Residential Area
  Number of edges: 4
  Unreachable junctions: Junction E

CONCLUSION:
- Both BFS and DFS confirm that water CAN reach the Residential Area
  and that Junction E is unreachable.
- BFS finds the shorter pipeline path (2 edges), while DFS finds a
  longer path (4 edges).


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have modelled the municipal water supply network
as an undirected graph using an adjacency list, where junctions are
nodes and pipelines are edges. I have implemented both BFS and DFS
starting from the Reservoir to check whether water can reach the
Residential Area and to find any unreachable junctions. Unlike a
normal goal search, my BFS and DFS do not stop when they reach the
target; they explore the full connected network so that any node
left with visited equal to false is correctly identified as
unreachable. Both algorithms confirm that water reaches the
Residential Area and that Junction E is unreachable because it has
no pipeline connections. BFS finds the shortest path of 2 edges
through Junction B, while DFS finds a 4-edge path."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(V = number of junctions/nodes, E = number of pipelines/edges)

TIME COMPLEXITY: O(V + E) for both BFS and DFS
- Every reachable junction is visited once and every pipeline is
  checked from both ends using the adjacency list. Scanning for
  unreachable junctions takes O(V), which does not change O(V + E).

SPACE COMPLEXITY: O(V) for both BFS and DFS
- visited[] and parent[] take O(V). BFS uses a queue of up to V
  nodes, and DFS uses a recursion stack of up to V calls deep.
  (Storing the adjacency list itself takes O(V + E).)


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. Why didn't you stop BFS and DFS as soon as the Residential Area
    was found?
A1. Because the problem also asks us to identify ALL unreachable
    junctions. If we stopped early, some reachable junctions would
    not be visited yet and would be wrongly listed as unreachable.

Q2. How does your program find unreachable junctions?
A2. After BFS or DFS finishes exploring from the Reservoir, the
    unreachable() function scans the visited[] array. Any node with
    visited[i] == false is unreachable.

Q3. Which junction is unreachable in your program and why?
A3. Junction E (node 6). Its adjacency list is empty, meaning it has
    no pipeline connecting it to the rest of the network.

Q4. What is a disconnected graph?
A4. A graph where at least one node cannot be reached from another
    node. Because Junction E is isolated, this water network is a
    disconnected graph.

Q5. Do BFS and DFS give the same set of unreachable junctions?
A5. Yes. Both algorithms visit every node in the same connected
    component as the Reservoir, so both find the exact same
    unreachable junctions.

Q6. Why did BFS and DFS give different paths to the Residential Area?
A6. BFS explores level by level, so it found the shortest path of 2
    edges (Reservoir -> Junction B -> Residential Area). DFS went
    deep along the first neighbour (Junction A) and found a 4-edge
    path.

Q7. Which algorithm is better just to check connectivity?
A7. Both BFS and DFS are equally good for checking connectivity and
    finding unreachable nodes; both run in O(V + E) time. However,
    if we also want the shortest path (fewest pipes), BFS is better.

Q8. What is the role of the visited[] array here?
A8. It does two jobs: it prevents infinite loops in the graph's
    cycle, and at the end it tells us which junctions are reachable
    (true) and unreachable (false).

Q9. What is the role of the parent[] array?
A9. It stores from which junction each junction was reached, so we
    can trace backwards from the Residential Area to the Reservoir
    to print the path.

Q10. What data structures do BFS and DFS use?
A10. BFS uses a queue (FIFO). DFS uses a stack (LIFO); in my code,
     recursion uses the system call stack.

Q11. What happens if the Residential Area itself is disconnected?
A11. visited[goal] remains false, so the program prints "Water
     cannot reach target." and lists Residential Area under
     unreachable junctions.

Q12. What is the time and space complexity of your code?
A12. Time complexity is O(V + E) and auxiliary space complexity is
     O(V) for both BFS and DFS.

Q13. What if water could only flow in one direction in the pipes?
A13. Then we would use a DIRECTED graph, where a pipe from A to B
     is added only to graph[A] and not to graph[B]. BFS and DFS
     would still work the same way.

Q14. What is a connected component?
A14. A group of nodes where every node can reach every other node in
     the group. This graph has 2 connected components: one with 6
     junctions (including the Reservoir) and one with only Junction E.
*/
