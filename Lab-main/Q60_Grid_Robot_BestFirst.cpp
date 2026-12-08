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

int heuristic(int r,int c) {
    return abs(r-5)+abs(c-5);
}

int main() {
    bool visited[6][6]={};
    int pr[6][6],pc[6][6];

    for(int i=0;i<6;i++)
        for(int j=0;j<6;j++)
            pr[i][j]=-1;

    priority_queue<
        tuple<int,int,int>,
        vector<tuple<int,int,int>>,
        greater<tuple<int,int,int>>
    > pq;

    pq.push({heuristic(0,0),0,0});
    visited[0][0]=true;

    bool found=false;

    while(!pq.empty()) {
        auto [h,r,c]=pq.top();
        pq.pop();

        cout<<"Expanded: ("<<r<<","<<c<<")\n";

        if(r==5&&c==5) {
            found=true;
            break;
        }

        for(int d=0;d<4;d++) {
            int nr=r+dr[d],nc=c+dc[d];

            if(nr>=0&&nr<6&&nc>=0&&nc<6&&
               grid[nr][nc]==0&&!visited[nr][nc]) {

                visited[nr][nc]=true;
                pr[nr][nc]=r;
                pc[nr][nc]=c;

                pq.push({heuristic(nr,nc),nr,nc});
            }
        }
    }

    if(!found) {
        cout<<"No path found";
        return 0;
    }

    vector<pair<int,int>> path;
    int r=5,c=5;

    while(r!=-1) {
        path.push_back({r,c});
        int nr=pr[r][c],nc=pc[r][c];
        r=nr;c=nc;
    }

    reverse(path.begin(),path.end());

    cout<<"\nGreedy Best First Path:\n";
    for(auto [x,y]:path)
        cout<<"("<<x<<","<<y<<") ";
    cout<<"\nPath Length: "<<path.size()-1;
}



