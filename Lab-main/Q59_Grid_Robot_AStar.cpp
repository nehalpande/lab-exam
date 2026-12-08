#include <bits/stdc++.h>
using namespace std;

int grid[6][6]={
    {0,0,0,1,0,0},
    {1,1,0,1,0,1},
    {0,0,0,0,0,0},
    {0,1,1,1,1,0},
    {0,0,0,0,0,0},
    {1,1,0,1,1,0}
};

int dr[]={-1,1,0,0}, dc[]={0,0,-1,1};

int h(int r,int c) {
    return abs(r-5)+abs(c-5);
}

int main() {
    pair<int,int> start={0,0}, goal={5,5};

    const int INF=1e9;
    int g[6][6], parentR[6][6], parentC[6][6];
    bool closed[6][6]={};

    for(int i=0;i<6;i++)
        for(int j=0;j<6;j++)
            g[i][j]=INF, parentR[i][j]=-1;

    priority_queue<
        tuple<int,int,int>,
        vector<tuple<int,int,int>>,
        greater<tuple<int,int,int>>
    > open;

    g[0][0]=0;
    open.push({h(0,0),0,0});

    while(!open.empty()) {
        auto [f,r,c]=open.top();
        open.pop();

        if(closed[r][c]) continue;
        closed[r][c]=true;

        cout<<"Expanded: ("<<r<<","<<c<<")\n";

        if(make_pair(r,c)==goal) break;

        for(int d=0;d<4;d++) {
            int nr=r+dr[d], nc=c+dc[d];

            if(nr>=0&&nr<6&&nc>=0&&nc<6&&
               grid[nr][nc]==0&&!closed[nr][nc]) {

                int newG=g[r][c]+1;
                if(newG<g[nr][nc]) {
                    g[nr][nc]=newG;
                    parentR[nr][nc]=r;
                    parentC[nr][nc]=c;
                    open.push({newG+h(nr,nc),nr,nc});
                }
            }
        }
    }

    if(g[5][5]==INF) {
        cout<<"No path found";
        return 0;
    }

    vector<pair<int,int>> path;
    int r=5,c=5;

    while(r!=-1) {
        path.push_back({r,c});
        int nr=parentR[r][c], nc=parentC[r][c];
        r=nr; c=nc;
    }

    reverse(path.begin(),path.end());

    cout<<"\nOptimal Path:\n";
    for(auto [x,y]:path)
        cout<<"("<<x<<","<<y<<") ";

    cout<<"\nPath Cost: "<<g[5][5];
}


