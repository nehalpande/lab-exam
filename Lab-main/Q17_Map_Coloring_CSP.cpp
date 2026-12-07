#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 7;
const int M = 4;

char states[N] = {
    'A', 'B', 'C', 'D', 'E', 'F', 'G'
};

string colors[M] = {
    "Red", "Green", "Blue", "Yellow"
};

// Adjacency matrix
int graph[N][N] = {
    {0, 1, 1, 0, 0, 0, 0},
    {1, 0, 1, 1, 1, 0, 0},
    {1, 1, 0, 0, 1, 0, 0},
    {0, 1, 0, 0, 1, 1, 0},
    {0, 1, 1, 1, 0, 1, 1},
    {0, 0, 0, 1, 1, 0, 1},
    {0, 0, 0, 0, 1, 1, 0}
};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    for (int i = 0; i < index; i++)
    {
        // Adjacent states cannot have same color
        if (graph[index][i] == 1 &&
            assignment[i] == value)
            return false;
    }

    return true;
}

// 3. CSP using backtracking
bool solve(int index)
{
    if (index == N)
        return true;

    for (int value = 0; value < M; value++)
    {
        if (isSafe(index, value))
        {
            assignment[index] = value;

            if (solve(index + 1))
                return true;

            // Backtracking
            assignment[index] = -1;
        }
    }

    return false;
}

// 4. Display result
void display()
{
    cout << "--- Map Coloring ---\n";

    for (int i = 0; i < N; i++)
    {
        cout << "State " << states[i]
             << " -> " << colors[assignment[i]]
             << endl;
    }
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid coloring!\n";

    return 0;
}


