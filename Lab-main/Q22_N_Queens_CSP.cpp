#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 4;
const int M = N;

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    for (int i = 0; i < index; i++)
    {
        // Check same column
        if (assignment[i] == value)
            return false;

        // Check same diagonal
        if (abs(i - index) ==
            abs(assignment[i] - value))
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

            assignment[index] = -1;
        }
    }

    return false;
}

// 4. Display result
void display()
{
    cout << "--- N-Queens Solution ---\n";

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (assignment[i] == j)
                cout << "Q ";
            else
                cout << ". ";
        }

        cout << endl;
    }
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid solution!\n";

    return 0;
}       



/*
=====================================================================
PROBLEM 22: N-QUEENS PROBLEM USING CSP
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- We have an N x N chessboard (here, 4 x 4) and N queens (4 queens).
- In chess, a queen can attack any other piece in the SAME ROW,
  SAME COLUMN, or SAME DIAGONAL.
- The goal is to place all N queens on the board so that NO two
  queens can attack each other.
- We solve this using a CONSTRAINT SATISFACTION PROBLEM (CSP)
  approach with backtracking.

WHAT ARE THE 3 PARTS OF THIS CSP? (very important for the viva)
- VARIABLES  : the N rows of the chessboard (Row 0 to Row N-1).
               Since we assign exactly one queen per row, the "same
               row" constraint is automatically satisfied!
- DOMAINS    : the N columns (Column 0 to Column N-1) where a queen
               can be placed in that row.
- CONSTRAINTS: binary constraints between any two rows i and j:
    1. NO SAME COLUMN   : assignment[i] != assignment[j]
    2. NO SAME DIAGONAL : abs(i - j) != abs(assignment[i] - assignment[j])

HOW DOES THE DIAGONAL FORMULA WORK?
- Two cells (r1, c1) and (r2, c2) are on the same diagonal if the
  vertical distance between them equals the horizontal distance:
      abs(r1 - r2) == abs(c1 - c2)
- Example: (0, 1) and (2, 3) -> abs(0 - 2) = 2 and abs(1 - 3) = 2.
  Since 2 == 2, they are on the same diagonal and can attack!
- This single formula checks BOTH left diagonals and right diagonals
  at the same time.

WHAT IS BACKTRACKING SEARCH?
- Backtracking places queens one row at a time (from Row 0 to Row 3):
    1. Try placing a queen in Column 0, 1, 2, or 3 of the current row.
    2. Check if it is safe from all queens placed in earlier rows
       (isSafe).
    3. If safe, move on to the next row.
    4. If NO column is safe in the current row, go back (BACKTRACK)
       to the previous row, remove its queen, and try the next column.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, abs, fill) and lets us
  write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 4; board size is 4 x 4 (4 queens, 4 rows).
- const int M = N; domain size is 4 columns (0 to 3).
- int assignment[N]; stores the column number of the queen in each
  row. Example: assignment[0] = 1 means Row 0 has a queen in Col 1.
  -1 means "no queen placed in this row yet".
  (Notice we only need a 1D array, not a 2D board!)

SECTION 2: isSafe(int index, int value)
- Checks if placing a queen at row "index" and column "value" is safe.
- Loops through all earlier rows (i = 0 to index - 1):
    1. SAME COLUMN CHECK: if assignment[i] == value, another queen
       is already in this column -> return false.
    2. SAME DIAGONAL CHECK: if abs(i - index) ==
       abs(assignment[i] - value), another queen is on the same
       diagonal -> return false.
- If no conflict is found with any previous queen, returns true.

SECTION 3: solve(int index)
- RECURSIVE backtracking function.
- BASE CASE: If index == N (all 4 queens have been placed safely),
  return true!
- Loops value from 0 to M - 1 (tries each column 0 to 3):
    1. If isSafe(index, value) is true:
         - Place the queen: assignment[index] = value.
         - Recursively call solve(index + 1) for the next row.
         - If that returns true, return true immediately!
         - Otherwise, remove the queen (assignment[index] = -1).
           This is the BACKTRACKING step.
- If no column works in this row, return false.

SECTION 4: display()
- Uses two nested loops (i for rows, j for columns) to print the
  4 x 4 board.
- If assignment[i] == j, prints "Q " (queen); otherwise prints ". "
  (empty square).

SECTION 5: main()
- Uses fill(assignment, assignment + N, -1) to clear all rows.
- Calls solve(0) starting from Row 0.
- If true, calls display(); otherwise prints "No valid solution!".


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

1. Row 0 -> tries Col 0 -> Safe! (assignment[0] = 0)
2. Row 1 -> Col 0 (same col), Col 1 (diagonal) fail.
            Tries Col 2 -> Safe! (assignment[1] = 2)
3. Row 2 -> ALL 4 columns are attacked by (0,0) or (1,2)!
            Returns false -> BACKTRACKS to Row 1!
4. Row 1 -> tries Col 3 -> Safe! (assignment[1] = 3)
5. Row 2 -> tries Col 1 -> Safe! (assignment[2] = 1)
6. Row 3 -> ALL 4 columns are attacked!
            Returns false -> BACKTRACKS all the way to Row 0!
7. Row 0 -> tries Col 1 -> Safe! (assignment[0] = 1)
8. Row 1 -> tries Col 3 -> Safe! (assignment[1] = 3)
9. Row 2 -> tries Col 0 -> Safe! (assignment[2] = 0)
10. Row 3 -> tries Col 2 -> Safe! (assignment[3] = 2)
11. index == 4 == N -> Returns true!

FINAL OUTPUT:
  --- N-Queens Solution ---
  . Q . .
  . . . Q
  Q . . .
  . . Q .


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented the N-Queens problem as a
Constraint Satisfaction Problem using backtracking. Each of the N
rows is a variable, and the N columns form the domain, stored in a
1D assignment array—this automatically prevents two queens from
being in the same row. The solve function places one queen per row
and uses isSafe to check that no earlier queen is in the same column
or on the same diagonal using the absolute difference formula. If a
row has no safe column, the algorithm backtracks by resetting the
previous row to -1 and trying the next column. For N = 4, it finds
the valid placement at columns 1, 3, 0, and 2."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = number of queens / board size = 4)

TIME COMPLEXITY: O(N!) in the worst case
- In the first row there are N choices, then at most N-1 safe
  columns in the next, and so on. Backtracking prunes invalid
  diagonals early, so it is much faster than N^N in practice.

SPACE COMPLEXITY: O(N)
- We use a 1D assignment[N] array instead of a 2D board, and the
  recursion call stack goes at most N levels deep, giving O(N) space.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What are the variables, domains, and constraints in N-Queens
    as a CSP?
A1. Variables: the N rows (one queen per row).
    Domains: the N columns (0 to N-1).
    Constraints: no two queens in the same column and no two queens
    on the same diagonal.

Q2. Why did you use a 1D array assignment[N] instead of a 2D board?
A2. Because every row can have only one queen. Storing the column
    index for each row in a 1D array saves memory (O(N) instead of
    O(N^2)) and automatically guarantees the "no same row" rule.

Q3. Explain how "abs(i - index) == abs(assignment[i] - value)"
    checks diagonals.
A3. Two squares lie on the same diagonal if and only if the
    difference between their row numbers equals the difference
    between their column numbers. Using abs() handles both left and
    right diagonals in one line.

Q4. For which values of N does N-Queens have NO solution?
A4. N = 2 and N = 3 have no valid solution. For N = 1 and all
    N >= 4, at least one valid solution always exists.

Q5. How many solutions exist for N = 4 and N = 8?
A5. For N = 4, there are 2 distinct solutions (my program stops and
    prints the first one). For N = 8, there are 92 solutions.

Q6. Why does isSafe() only check rows 0 to index - 1?
A6. Because queens are placed row by row from top to bottom. Rows
    below "index" do not have any queens yet.

Q7. What happens if we want to print ALL solutions instead of just
    one?
A7. In solve(), when index == N, we call display() and return false
    (or don't stop the loop) so backtracking keeps searching for all
    remaining valid placements.

Q8. What is the time and space complexity of your code?
A8. Worst-case time complexity is O(N!), and space complexity is
    O(N) for the 1D assignment array and recursion stack.
*/