/*
=====================================================================
PROBLEM 59: AUTONOMOUS WAREHOUSE ROBOT NAVIGATION USING A* SEARCH
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- An autonomous warehouse robot needs to travel from Start
  S = (0, 0) to Goal G = (5, 5) on a 6 x 6 grid.
- In the grid:
    * 0 = Free cell (robot can move here)
    * 1 = Obstacle (shelves/walls—robot cannot enter)
- The robot can move in 4 directions: Up, Down, Left, Right (each
  move has a cost of 1).
- We use the A* (A-Star) SEARCH ALGORITHM to guarantee finding the
  SHORTEST collision-free path while expanding as few cells as
  possible.

HOW DOES A* SEARCH WORK? (very important for the viva)
- A* combines the best of Dijkstra's Algorithm (actual distance
  traveled) and Greedy Best-First Search (estimated distance to
  goal) using the evaluation function:
      f(n) = g(n) + h(n)
  where:
    * g(n) = exact cost (number of steps) from Start (0,0) to cell n.
    * h(n) = heuristic estimate from cell n to Goal (5,5). Here we
             use MANHATTAN DISTANCE:
                 h(r, c) = |r - 5| + |c - 5|
    * f(n) = estimated total cost of the cheapest path through n.
- OPEN LIST (Min-Heap priority_queue):
    * Stores discovered cells sorted by their SMALLEST f(n) value.
    * In every step, A* pops and expands the cell with the lowest f.
- CLOSED LIST (closed[6][6]):
    * Marks cells already expanded so we never re-expand them.
- OPTIMALITY GUARANTEE:
    * Because Manhattan distance never overestimates the true
      number of steps on a 4-directional grid (it is ADMISSIBLE),
      A* is guaranteed to find the shortest possible path!


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, vector, pair, tuple,
  priority_queue, greater, abs, reverse) and skips writing std::.

SECTION 1: GRID, DIRECTIONS & HEURISTIC
- int grid[6][6]: 6 x 6 warehouse map (0 = free, 1 = obstacle).
- int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
  row/column offsets for Up, Down, Left, Right.
- int h(int r, int c): returns Manhattan distance
  abs(r - 5) + abs(c - 5) to Goal (5, 5).

SECTION 2: A* DATA STRUCTURES & INITIALIZATION
- start = {0, 0}, goal = {5, 5}, INF = 1e9.
- g[6][6]: stores shortest known distance from Start to each cell
  (initialized to INF).
- parentR[6][6], parentC[6][6]: store the parent cell's coordinates
  so we can reconstruct the path at the end (initialized to -1).
- closed[6][6]: tracks expanded cells (initialized to false).
- priority_queue<tuple<int,int,int>, ..., greater<...>> open:
  a MIN-HEAP storing {f, r, c} so open.top() always gives the cell
  with the smallest f-value.
- Sets g[0][0] = 0 and pushes {h(0, 0), 0, 0} into open.

SECTION 3: MAIN A* SEARCH LOOP
- Loops while !open.empty():
    1. Pops {f, r, c} with the smallest f-value.
    2. If closed[r][c] is already true, skips it (lazy deletion for
       outdated heap entries). Otherwise marks closed[r][c] = true.
    3. Prints "Expanded: (r, c)".
    4. If (r, c) == goal, breaks out immediately (shortest path
       found!).
    5. Checks all 4 neighbors (nr, nc):
       - Must be inside [0, 5], free (grid[nr][nc] == 0), and not
         in closed.
       - Computes newG = g[r][c] + 1.
       - If newG < g[nr][nc], updates g[nr][nc], records parent
         (r, c), and pushes {newG + h(nr, nc), nr, nc} into open.

SECTION 4: PATH RECONSTRUCTION & OUTPUT
- If g[5][5] == INF, prints "No path found" and exits.
- Otherwise backtracks from (5, 5) to (0, 0) using parentR and
  parentC until r == -1, reverses the path vector so it runs from
  Start to Goal, and prints "Optimal Path:" and "Path Cost:".


=====================================================================
PART 3: DRY RUN (tracing A* step by step)
=====================================================================

Start (0,0) -> g = 0, h = 10, f = 10.
Notice that every cell along the right-hand route has f = 10:
  1. Expand (0,0) [f=10] -> pushes (0,1) [g=1, h=9, f=10]
  2. Expand (0,1) [f=10] -> pushes (0,2) [g=2, h=8, f=10]
  3. Expand (0,2) [f=10] -> pushes (1,2) [g=3, h=7, f=10]
  4. Expand (1,2) [f=10] -> pushes (2,2) [g=4, h=6, f=10]
  5. Expand (2,2) [f=10] -> pushes (2,1) [f=12] and (2,3) [f=10]
  6. Expand (2,3) [f=10] -> pushes (2,4) [g=6, h=4, f=10]
  7. Expand (2,4) [f=10] -> pushes (1,4) [f=12] and (2,5) [f=10]
  8. Expand (2,5) [f=10] -> pushes (3,5) [g=8, h=2, f=10]
  9. Expand (3,5) [f=10] -> pushes (4,5) [g=9, h=1, f=10]
 10. Expand (4,5) [f=10] -> pushes (4,4) [f=12] and (5,5) [f=10]
 11. Expand (5,5) [f=10] -> GOAL REACHED!

Because A* always picks the smallest f (10 < 12), it NEVER wastes
time expanding the side branches (2,1), (1,4), or (4,4)!

EXPECTED OUTPUT:
  Expanded: (0,0)
  Expanded: (0,1)
  Expanded: (0,2)
  Expanded: (1,2)
  Expanded: (2,2)
  Expanded: (2,3)
  Expanded: (2,4)
  Expanded: (2,5)
  Expanded: (3,5)
  Expanded: (4,5)
  Expanded: (5,5)

  Optimal Path:
  (0,0) (0,1) (0,2) (1,2) (2,2) (2,3) (2,4) (2,5) (3,5) (4,5) (5,5)
  Path Cost: 10


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented A* search for autonomous
warehouse robot navigation on a 6 by 6 grid from (0,0) to (5,5).
Each cell is evaluated using f(n) = g(n) + h(n), where g(n) is the
exact step cost from the start and h(n) is the Manhattan distance
to the goal. A min-heap priority queue serves as the open list so
the cell with the lowest f-value is always expanded first, while a
closed array prevents re-expansion and parent arrays track the
path. Because Manhattan distance is admissible on a 4-directional
grid, A* expands only the 11 cells along the optimal route and
guarantees the shortest collision-free path with a cost of 10."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(V = N * N = 36 grid cells, E <= 4V edges)

TIME COMPLEXITY: O(V log V)
- Each grid cell is expanded at most once, and each push/pop on
  the min-heap priority queue takes O(log V) time.

SPACE COMPLEXITY: O(V)
- Storing the grid, g, parentR, parentC, closed arrays, and the
  open priority queue takes O(V) = O(N^2) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is the formula for A* search and what do g(n) and h(n)
    mean?
A1. f(n) = g(n) + h(n). g(n) is the actual cost from the start
    node to n, and h(n) is the heuristic estimated cost from n to
    the goal.

Q2. Why did you use Manhattan distance as the heuristic here?
A2. Because the robot can only move in 4 directions (Up, Down,
    Left, Right—no diagonals). Manhattan distance (|r - 5| + |c - 5|)
    is the exact minimum number of steps without obstacles, so it
    never overestimates the true cost (it is admissible), which
    guarantees A* finds the optimal path.

Q3. Why is "greater<tuple<int,int,int>>" used in the priority_queue?
A3. By default, C++ priority_queue is a max-heap (pops the largest
    value). Passing "greater<...>" turns it into a MIN-HEAP so it
    always pops the cell with the smallest f-value first.

Q4. Why do we check "if (closed[r][c]) continue;" after popping
    from open?
A4. Since C++ priority_queue doesn't support updating a key in
    place, a cell can be pushed multiple times if a shorter g-cost
    is found. The shortest one is popped and marked closed first;
    any older duplicate popped later is safely skipped.

Q5. How does A* (Problem 59) compare to ACO (Problem 52) on this
    exact same 6 x 6 warehouse grid?
A5. ACO is a probabilistic metaheuristic that took 100 iterations x
    50 ants to converge to the shortest path. A* is a deterministic
    informed search that directly expanded only 11 cells and
    guaranteed the optimal path of cost 10 in milliseconds!

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(V log V) and space complexity is O(V),
    where V = 36 is the number of grid cells.
*/
