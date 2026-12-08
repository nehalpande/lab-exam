#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N=6, ants=50, iterations=100;
    int grid[N][N] = {
        {0,0,0,1,0,0},
        {1,1,0,1,0,1},
        {0,0,0,0,0,0},
        {0,1,1,1,1,0},
        {0,0,0,0,0,0},
        {1,1,0,1,1,0}
    };

    pair<int,int> S={0,0}, G={5,5};
    double pher[N][N][4]={};
    for(auto &row:pher)
        for(auto &cell:row)
            for(double &x:cell) x=1;

    int dr[]={-1,1,0,0}, dc[]={0,0,-1,1};
    vector<pair<int,int>> best;
    int bestLen=INT_MAX;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            vector<pair<int,int>> path={S};
            bool visited[N][N]={};
            visited[0][0]=true;
            int r=0,c=0;

            for(int step=0;step<36 && make_pair(r,c)!=G;step++) {
                vector<int> moves;
                double total=0, p[4]={};

                for(int d=0;d<4;d++) {
                    int nr=r+dr[d], nc=c+dc[d];
                    if(nr>=0&&nr<N&&nc>=0&&nc<N&&
                       grid[nr][nc]==0&&!visited[nr][nc]) {
                        moves.push_back(d);
                        p[d]=pher[r][c][d]/
                            (1+abs(nr-G.first)+abs(nc-G.second));
                        total+=p[d];
                    }
                }
                if(moves.empty()) break;

                double x=(double)rand()/RAND_MAX*total;
                int chosen=moves.back();
                for(int d:moves) {
                    x-=p[d];
                    if(x<=0) {chosen=d;break;}
                }

                r+=dr[chosen]; c+=dc[chosen];
                visited[r][c]=true;
                path.push_back({r,c});
            }

            if(make_pair(r,c)==G && (int)path.size()<bestLen) {
                bestLen=path.size();
                best=path;
            }

            for(int i=0;i<N;i++)
                for(int j=0;j<N;j++)
                    for(int d=0;d<4;d++)
                        pher[i][j][d]*=0.8;

            if(make_pair(r,c)==G)
                for(int i=0;i+1<path.size();i++) {
                    int x=path[i].first, y=path[i].second;
                    int nx=path[i+1].first, ny=path[i+1].second;
                    for(int d=0;d<4;d++)
                        if(x+dr[d]==nx&&y+dc[d]==ny)
                            pher[x][y][d]+=1.0/path.size();
                }
        }
    }

    if(best.empty()) cout<<"No feasible path found";
    else {
        cout << "Optimized Path:\n";
        for(int i = 0; i < best.size(); i++) {
            cout << "(" << best[i].first << ","
            << best[i].second << ") ";
        }

        cout << "\nPath length: " << bestLen;
    }
}