/*
=====================================================================
PROBLEM 17: MAP COLORING APPLICATION USING CSP
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A government has a map with 7 neighboring states (A, B, C, D, E,
  F, G).
- We need to color every state using 4 colors: Red, Green, Blue,
  and Yellow.
- The rule: NO TWO ADJACENT (neighboring) states can have the same
  color, so the borders between states stay clearly visible.
- We solve this using a CONSTRAINT SATISFACTION PROBLEM (CSP)
  approach with backtracking.

WHAT ARE THE 3 PARTS OF THIS CSP? (very important for the viva)
- VARIABLES  : the 7 states (A, B, C, D, E, F, G).
- DOMAINS    : the 4 colors (Red, Green, Blue, Yellow).
- CONSTRAINTS: binary inequality constraints—for every pair of
  neighboring states (u, v), Color(u) != Color(v).

HOW IS A MAP REPRESENTED AS A GRAPH?
- Each state is a NODE (vertex).
- If two states share a border, there is an EDGE connecting them.
- This is stored in an undirected ADJACENCY MATRIX graph[N][N],
  where 1 means two states are neighbors and 0 means they are not.

WHAT IS THE FOUR-COLOR THEOREM? (great bonus fact for your viva!)
- In mathematics, the Four-Color Theorem states that ANY flat map
  (planar graph) can be colored using at most 4 colors so that no
  two neighboring regions share the same color.

WHAT IS BACKTRACKING SEARCH?
- Backtracking colors one state at a time:
    1. Pick the current state and try colors from Red to Yellow.
    2. Check if any already-colored neighbor has that same color
       (isSafe).
    3. If safe, assign the color and move to the next state.
    4. If NO color works, go back (BACKTRACK) to the previous state,
       remove its color, and try the next color.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, fill, string) and lets us
  write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 7; number of states (variables).
- const int M = 4; number of colors (domain size).
- char states[N] = {'A', 'B', 'C', 'D', 'E', 'F', 'G'}; names of
  the 7 states.
- string colors[M] = {"Red", "Green", "Blue", "Yellow"}; names of
  the 4 colors (indices 0 to 3).
- int graph[N][N]: a 7 x 7 adjacency matrix where 1 means the two
  states share a border:
    * A borders: B, C
    * B borders: A, C, D, E
    * C borders: A, B, E
    * D borders: B, E, F
    * E borders: B, C, D, F, G  (central state, borders 5 states)
    * F borders: D, E, G
    * G borders: E, F
- int assignment[N]: stores the color index (0 to 3) assigned to
  each state. -1 means "not colored yet".

SECTION 2: isSafe(int index, int value)
- Checks if assigning color "value" to state "index" is allowed.
- Loops through all ALREADY-colored states (i = 0 to index - 1).
- If state "index" and state "i" are neighbors (graph[index][i]
  == 1) AND state "i" already has color "value" (assignment[i] ==
  value), returns false (conflict!).
- Otherwise returns true (safe).

SECTION 3: solve(int index)
- RECURSIVE backtracking function.
- BASE CASE: If index == N (all 7 states are colored), return true.
- Loops value from 0 to M - 1 (tries Red, Green, Blue, Yellow):
    1. If isSafe(index, value) is true:
         - Assign assignment[index] = value.
         - Recursively call solve(index + 1) for the next state.
         - If that returns true, return true immediately!
         - Otherwise, undo the color (assignment[index] = -1).
           This is BACKTRACKING.
- If no color works for this state, return false.

SECTION 4: display()
- Loops through all 7 states and prints each state name along with
  its assigned color from colors[assignment[i]].

SECTION 5: main()
- Uses fill(assignment, assignment + N, -1) to mark all states as
  uncolored.
- Calls solve(0) starting from State A.
- If true, calls display(); otherwise prints "No valid coloring!".


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

Colors: 0 = Red, 1 = Green, 2 = Blue, 3 = Yellow

1. State A (0):
   - No previous states -> assigned Red (0).

2. State B (1) [neighbors so far: A=Red]:
   - Red conflicts with A -> assigned Green (1).

3. State C (2) [neighbors so far: A=Red, B=Green]:
   - Red conflicts with A, Green conflicts with B -> assigned Blue (2).

4. State D (3) [neighbors so far: B=Green]:
   - Red does NOT conflict with B -> assigned Red (0).

5. State E (4) [neighbors so far: B=Green, C=Blue, D=Red]:
   - Red (D), Green (B), Blue (C) all conflict -> assigned Yellow (3).

6. State F (5) [neighbors so far: D=Red, E=Yellow]:
   - Red conflicts with D -> assigned Green (1).

7. State G (6) [neighbors so far: E=Yellow, F=Green]:
   - Red does NOT conflict with E or F -> assigned Red (0).

8. index == 7 == N -> Returns true!

FINAL OUTPUT:
  --- Map Coloring ---
  State A -> Red
  State B -> Green
  State C -> Blue
  State D -> Red
  State E -> Yellow
  State F -> Green
  State G -> Red


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have solved the map coloring problem as a
Constraint Satisfaction Problem using backtracking. The 7 states
are the variables, the 4 colors—Red, Green, Blue, and Yellow—are
the domains, and the adjacency matrix represents the binary
constraints that no two neighboring states can share the same
color. The solve function colors one state at a time, uses isSafe
to check against already-colored neighbors, and backtracks by
resetting the color to -1 if a dead end is reached. The program
successfully finds a valid 4-coloring for all 7 states with no
adjacent states sharing a color."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = number of states = 7, M = number of colors = 4)

TIME COMPLEXITY: O(M^N) in the worst case
- Each of the N states can try up to M colors in the backtracking
  search tree. (In practice, isSafe() prunes invalid branches early,
  so it finishes very quickly.)

SPACE COMPLEXITY: O(N^2)
- The adjacency matrix graph[N][N] takes O(N^2) space, while the
  assignment[] array and recursion call stack take O(N) space.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What are the variables, domains, and constraints in this CSP?
A1. Variables: the 7 states (A to G).
    Domains: the 4 colors (Red, Green, Blue, Yellow).
    Constraints: no two adjacent states (graph[i][j] == 1) can have
    the same color.

Q2. What is the Chromatic Number of a graph?
A2. The minimum number of colors needed to color a graph so that no
    two adjacent nodes have the same color.

Q3. What is the Four-Color Theorem?
A3. It states that any planar map (a flat map without crossing
    edges) can always be colored using at most 4 colors such that
    no two neighboring regions have the same color.

Q4. Why does isSafe() only check i from 0 to index - 1?
A4. Because states 0 to index - 1 are the only ones that have been
    colored so far; states after index are still unassigned (-1).

Q5. What happens if we change M to 3 (only 3 colors)?
A5. In this map, State E is connected to B, C, and D, and B-C-E
    form a triangle. If a valid 3-coloring exists, backtracking
    will find it; if not, solve(0) returns false and prints
    "No valid coloring!".

Q6. How does backtracking work in solve()?
A6. If a state has no safe color left, solve() returns false to the
    previous state, which resets assignment[index] = -1 and tries
    the next color in its domain.

Q7. How can map coloring CSP be made faster for very large maps?
A7. By using heuristics like MRV (Minimum Remaining Values—color
    the state with the fewest legal colors left first), Degree
    Heuristic (color the state with the most neighbors first, like
    State E), and Forward Checking.

Q8. What are real-life applications of Graph/Map Coloring?
A8. Exam timetable scheduling (Problem 14), assigning radio
    frequencies to cell towers without interference, and compiler
    register allocation.

Q9. What is the time and space complexity of your code?
A9. Worst-case time complexity is O(M^N) and space complexity is
    O(N^2) for the adjacency matrix (plus O(N) for the assignment
    array and recursion stack).
*/
