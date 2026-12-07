#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;

string nodes[N] = {
    "Building", "Library", "Lab",
    "Canteen", "Ground", "Safe Point"
};

vector<int> graph[N] = {
    {1, 2},
    {0, 3},
    {0, 5},
    {1, 4},
    {3, 5},
    {2, 4}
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

// 3. BFS algorithm
int BFS(int start, int goal)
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

        if (current == goal)
        {
            cout << endl;
            return displayPath(parent, goal);
        }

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

    cout << "\nNo path found!\n";
    return -1;
}

// 4. DFS supporting function
bool dfsVisit(int current, int goal,
              bool visited[], int parent[])
{
    visited[current] = true;

    cout << nodes[current] << " ";

    if (current == goal)
        return true;

    for (int next : graph[current])
    {
        if (!visited[next])
        {
            parent[next] = current;

            if (dfsVisit(next, goal, visited, parent))
                return true;
        }
    }

    return false;
}

// 5. DFS algorithm
int DFS(int start, int goal)
{
    bool visited[N] = {false};
    int parent[N];

    fill(parent, parent + N, -1);

    cout << "\nDFS Traversal: ";

    if (dfsVisit(start, goal, visited, parent))
    {
        cout << endl;
        return displayPath(parent, goal);
    }

    cout << "\nNo path found!\n";
    return -1;
}

// 6. Main function
int main()
{
    int start = 0;
    int goal = 5;

    int bfsLength = BFS(start, goal);
    int dfsLength = DFS(start, goal);

    cout << "\n--- Comparison ---\n";
    cout << "BFS edges: " << bfsLength << endl;
    cout << "DFS edges: " << dfsLength << endl;

    if (bfsLength != -1)
        cout << "BFS guarantees shortest path "
             << "in an unweighted graph.\n";

    return 0;
}