/*
=====================================================================
PROBLEM 60: AUTONOMOUS WAREHOUSE ROBOT NAVIGATION USING GREEDY
            BEST-FIRST SEARCH
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- An autonomous warehouse robot must travel from Start S = (0, 0)
  to Goal G = (5, 5) on a 6 x 6 grid.
- In the grid:
    * 0 = Free cell (robot can move here)
    * 1 = Obstacle (shelves/walls—robot cannot enter)
- The robot can move in 4 directions: Up, Down, Left, Right.
- We use GREEDY BEST-FIRST SEARCH to navigate from S to G.

HOW DOES GREEDY BEST-FIRST SEARCH WORK? (very important for the viva)
- Unlike A* Search (Problem 59), which evaluates cells using
  f(n) = g(n) + h(n), Greedy Best-First Search evaluates cells
  using ONLY the heuristic:
      f(n) = h(n)
  where h(n) is the MANHATTAN DISTANCE to Goal (5, 5):
      h(r, c) = |r - 5| + |c - 5|
- It completely IGNORES the distance already traveled from Start
  (g(n)) and greedily expands whichever cell looks closest to the
  goal right now!
- PRIORITY QUEUE (Min-Heap):
    * Stores discovered cells sorted by their SMALLEST h(n) value.
    * At each step, it pops the cell closest to (5, 5).
- VISITED ARRAY (visited[6][6]):
    * Marks each cell as visited as soon as it is discovered so it
      is never pushed into the priority queue twice.
- IMPORTANT TRADE-OFF:
    * Greedy Best-First Search is very fast and simple, but unlike
      A*, it is NOT guaranteed to find the shortest path on every
      grid (it can get lured into long detours around walls).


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
- int heuristic(int r, int c): returns Manhattan distance
  abs(r - 5) + abs(c - 5) to Goal (5, 5).

SECTION 2: DATA STRUCTURES & INITIALIZATION
- bool visited[6][6] = {}; tracks discovered cells (all false).
- int pr[6][6], pc[6][6]; store parent row and column for each
  cell so we can trace the path back at the end (pr initialized
  to -1).
- priority_queue<tuple<int,int,int>, ..., greater<...>> pq:
  a MIN-HEAP storing {h, r, c} so pq.top() always gives the cell
  with the smallest heuristic value h.
- Pushes {heuristic(0, 0), 0, 0} into pq, marks visited[0][0] =
  true, and sets found = false.

SECTION 3: MAIN GREEDY BEST-FIRST SEARCH LOOP
- Loops while !pq.empty():
    1. Pops {h, r, c} with the smallest Manhattan distance to goal.
    2. Prints "Expanded: (r, c)".
    3. If r == 5 && c == 5 (reached goal), sets found = true and
       breaks out immediately.
    4. Checks all 4 neighbors (nr, nc):
       - Must be inside [0, 5], free (grid[nr][nc] == 0), and
         unvisited (!visited[nr][nc]).
       - Marks visited[nr][nc] = true, saves parent (r, c) in pr
         and pc, and pushes {heuristic(nr, nc), nr, nc} into pq.

SECTION 4: PATH RECONSTRUCTION & OUTPUT
- If !found, prints "No path found" and exits.
- Otherwise backtracks from (5, 5) to (0, 0) using pr and pc until
  r == -1, reverses the path vector so it goes from Start to Goal,
  and prints "Greedy Best First Path:" and "Path Length:"
  (path.size() - 1 steps).


=====================================================================
PART 3: DRY RUN (tracing Greedy Best-First Search step by step)
=====================================================================

Start (0,0) -> h = |0-5| + |0-5| = 10.
  1. Expand (0,0) [h=10] -> pushes (0,1) [h=9]
  2. Expand (0,1) [h=9]  -> pushes (0,2) [h=8]
  3. Expand (0,2) [h=8]  -> pushes (1,2) [h=7]
  4. Expand (1,2) [h=7]  -> pushes (2,2) [h=6]
  5. Expand (2,2) [h=6]  -> pushes (2,1) [h=7] and (2,3) [h=5]
  6. Expand (2,3) [h=5]  -> pushes (2,4) [h=4]
  7. Expand (2,4) [h=4]  -> pushes (1,4) [h=5] and (2,5) [h=3]
  8. Expand (2,5) [h=3]  -> pushes (3,5) [h=2]
  9. Expand (3,5) [h=2]  -> pushes (4,5) [h=1]
 10. Expand (4,5) [h=1]  -> pushes (4,4) [h=2] and (5,5) [h=0]
 11. Expand (5,5) [h=0]  -> GOAL REACHED!

On this specific grid, Greedy Best-First Search expands only 11
cells and finds the 10-step path directly!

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

  Greedy Best First Path:
  (0,0) (0,1) (0,2) (1,2) (2,2) (2,3) (2,4) (2,5) (3,5) (4,5) (5,5)
  Path Length: 10


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented Greedy Best-First Search for
autonomous warehouse robot navigation on a 6 by 6 grid from (0,0)
to (5,5). Unlike A* search which uses f(n) = g(n) + h(n), Greedy
Best-First Search prioritizes cells using only the Manhattan
distance heuristic h(n) = |r - 5| + |c - 5| inside a min-heap
priority queue. A visited array prevents revisiting cells, and
parent arrays pr and pc reconstruct the path once the goal is
reached. On this grid, it expands only 11 cells and finds a
collision-free path of length 10, though in general Greedy
Best-First Search is not guaranteed to be optimal."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(V = N * N = 36 grid cells, E <= 4V edges)

TIME COMPLEXITY: O(V log V)
- Each cell is visited and pushed/popped from the min-heap
  priority queue at most once, taking O(log V) per cell.

SPACE COMPLEXITY: O(V)
- Storing the grid, visited, pr, pc arrays, and the priority queue
  takes O(V) = O(N^2) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is the key difference between Greedy Best-First Search
    (Problem 60) and A* Search (Problem 59)?
A1. A* uses f(n) = g(n) + h(n) (actual cost so far + heuristic),
    which guarantees the shortest path. Greedy Best-First Search
    uses ONLY f(n) = h(n) (heuristic to goal), so it is simpler
    and often fast, but NOT guaranteed to find the shortest path.

Q2. Why do we use "greater<tuple<int,int,int>>" in the
    priority_queue?
A2. C++ priority_queue is a max-heap by default. Passing
    "greater<...>" converts it into a MIN-HEAP so it always pops
    the cell with the smallest Manhattan distance to the goal.

Q3. Why does Greedy Best-First Search use a simple "visited" array
    instead of updating "g[nr][nc]" like A*?
A3. Because Greedy Best-First Search does not track path cost g(n)
    at all—once a cell is discovered, it never needs to be
    re-evaluated with a cheaper g-cost.

Q4. Why is "Path Length" printed as "path.size() - 1"?
A4. Because "path" stores all 11 cells including both the Start
    cell (0,0) and the Goal cell (5,5), and the number of moves
    (edges) between 11 cells is 11 - 1 = 10.

Q5. Can Greedy Best-First Search get stuck in a loop?
A5. Not in this implementation, because the "visited[6][6]" array
    ensures every cell is expanded at most once.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(V log V) and space complexity is O(V),
    where V = 36 is the number of grid cells.
*/