/*
=====================================================================
PROBLEM 52: WAREHOUSE ROBOT PATHFINDING USING ANT COLONY
            OPTIMIZATION (ACO)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- An automated warehouse robot must navigate from a Start cell
  S = (0, 0) to a Goal cell G = (5, 5) on a 6 x 6 warehouse grid.
- In the 2D grid:
    * 0 = FREE cell (robot can move here)
    * 1 = BLOCKED cell / obstacle (shelves, walls—robot cannot enter)
- The robot can move in 4 directions: Up, Down, Left, or Right.
- We use ANT COLONY OPTIMIZATION (ACO) with 50 ants running over
  100 iterations to find the shortest collision-free path.

HOW DOES ACO WORK ON A 2D WAREHOUSE GRID?
1. 3D PHEROMONE ARRAY (pher[N][N][4]):
   - Unlike graph problems that use a 2D matrix pher[u][v], a grid
     robot only has 4 possible moves from any cell (r, c):
     0 = Up (-1, 0), 1 = Down (+1, 0), 2 = Left (0, -1),
     3 = Right (0, +1).
   - So pher[r][c][d] stores the pheromone intensity for taking
     direction d from cell (r, c), all initialized to 1.0.
2. HEURISTIC INFORMATION (Manhattan Distance):
   - From current cell (r, c), if a neighbor cell (nr, nc) is
     inside the grid, free (0), and not yet visited, its
     probability weight is:
         p[d] = pher[r][c][d] / (1 + |nr - G.first| + |nc - G.second|)
   - |nr - G.first| + |nc - G.second| is the MANHATTAN DISTANCE to
     the goal (5, 5).
   - Adding 1 in the denominator prevents division by zero when the
     neighbor IS the goal (distance = 0).
   - Cells closer to the goal have a smaller denominator, so they
     get a HIGHER probability!
3. ANT MOVEMENT & ROULETTE WHEEL SELECTION:
   - Each ant takes up to 36 steps (total cells in a 6 x 6 grid)
     picking valid unvisited moves via Roulette Wheel Selection.
   - If an ant hits a dead end (moves.empty()), it stops early.
4. PHEROMONE EVAPORATION & DEPOSITION:
   - Evaporation: multiplies all pheromones by 0.8 (20% decay).
   - Deposition: ONLY ants that actually reached Goal G = (5, 5)
     deposit (1.0 / path.size()) pheromone along the exact cells
     and directions they took. Shorter paths have smaller
     path.size(), so they deposit MORE pheromone!


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in standard C++ headers (cout, vector, pair, abs, rand,
  RAND_MAX, INT_MAX) and skips writing std::.

SECTION 1: WAREHOUSE GRID & PHEROMONE INITIALIZATION
- const int N = 6, ants = 50, iterations = 100;
  6 x 6 warehouse grid, 50 ants per iteration, 100 iterations.
- int grid[N][N]: 2D warehouse layout (0 = free, 1 = obstacle).
- pair<int, int> S = {0, 0}, G = {5, 5}; start and destination.
- double pher[N][N][4] = {}; initialized to 1 for all cells and
  all 4 directions.
- int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1}; direction
  offsets for Up, Down, Left, Right.
- vector<pair<int, int>> best; and int bestLen = INT_MAX; store
  the shortest feasible path found.

SECTION 2: MAIN ACO LOOP (100 ITERATIONS x 50 ANTS)
- For each iteration (it = 0..99) and each ant (a = 0..49):
    1. START AT S = (0, 0): initializes path = {S}, visited[0][0]
       = true, and current position r = 0, c = 0.
    2. STEP LOOP (up to 36 steps, stopping if Goal G is reached):
       - Checks all 4 directions d = 0..3.
       - If (nr, nc) is within bounds [0, N-1], free (grid == 0),
         and unvisited, adds d to moves, calculates
         p[d] = pher[r][c][d] / (1 + Manhattan distance to G),
         and adds to total.
       - If moves is empty (dead end), breaks out of the loop.
       - Uses Roulette Wheel Selection (random x in [0, total])
         to pick direction "chosen" (defaulting to moves.back() as
         a safe fallback).
       - Updates r, c, marks visited[r][c] = true, and pushes
         {r, c} to path.
    3. UPDATE BEST PATH:
       - If the ant reached Goal G and path.size() < bestLen,
         updates bestLen and best = path.
    4. PHEROMONE EVAPORATION:
       - Multiplies every pher[i][j][d] by 0.8 (20% evaporation).
    5. PHEROMONE DEPOSITION:
       - If the ant reached Goal G, loops along consecutive cells
         in path, finds which direction d moved from (x, y) to
         (nx, ny), and adds 1.0 / path.size() to pher[x][y][d].

SECTION 3: DISPLAY OUTPUT
- If best is empty, prints "No feasible path found".
- Otherwise prints "Optimized Path:" as a sequence of (row, col)
  coordinates, followed by "Path length:" and bestLen.


=====================================================================
PART 3: DRY RUN (tracing the shortest path on the 6 x 6 grid)
=====================================================================

Warehouse Grid (0 = free, 1 = obstacle):
  Row 0: [S]  0   0   1   0   0
  Row 1:  1   1   0   1   0   1
  Row 2:  0   0   0   0   0   0
  Row 3:  0   1   1   1   1   0
  Row 4:  0   0   0   0   0   0
  Row 5:  1   1   0   1   1  [G]

1. From S = (0,0), the robot must move right to (0,2), then down
   through the gap at (1,2) into Row 2 at (2,2).
2. At (2,2), there are two main routes around the Row 3 wall:
   - RIGHT ROUTE (optimal):
     (0,0) -> (0,1) -> (0,2) -> (1,2) -> (2,2) -> (2,3) -> (2,4)
     -> (2,5) -> (3,5) -> (4,5) -> (5,5)
     Length = 11 cells (10 moves = exact Manhattan distance!).
   - LEFT ROUTE (longer):
     (0,0) -> ... -> (2,2) -> (2,1) -> (2,0) -> (3,0) -> (4,0)
     -> (4,1) -> (4,2) -> (4,3) -> (4,4) -> (4,5) -> (5,5)
     Length = 15 cells.
3. Because the 11-cell route has smaller Manhattan distances and
   deposits more pheromone (1/11 > 1/15), ACO converges to the
   11-cell optimal path.

EXPECTED OUTPUT:
  Optimized Path:
  (0,0) (0,1) (0,2) (1,2) (2,2) (2,3) (2,4) (2,5) (3,5) (4,5) (5,5)
  Path length: 11


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented an Ant Colony Optimization
pathfinding system for a warehouse robot navigating a 6 by 6 grid
with obstacles from (0,0) to (5,5). Pheromones are stored in a 3D
array pher[6][6][4] representing the 4 movement directions from
each cell, all initialized to 1. Over 100 iterations, 50 ants
explore collision-free paths using roulette wheel selection, where
each move's probability equals pheromone divided by (1 plus the
Manhattan distance to the goal). Ants that hit dead ends stop
without depositing pheromone, while ants that reach (5,5) deposit
1 divided by path length after 20% global evaporation. Finally,
the program outputs the shortest collision-free path of 11 cells."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(ITER = 100 iterations, ANTS = 50 ants, N = 6 grid dimension)

TIME COMPLEXITY: O(ITER * ANTS * N^2)
- In each iteration, each ant takes at most N^2 steps (36) checking
  4 directions per step (O(N^2)), and evaporates the N x N x 4
  pheromone array (O(N^2)), giving O(N^2) per ant.

SPACE COMPLEXITY: O(N^2)
- Storing the grid[N][N], visited[N][N], pher[N][N][4], and path
  vectors (length <= N^2) takes O(N^2) memory.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. Why is the pheromone array 3-dimensional "pher[N][N][4]" here?
A1. Because from any cell (r, c) on a 2D grid, the robot can move
    in 4 directions (Up, Down, Left, Right). Storing 4 pheromone
    values per cell tracks how good each specific move is.

Q2. Explain the heuristic "1 + abs(nr - G.first) + abs(nc - G.second)".
A2. "abs(nr - G.first) + abs(nc - G.second)" is the Manhattan
    distance from neighbor cell (nr, nc) to the goal (5, 5).
    Dividing pheromone by this distance guides ants toward the
    goal, and adding 1 prevents division by zero when the ant
    reaches the goal (distance = 0).

Q3. How does your program prevent the robot from hitting obstacles
    or walking in circles?
A3. Before adding a direction to "moves", it checks:
    1. Bounds: nr >= 0 && nr < N && nc >= 0 && nc < N
    2. Obstacle-free: grid[nr][nc] == 0
    3. No loops: !visited[nr][nc]

Q4. Why is pheromone deposited ONLY when "make_pair(r, c) == G"?
A4. Because an ant that gets trapped in a dead end did not find a
    valid path to the destination, so it must not reinforce those
    edges with pheromone.

Q5. Why does the step loop run for at most 36 steps?
A5. Since the grid is 6 x 6 (36 total cells) and ants cannot revisit
    cells, any valid simple path can have at most 36 cells.

Q6. What is the time and space complexity of your code?
A6. Time complexity is O(ITER * ANTS * N^2) and space complexity
    is O(N^2).
*/