/*
=====================================================================
PROBLEM 3: CAMPUS FIRE EVACUATION ROUTE FINDER USING BFS AND DFS
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A university campus has buildings joined by corridors. There is a
  fire in one building. Students must reach the Safe Assembly Point.
- We must find a route from the source building to the safe point
  using two search algorithms, BFS and DFS, and then compare them.

WHAT IS A GRAPH?
- A graph is a set of points (NODES) joined by lines (EDGES).
- Here, every building is a node and every corridor is an edge.
- "Undirected" means a corridor works in both directions. If
  Building is connected to Library, then Library is also connected to
  Building.
- "Unweighted" means every corridor counts as 1 step. We do not use
  distances here, so the length of a path = the number of edges.

THE CAMPUS GRAPH IN THIS PROGRAM:
- Nodes: 0 Building, 1 Library, 2 Lab, 3 Canteen, 4 Ground,
         5 Safe Point.
- Corridors: Building-Library, Building-Lab, Library-Canteen,
             Lab-Safe Point, Canteen-Ground, Ground-Safe Point.
- Picture it as a ring (circle) of 6 buildings:

        Building --- Library --- Canteen
           |                        |
          Lab ----- Safe Point --- Ground

  Safe Point is joined to Lab and Ground. So there are TWO ways from
  Building to Safe Point: a short way (through Lab) and a long way
  (through Library, Canteen and Ground).

WHAT IS BFS (BREADTH FIRST SEARCH)?
- BFS explores LEVEL BY LEVEL. First the start node, then all its
  neighbours, then the neighbours of those neighbours, and so on.
- It uses a QUEUE (First In, First Out, like people standing in a
  line: the first one in is the first one out).
- Because it checks all nodes that are 1 step away before any node
  that is 2 steps away, the first time it reaches the goal, it is
  through the SHORTEST path in terms of number of edges.
- Simple way to say it: "BFS spreads out like ripples in water."

WHAT IS DFS (DEPTH FIRST SEARCH)?
- DFS goes as DEEP as possible along one path first. When it gets
  stuck (no new neighbour), it goes back (BACKTRACKS) and tries
  another path.
- It uses a STACK (Last In, First Out, like a pile of plates). In
  this program, the stack is the recursion stack (the function calls
  itself, and the computer keeps those calls in a stack).
- DFS finds A path, but NOT necessarily the shortest one.
- Simple way to say it: "DFS is like walking through a maze, always
  taking the first turn and going back only at a dead end."

WHY DO WE NEED A VISITED ARRAY?
- The campus graph has a loop (ring). Without a visited array, the
  search could go around the ring forever. visited[] remembers which
  buildings are already seen, so we never visit one twice.

WHY DO WE NEED A PARENT ARRAY?
- When we reach the goal, we only know the goal. parent[x] stores
  "from which building did we come to x". By following parents
  backwards from the goal, we get the full path.

BFS vs DFS (important for the viva):
- Data structure : BFS uses a queue.  DFS uses a stack/recursion.
- Shortest path  : BFS guarantees it (unweighted graph).
                   DFS does NOT guarantee it.
- Memory         : BFS may store a whole level of nodes (wide graph).
                   DFS stores only the current path (deep graph).
- Completeness   : Both find a path if one exists in a finite graph
                   (with a visited array).
- Path found     : BFS gives the fewest edges. DFS depends on the
                   order of neighbours in the list.

IMPORTANT NOTE:
- BFS and DFS ignore edge weights. If corridors had different
  lengths, we would use Dijkstra or A* instead. The problem asks for
  "shortest in number of edges", so BFS is the right choice.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- The first line brings in all standard C++ tools (cout, vector,
  queue, reverse, fill, string and so on) in one go.
- The second line lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 6; there are 6 buildings (nodes) in total.
- string nodes[N] stores the names. Index 0 is "Building", 1 is
  "Library", 2 is "Lab", 3 is "Canteen", 4 is "Ground", 5 is
  "Safe Point". The program works with the numbers 0 to 5 and uses
  this array only to print names.
- vector<int> graph[N] is an ADJACENCY LIST. For each node, it
  stores the list of its neighbours:
      graph[0] = {1, 2}   Building is connected to Library and Lab
      graph[1] = {0, 3}   Library is connected to Building, Canteen
      graph[2] = {0, 5}   Lab is connected to Building, Safe Point
      graph[3] = {1, 4}   Canteen is connected to Library, Ground
      graph[4] = {3, 5}   Ground is connected to Canteen, Safe Point
      graph[5] = {2, 4}   Safe Point is connected to Lab, Ground
  Every connection appears in both lists, which makes the graph
  undirected.

SECTION 2: displayPath(parent[], goal)
- It builds and prints the final path and returns the number of
  edges.
- Starting from the goal, it follows parent links backwards
  (goal, then its parent, then its parent's parent, until -1, which
  means "no parent", so we have reached the start).
- This gives the path in reverse order, so reverse() flips it.
- It prints the names with " -> " between them.
- Number of edges = number of nodes in the path minus 1.
- It returns that number so main() can compare BFS and DFS.

SECTION 3: BFS(start, goal)
Variables:
- visited[N]: true for buildings already seen. All start as false.
- parent[N]: all set to -1 with fill() (no parent yet).
- queue<int> q: the waiting line of buildings to explore.
Steps:
 1. Push the start in the queue and mark it visited.
 2. While the queue is not empty:
     a. Take the front node (current) and remove it from the queue.
     b. Print its name (this builds the "BFS Traversal" sequence).
     c. If current is the goal, print a new line and return the path
        and its edge count through displayPath(). The search stops.
     d. Otherwise, look at every neighbour of current. If the
        neighbour is not visited:
          - mark it visited,
          - set parent[next] = current (remember where we came from),
          - push it to the back of the queue.
 3. If the queue becomes empty and the goal was never reached, print
    "No path found!" and return -1.
- We mark a node visited at the time we ADD it to the queue (not
  when we take it out). This avoids adding the same node twice.

SECTION 4: dfsVisit(current, goal, visited[], parent[])
- This is a RECURSIVE function (it calls itself). It does the real
  work of DFS and returns true if the goal was found.
 1. Mark current as visited and print its name (the DFS traversal).
 2. If current is the goal, return true (found it).
 3. For every neighbour (in list order):
     - If it is not visited, set parent[next] = current and CALL
       dfsVisit on that neighbour (go deeper).
     - If that call returns true, the goal was found deeper down, so
       return true immediately (stop everything).
 4. If all neighbours are tried and none led to the goal, return
    false. The function returns to the previous node, and that is
    the BACKTRACKING.

SECTION 5: DFS(start, goal)
- Prepares visited[] and parent[] (same as BFS), prints
  "DFS Traversal:" and calls dfsVisit(start, ...).
- If it returns true, it prints the path through displayPath() and
  returns the edge count. Otherwise it prints "No path found!" and
  returns -1.

SECTION 6: main()
- start = 0 (Building) and goal = 5 (Safe Point).
- It runs BFS and DFS and stores their path lengths (number of
  edges).
- It prints a comparison of BFS edges and DFS edges.
- If BFS found a path (not -1), it prints that BFS guarantees the
  shortest path in an unweighted graph.


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

BFS (start = Building, goal = Safe Point):
- Queue: [Building]. Take Building, print it. Add its neighbours
  Library and Lab (parent of both = Building).
  Queue: [Library, Lab]
- Take Library, print it. Add Canteen (parent = Library). Building is
  already visited.
  Queue: [Lab, Canteen]
- Take Lab, print it. Add Safe Point (parent = Lab).
  Queue: [Canteen, Safe Point]
- Take Canteen, print it. Add Ground (parent = Canteen).
  Queue: [Safe Point, Ground]
- Take Safe Point, print it. It is the goal, so stop.

  BFS Traversal: Building Library Lab Canteen Safe Point
  Path: Building -> Lab -> Safe Point
  Number of edges: 2

DFS (start = Building, goal = Safe Point):
- Visit Building. First neighbour is Library, so go to Library.
- Visit Library. Its neighbours are Building (visited) and Canteen,
  so go to Canteen.
- Visit Canteen. Its neighbours are Library (visited) and Ground, so
  go to Ground.
- Visit Ground. Its neighbours are Canteen (visited) and Safe Point,
  so go to Safe Point.
- Visit Safe Point. It is the goal, so return true all the way back.

  DFS Traversal: Building Library Canteen Ground Safe Point
  Path: Building -> Library -> Canteen -> Ground -> Safe Point
  Number of edges: 4

COMPARISON OUTPUT:
  BFS edges: 2
  DFS edges: 4
  BFS guarantees shortest path in an unweighted graph.

CONCLUSION:
- BFS found the shortest evacuation route (2 edges). DFS found a
  longer route (4 edges) because it went deep into the first branch
  (Library) instead of checking the nearby options first.
- Both reached the Safe Point, but for a fire evacuation we want the
  fastest route, so BFS is the better choice.


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have represented the university campus as an
undirected graph using an adjacency list, where each building is a
node and each corridor is an edge. I have implemented BFS and DFS to
find an evacuation route from the Building to the Safe Point. BFS
uses a queue and explores level by level, so it finds the path with
the fewest edges. DFS uses recursion, which works like a stack, and
goes deep along one path before backtracking. Both use a visited
array to avoid going in circles, and a parent array to rebuild the
final path. The program prints the traversal sequence and the path
for both algorithms. BFS gives Building -> Lab -> Safe Point with 2
edges, while DFS gives Building -> Library -> Canteen -> Ground ->
Safe Point with 4 edges. So BFS finds the shortest path in an
unweighted graph, and it is the better algorithm for evacuation."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(V = number of nodes (buildings), E = number of edges (corridors))

TIME COMPLEXITY: O(V + E) for both BFS and DFS
- Each node is visited once (V work) and each corridor is checked
  from both its ends (about E work) because we use an adjacency list.
- If we used an adjacency matrix instead, it would become O(V^2).

SPACE COMPLEXITY: O(V) for both BFS and DFS
- visited[] and parent[] take O(V). BFS also stores a queue, which
  can hold up to V nodes. DFS uses the recursion stack, which can go
  up to V calls deep.
- The adjacency list itself takes O(V + E) to store the graph.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is BFS?
A1. Breadth First Search explores a graph level by level, using a
    queue. It visits all nodes at distance 1, then distance 2, and
    so on.

Q2. What is DFS?
A2. Depth First Search goes as deep as possible along a path before
    backtracking. It uses a stack, or recursion, which uses the call
    stack.

Q3. Which data structure does BFS use? And DFS?
A3. BFS uses a queue (FIFO). DFS uses a stack (LIFO). In my program,
    DFS uses recursion, and the system call stack works as the stack.

Q4. Which algorithm finds the shortest path in terms of number of
    edges?
A4. BFS. It checks all nodes closer to the start before the farther
    ones, so the first time it reaches the goal, the path has the
    fewest edges. In my output BFS gave 2 edges and DFS gave 4.

Q5. Why does DFS not guarantee the shortest path?
A5. DFS commits to one branch and goes deep. It stops at the first
    path it finds, which may be long. In my program it went through
    Library, Canteen and Ground (4 edges) even though a 2-edge route
    through Lab existed.

Q6. Why did BFS and DFS give different paths in your program?
A6. BFS explored both neighbours of Building (Library and Lab) before
    going further, so it found the Lab route. DFS took the first
    neighbour (Library) and went deep, so it found the long route.
    The result of DFS also depends on the order of neighbours in the
    adjacency list.

Q7. What is an undirected graph?
A7. A graph where every edge works in both directions. If A is
    connected to B, then B is connected to A. A corridor can be used
    both ways, so the campus is undirected.

Q8. What is an adjacency list? Why did you use it?
A8. For each node, it stores a list of its neighbours. It uses less
    memory than a matrix for graphs with few edges and lets us visit
    all neighbours quickly. The space is O(V + E).

Q9. What is the difference between an adjacency list and an adjacency
    matrix?
A9. A matrix is a V x V table that uses O(V^2) space and can check
    "is there an edge between a and b" in O(1) time. A list uses
    O(V + E) space and is better for sparse graphs.

Q10. What is the use of the visited array?
A10. It remembers which nodes are already seen so that we never visit
     a node twice. The campus graph has a loop, so without it the
     search could run forever.

Q11. What is the use of the parent array?
A11. It stores from which node each node was reached. At the end, we
     follow it backwards from the goal to the start to rebuild the
     path.

Q12. Why do you mark a node visited when adding it to the queue in
     BFS, and not when removing it?
A12. So the same node is not added to the queue more than once by
     different neighbours. It saves time and keeps the parent
     correct (the parent is the first, and shortest, way to reach
     that node).

Q13. What is the time complexity of BFS and DFS?
A13. Both are O(V + E) with an adjacency list. Every node and every
     edge is processed a fixed number of times.

Q14. What is the space complexity of BFS and DFS?
A14. Both are O(V). BFS keeps a queue, DFS keeps the recursion stack,
     and both keep visited[] and parent[].

Q15. When is BFS using more memory than DFS?
A15. In wide graphs, because the queue can hold a whole level of
     nodes at once. DFS only stores the current path, so it uses
     less memory in such graphs.

Q16. Are BFS and DFS complete? Are they optimal?
A16. Both are complete in a finite graph (with a visited array): they
     will find a path if one exists. BFS is optimal for the number of
     edges (unweighted graph). DFS is not optimal.

Q17. Would BFS give the shortest path if corridors had different
     lengths?
A17. No. BFS counts steps, not distance. For weighted graphs, we use
     Dijkstra's algorithm or A* search (as in Problem 1).

Q18. What is backtracking in DFS?
A18. When DFS reaches a node with no unvisited neighbours (a dead
     end), it returns to the previous node and tries another
     neighbour. In the code, this happens when dfsVisit returns
     false.

Q19. How does your DFS stop as soon as the goal is found?
A19. dfsVisit returns true when it reaches the goal. Each earlier
     call checks "if (dfsVisit(...)) return true;" and passes the
     true value back up, so all calls end immediately.

Q20. What happens if there is no path to the safe point?
A20. In BFS, the queue becomes empty and the program prints "No path
     found!" and returns -1. In DFS, dfsVisit returns false for the
     start node, and the program prints the same message.

Q21. What does -1 mean in the parent array?
A21. It means "no parent". The start node has no parent, so the loop
     in displayPath stops when it reaches -1.

Q22. Why is the path printed in reverse and then fixed?
A22. We rebuild it from the goal back to the start, so it comes out
     backwards. reverse() turns it into the correct order from the
     start to the goal.

Q23. How is the number of edges calculated?
A23. Number of edges = number of nodes in the path - 1. For example,
     the path Building, Lab, Safe Point has 3 nodes and 2 edges.

Q24. What is the difference between traversal sequence and the path?
A24. The traversal sequence is ALL buildings the algorithm visited,
     in order. The path is only the buildings on the final route from
     the start to the goal. For BFS, the traversal included Library
     and Canteen, but the path did not.

Q25. Why is BFS better for the evacuation problem?
A25. In an emergency, the fastest route (fewest corridors) is the
     best. BFS guarantees the shortest path, so it is the right
     choice.

Q26. Can DFS ever be better than BFS?
A26. Yes. DFS uses less memory in wide graphs and is useful for
     problems like detecting cycles, topological sorting, finding
     connected components and solving mazes or puzzles where any
     path is acceptable.

Q27. Can DFS be written without recursion?
A27. Yes. Use an explicit stack: push the start, then repeatedly pop
     a node, visit it, and push its unvisited neighbours.

Q28. What happens if you swap the order of neighbours in the
     adjacency list?
A28. BFS will still give a shortest path (the length stays 2, but the
     path may change if there are several shortest ones). DFS may
     give a different path, because it follows the first neighbour
     in the list.

Q29. What are real-life uses of BFS and DFS?
A29. BFS: shortest path in unweighted maps, social network distance
     (friends of friends), web crawlers, GPS in simple networks.
     DFS: maze solving, cycle detection, topological sorting,
     finding connected components, solving puzzles.

Q30. What is the difference between BFS/DFS and A*?
A30. BFS and DFS are uninformed (blind) searches that use no
     knowledge about the goal. A* is an informed search that uses a
     heuristic and edge costs to find the cheapest path.
*/
