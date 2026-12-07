#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;

string nodes[N] = {
    "Pharmacy", "Reception", "Corridor",
    "Ward", "Lift", "Patient Room"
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
    int count = 0;

    fill(parent, parent + N, -1);

    queue<int> q;
    q.push(start);
    visited[start] = true;

    cout << "\nBFS Traversal: ";

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        count++;
        cout << nodes[current] << " ";

        if (current == goal)
        {
            cout << endl;
            displayPath(parent, goal);
            return count;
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
    return count;
}

// 4. DFS supporting function
bool dfsVisit(int current, int goal,
              bool visited[], int parent[],
              int &count)
{
    visited[current] = true;
    count++;

    cout << nodes[current] << " ";

    if (current == goal)
        return true;

    for (int next : graph[current])
    {
        if (!visited[next])
        {
            parent[next] = current;

            if (dfsVisit(next, goal, visited,
                         parent, count))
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
    int count = 0;

    fill(parent, parent + N, -1);

    cout << "\nDFS Traversal: ";

    if (dfsVisit(start, goal, visited, parent, count))
    {
        cout << endl;
        displayPath(parent, goal);
    }
    else
        cout << "\nNo path found!\n";

    return count;
}

// 6. Main function
int main()
{
    int start = 0;
    int goal = 5;

    int bfsCount = BFS(start, goal);
    int dfsCount = DFS(start, goal);

    cout << "\n--- Comparison ---\n";
    cout << "BFS explored nodes: " << bfsCount << endl;
    cout << "DFS explored nodes: " << dfsCount << endl;

    if (bfsCount < dfsCount)
        cout << "BFS explored fewer nodes.\n";

    else if (dfsCount < bfsCount)
        cout << "DFS explored fewer nodes.\n";

    else
        cout << "Both explored equal nodes.\n";

    return 0;
}




/*
=====================================================================
PROBLEM 4: HOSPITAL DELIVERY ROBOT ROUTE FINDER USING BFS AND DFS
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A delivery robot inside a hospital must carry medicines from the
  Pharmacy to the Patient Room.
- The hospital has places like reception, corridor, ward and lift,
  joined to each other.
- We must find a route using BFS and DFS, show which locations were
  visited, show the final route, and COMPARE HOW MANY NODES each
  algorithm explored.

NOTE: This program is built the same way as Problem 3 (same graph
shape, same BFS and DFS). The new part is that here we COUNT the
nodes explored by each algorithm and compare them.

WHAT IS A GRAPH?
- A graph is a set of points (NODES) joined by lines (EDGES).
- Here, every hospital location is a node, and every connection
  (a corridor, a lift link, a door) is an edge.
- The graph is undirected (the robot can go both ways) and
  unweighted (every connection counts as 1 step).

THE HOSPITAL GRAPH IN THIS PROGRAM:
- Nodes: 0 Pharmacy, 1 Reception, 2 Corridor, 3 Ward, 4 Lift,
         5 Patient Room.
- Connections: Pharmacy-Reception, Pharmacy-Corridor,
               Reception-Ward, Corridor-Patient Room,
               Ward-Lift, Lift-Patient Room.
- Picture it as a ring:

        Pharmacy --- Reception --- Ward
           |                        |
        Corridor --- Patient Room --- Lift

  There are TWO ways from Pharmacy to Patient Room: a short way
  (through Corridor) and a long way (through Reception, Ward and
  Lift).

WHAT IS BFS (BREADTH FIRST SEARCH)?
- BFS explores LEVEL BY LEVEL: first the start, then all nodes 1 step
  away, then all nodes 2 steps away, and so on.
- It uses a QUEUE (First In, First Out, like a line of people).
- The first time it reaches the goal, the path has the FEWEST edges.
- Simple way to say it: "BFS spreads out like ripples in water."

WHAT IS DFS (DEPTH FIRST SEARCH)?
- DFS goes as DEEP as possible along one path first. At a dead end,
  it goes back (BACKTRACKS) and tries another path.
- It uses a STACK (Last In, First Out). In this program, the
  recursion (function calling itself) provides the stack.
- DFS finds A path, not necessarily the shortest.

WHAT DOES "NODES EXPLORED" MEAN HERE?
- In this program, a node counts as EXPLORED when the algorithm
  actually VISITS it (takes it out of the queue for BFS, or enters
  it for DFS) and prints it.
- A node that was only added to the queue (discovered) but never
  taken out is NOT counted. Example: in BFS, Lift gets added to the
  queue but the search ends before it is taken out, so it is not
  counted.

WHY DO WE COMPARE NODES EXPLORED?
- The number of explored nodes shows how much WORK (time) the
  algorithm did before finding the goal.
- Fewer explored nodes means a faster search. But fewer explored
  nodes does NOT mean a shorter path. These are two different
  things:
     * Nodes explored = effort of the search.
     * Path edges     = quality (length) of the route found.
- Which algorithm explores fewer nodes depends on the graph and on
  where the goal is. It is not always BFS or always DFS.
  In general: if the goal is near the start, BFS is quick. If the
  goal is deep and DFS happens to go in the right direction, DFS is
  quick. In the worst case, both explore all nodes.

WHY visited[] AND parent[]?
- visited[] remembers which locations are already seen, so the robot
  does not go in circles (this graph has a loop).
- parent[x] remembers "from which location we came to x". At the end,
  we follow parents backwards from the goal to rebuild the route.

BFS vs DFS (important for the viva):
- Data structure : BFS uses a queue. DFS uses a stack/recursion.
- Shortest path  : BFS guarantees it (unweighted graph). DFS does not.
- Memory         : BFS can store a whole level. DFS stores the
                   current path only.
- Completeness   : Both find a path if one exists (finite graph with
                   visited array).


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- The first line brings in all standard C++ tools (cout, vector,
  queue, reverse, fill, string and so on). The second line lets us
  write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 6; there are 6 locations in total.
- string nodes[N] stores the names. Index 0 is "Pharmacy", 1 is
  "Reception", 2 is "Corridor", 3 is "Ward", 4 is "Lift", 5 is
  "Patient Room". The program works with numbers 0 to 5 and uses
  this array only to print names.
- vector<int> graph[N] is an ADJACENCY LIST: for each node, the list
  of its neighbours.
      graph[0] = {1, 2}   Pharmacy   -> Reception, Corridor
      graph[1] = {0, 3}   Reception  -> Pharmacy, Ward
      graph[2] = {0, 5}   Corridor   -> Pharmacy, Patient Room
      graph[3] = {1, 4}   Ward       -> Reception, Lift
      graph[4] = {3, 5}   Lift       -> Ward, Patient Room
      graph[5] = {2, 4}   Patient Room -> Corridor, Lift
  Every connection appears in both lists, so the graph is
  undirected.

SECTION 2: displayPath(parent[], goal)
- Rebuilds and prints the final route, and returns the number of
  edges.
- Starting at the goal, it follows parent links backwards until it
  reaches -1 (-1 means "no parent", which is true only for the
  start). This gives the route in reverse, so reverse() flips it.
- It prints names with " -> " between them, then prints the number
  of edges (nodes in path minus 1).

SECTION 3: BFS(start, goal)
Variables:
- visited[N]: true for locations already seen.
- parent[N]: all set to -1 with fill().
- count: counts the explored nodes (starts at 0).
- queue<int> q: the waiting line.
Steps:
 1. Push the start in the queue and mark it visited.
 2. While the queue is not empty:
     a. Take the front node (current) and remove it.
     b. count++ (one more node explored) and print its name. These
        printed names form the "BFS Traversal".
     c. If current is the goal: print a new line, print the route
        with displayPath(), and RETURN count.
     d. Otherwise, for every unvisited neighbour: mark it visited,
        set its parent to current, and push it to the queue.
 3. If the queue becomes empty, print "No path found!" and return
    count.
- Unlike Problem 3, BFS here returns the COUNT of explored nodes,
  not the path length.

SECTION 4: dfsVisit(current, goal, visited[], parent[], count)
- A RECURSIVE function. "int &count" is a REFERENCE, which means the
  same count variable is shared by all the recursive calls, so each
  call can add 1 to the same counter.
 1. Mark current as visited, do count++ and print its name.
 2. If current is the goal, return true.
 3. For every unvisited neighbour (in list order): set its parent to
    current and call dfsVisit on it (go deeper). If that call returns
    true, return true immediately.
 4. If no neighbour leads to the goal, return false. The function
    goes back to the previous node (BACKTRACKING).

SECTION 5: DFS(start, goal)
- Prepares visited[], parent[] and count, prints "DFS Traversal:",
  and calls dfsVisit().
- If it returns true, it prints the route with displayPath().
  Otherwise it prints "No path found!".
- It returns the count of explored nodes.

SECTION 6: main()
- start = 0 (Pharmacy) and goal = 5 (Patient Room).
- It runs BFS and DFS and stores their counts.
- It prints both counts, and then prints which algorithm explored
  fewer nodes (or that both explored an equal number).


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

BFS (start = Pharmacy, goal = Patient Room):
- Queue: [Pharmacy]. Take Pharmacy (count = 1). Add Reception and
  Corridor (parent = Pharmacy).
  Queue: [Reception, Corridor]
- Take Reception (count = 2). Add Ward (parent = Reception).
  Queue: [Corridor, Ward]
- Take Corridor (count = 3). Add Patient Room (parent = Corridor).
  Queue: [Ward, Patient Room]
- Take Ward (count = 4). Add Lift (parent = Ward).
  Queue: [Patient Room, Lift]
- Take Patient Room (count = 5). It is the goal, so stop.
  (Lift was added to the queue but never taken out, so it is not
  counted.)

  BFS Traversal: Pharmacy Reception Corridor Ward Patient Room
  Path: Pharmacy -> Corridor -> Patient Room
  Number of edges: 2

DFS (start = Pharmacy, goal = Patient Room):
- Visit Pharmacy (count = 1). First neighbour is Reception, so go
  there.
- Visit Reception (count = 2). Pharmacy is visited, so go to Ward.
- Visit Ward (count = 3). Reception is visited, so go to Lift.
- Visit Lift (count = 4). Ward is visited, so go to Patient Room.
- Visit Patient Room (count = 5). It is the goal, so return true all
  the way back.
  (Corridor was never visited.)

  DFS Traversal: Pharmacy Reception Ward Lift Patient Room
  Path: Pharmacy -> Reception -> Ward -> Lift -> Patient Room
  Number of edges: 4

COMPARISON OUTPUT:
  BFS explored nodes: 5
  DFS explored nodes: 5
  Both explored equal nodes.

CONCLUSION (very important to say in the viva):
- BOTH algorithms explored the SAME number of nodes (5 out of 6) for
  this goal, so on search effort they are equal here.
- But the routes are different: BFS found the SHORT route (2 edges)
  and DFS found the LONG route (4 edges). So BFS gives a better
  route for the same effort.
- This shows that the number of nodes explored and the route length
  are two different measures.
- For a medicine delivery robot, we want the shortest route, so BFS
  is the better choice.


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have modelled the hospital as an undirected graph
using an adjacency list, where every location such as Pharmacy,
Reception, Corridor, Ward, Lift and Patient Room is a node. I have
implemented BFS and DFS to find a route for the delivery robot from
the Pharmacy to the Patient Room. BFS uses a queue and explores level
by level. DFS uses recursion and goes deep before backtracking. Both
use a visited array to avoid loops and a parent array to rebuild the
route. I also keep a counter to count how many nodes each algorithm
explores. In this graph, both algorithms explored 5 nodes, so the
effort was equal. But BFS found the shortest route, Pharmacy ->
Corridor -> Patient Room with 2 edges, while DFS found a longer
route of 4 edges. So BFS is the better choice for the robot."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(V = number of nodes (locations), E = number of edges (connections))

TIME COMPLEXITY: O(V + E) for both BFS and DFS
- Each location is visited once (V work) and each connection is
  checked from both its ends (about E work), because we use an
  adjacency list.
- With an adjacency matrix, it would be O(V^2).

SPACE COMPLEXITY: O(V) for both BFS and DFS
- visited[] and parent[] take O(V). BFS also keeps a queue (up to V
  nodes). DFS uses the recursion stack (up to V calls deep).
- The adjacency list itself takes O(V + E).


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is BFS and what is DFS?
A1. BFS (Breadth First Search) explores a graph level by level using
    a queue. DFS (Depth First Search) goes as deep as possible along
    one path and then backtracks, using a stack or recursion.

Q2. How did you model the hospital?
A2. As an undirected graph. Each location (Pharmacy, Reception,
    Corridor, Ward, Lift, Patient Room) is a node, and each direct
    connection between two locations is an edge. It is stored as an
    adjacency list.

Q3. How many nodes did BFS and DFS explore in your program?
A3. Both explored 5 nodes. BFS explored Pharmacy, Reception,
    Corridor, Ward and Patient Room. DFS explored Pharmacy,
    Reception, Ward, Lift and Patient Room.

Q4. If both explored 5 nodes, why are the routes different?
A4. The number of explored nodes shows the effort of the search, but
    the route depends on the order in which nodes are explored. BFS
    reaches the goal through the nearest nodes (2 edges). DFS goes
    deep through the first neighbour (Reception) and reaches the
    goal through a longer route (4 edges).

Q5. Which algorithm gives the shortest route?
A5. BFS, because it explores all closer nodes before farther ones.
    It gave 2 edges, and DFS gave 4 edges.

Q6. Does exploring fewer nodes mean a shorter path?
A6. No. They are different measures. Nodes explored is the amount of
    work done, and path length is the quality of the result. DFS can
    explore few nodes and still give a long path.

Q7. Does BFS always explore fewer nodes than DFS (or the reverse)?
A7. No. It depends on the graph and the goal position. If the goal
    is close to the start, BFS is quick. If DFS goes in the right
    direction at once, DFS is quick. In the worst case both explore
    all V nodes.

Q8. How do you count the explored nodes in your code?
A8. In BFS, count++ is done when a node is taken out of the queue.
    In DFS, count++ is done when dfsVisit is entered for a node. A
    node that is only added to the queue but never taken out is not
    counted (Lift in BFS).

Q9. Why is count passed as "int &count" in dfsVisit?
A9. The & makes it a reference, so all recursive calls share the SAME
    variable. If it was passed by value, each call would have its own
    copy, and the total would be lost.

Q10. What is the role of the visited array?
A10. It remembers which locations are already seen, so the robot
     never visits a location twice. This graph has a loop, so
     without it the search could run forever.

Q11. What is the role of the parent array?
A11. It stores from which location each location was reached. At the
     end we follow it from the goal back to the start to get the
     route.

Q12. What is an adjacency list and why did you use it?
A12. It stores, for each node, a list of its neighbours. It saves
     memory for graphs with few edges and gives fast access to all
     neighbours. Space is O(V + E).

Q13. What is the time complexity of BFS and DFS?
A13. Both are O(V + E) with an adjacency list.

Q14. What is the space complexity of BFS and DFS?
A14. Both are O(V). BFS keeps a queue, DFS uses the recursion stack,
     and both keep visited[] and parent[].

Q15. What data structure does BFS use? And DFS?
A15. BFS uses a queue (FIFO). DFS uses a stack (LIFO). In my program
     DFS uses recursion, so the system call stack acts as the stack.

Q16. What is backtracking in DFS?
A16. When DFS reaches a location with no unvisited neighbours, it
     returns to the previous location and tries another neighbour.
     In the code this is when dfsVisit returns false.

Q17. Are BFS and DFS complete and optimal?
A17. Both are complete in a finite graph (with a visited array), so
     they find a path if one exists. BFS is optimal for the number
     of edges in an unweighted graph. DFS is not optimal.

Q18. What if the connections had different lengths (for example
     distances in metres)?
A18. BFS only counts steps, so it would not give the shortest
     distance. We would use Dijkstra's algorithm or A* search
     instead (like Problem 1).

Q19. What happens if there is no route to the patient room?
A19. In BFS, the queue becomes empty and it prints "No path found!".
     In DFS, dfsVisit returns false for the start and it prints the
     same message.

Q20. Why does the robot need the shortest route in a hospital?
A20. Medicines are often urgent, and a shorter route means less time,
     less battery use and less chance of meeting obstacles or people.
     BFS gives the fewest connections.

Q21. Which algorithm uses more memory?
A21. BFS can use more memory in wide graphs, because the queue can
     hold a whole level. DFS stores only the current path, so it
     usually uses less memory.

Q22. What would change if the goal was the Ward instead?
A22. Then BFS would reach Ward through Reception (2 edges) after
     exploring Pharmacy, Reception, Corridor and Ward. DFS would also
     go Pharmacy, Reception, Ward. So the counts and the routes
     depend on the goal. (You can say this to show that results
     change with the goal.)

Q23. What is the difference between the traversal and the route?
A23. The traversal is ALL locations the algorithm visited, in order.
     The route is only the locations on the final path from the start
     to the goal. In BFS, Reception and Ward were in the traversal
     but not in the route.

Q24. How is the number of edges in the route calculated?
A24. Number of nodes in the path minus 1. The route Pharmacy,
     Corridor, Patient Room has 3 nodes, so 2 edges.

Q25. What is the difference between this program and Problem 3?
A25. The algorithms are the same. In Problem 3, the program compares
     the path length (edges). In Problem 4, the program compares the
     number of nodes explored by each algorithm.

Q26. Can DFS be done without recursion?
A26. Yes, with an explicit stack: push the start, then repeatedly pop
     a node, visit it, and push its unvisited neighbours.

Q27. What are real-life uses of BFS and DFS?
A27. BFS: shortest path in unweighted maps, social network distance,
     web crawlers. DFS: maze solving, cycle detection, topological
     sorting, finding connected components.

Q28. What is the difference between BFS/DFS and A*?
A28. BFS and DFS are uninformed (blind) searches. They do not know
     where the goal is. A* is informed. It uses a heuristic and edge
     costs to find the cheapest path.
*/
