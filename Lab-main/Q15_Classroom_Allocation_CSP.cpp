#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;
const int M = 5;

string courses[N] = {
    "AI", "CN", "DBMS", "OS", "ML", "DAA"
};

int students[N] = {40, 50, 30, 60, 45, 35};

int capacity[M] = {40, 60, 50, 70, 45};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    // Check classroom capacity
    if (students[index] > capacity[value])
        return false;

    // Check whether classroom is occupied
    for (int i = 0; i < index; i++)
    {
        if (assignment[i] == value)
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
    cout << "--- Classroom Allocation ---\n";

    for (int i = 0; i < N; i++)
    {
        cout << courses[i]
             << " -> Classroom "
             << assignment[i] + 1
             << " | Students: " << students[i]
             << " | Capacity: "
             << capacity[assignment[i]]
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
    {
        cout << "No valid classroom allocation!\n";

        if (N > M)
            cout << "Insufficient classrooms.\n";
    }

    return 0;
}


/*
=====================================================================
PROBLEM 15: CLASSROOM ALLOCATION SYSTEM USING CSP
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A university has 6 courses (AI, CN, DBMS, OS, ML, DAA) that must
  all be conducted during the SAME time period.
- There are only 5 classrooms available, each with a different
  seating capacity.
- We must allocate classrooms using a CONSTRAINT SATISFACTION
  PROBLEM (CSP) approach while following two rules:
    1. Seating capacity of the classroom must be >= student strength
       of the course.
    2. No classroom can be assigned to more than one course at the
       same time.

WHAT ARE THE 3 PARTS OF THIS CSP? (very important for the viva)
- VARIABLES  : the 6 courses (AI, CN, DBMS, OS, ML, DAA).
- DOMAINS    : the 5 available classrooms (Classroom 1 to 5).
- CONSTRAINTS:
    1. UNARY constraint (on a single variable):
       students[course] <= capacity[classroom]
    2. BINARY / ALL-DIFFERENT constraint (between variables):
       every course must get a DIFFERENT classroom.

THE IMPORTANT CATCH IN THIS PROBLEM (PIGEONHOLE PRINCIPLE):
- There are 6 courses (N = 6) and only 5 classrooms (M = 5), all
  needed at the SAME time.
- By the Pigeonhole Principle, you CANNOT fit 6 courses into 5
  classrooms without putting two courses in the same room!
- Therefore, this CSP is UNSATISFIABLE (has no valid solution).
- Our backtracking algorithm explores all possibilities, proves
  that no valid allocation exists, and clearly reports:
  "No valid classroom allocation! Insufficient classrooms."

WHAT IS BACKTRACKING SEARCH?
- Backtracking assigns one course at a time:
    1. Try assigning a classroom (0 to 4) to the current course.
    2. Check if it satisfies both constraints (isSafe).
    3. If yes, move to the next course.
    4. If no classroom works, go back (BACKTRACK) to the previous
       course, undo its assignment, and try another classroom.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, fill, string) and lets us
  write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 6; number of courses (variables).
- const int M = 5; number of classrooms (domain size).
- string courses[N] = {"AI", "CN", "DBMS", "OS", "ML", "DAA"};
- int students[N]   = {40, 50, 30, 60, 45, 35}; student count for
  each course.
- int capacity[M]   = {40, 60, 50, 70, 45}; seating capacity of
  Classroom 1 to Classroom 5.
- int assignment[N]; stores which classroom (0 to 4) is assigned
  to each course. -1 means "not assigned yet".

SECTION 2: isSafe(int index, int value)
- Checks whether classroom "value" can be safely given to course
  "index":
    1. CAPACITY CHECK: If students[index] > capacity[value], the
       room is too small, so return false.
    2. OCCUPIED CHECK: Loops through all already-assigned courses
       (i = 0 to index - 1). If assignment[i] == value, that room
       is already taken, so return false.
- If both checks pass, return true.

SECTION 3: solve(int index)
- RECURSIVE backtracking function.
- BASE CASE: If index == N (all 6 courses assigned), return true.
- Loops value from 0 to M - 1 (tries Classroom 1 to Classroom 5):
    1. If isSafe(index, value) is true:
         - Assign assignment[index] = value.
         - Recursively call solve(index + 1) for the next course.
         - If that returns true, return true immediately.
         - Otherwise, undo the assignment (assignment[index] = -1).
           This is BACKTRACKING.
- If no classroom works, return false.

SECTION 4: display()
- Prints each course, its assigned classroom (assignment[i] + 1),
  student strength, and classroom capacity (only called if a valid
  solution is found).

SECTION 5: main()
- Sets all entries in assignment[] to -1 using fill().
- Calls solve(0).
- If solve(0) returns true, calls display().
- Otherwise, prints "No valid classroom allocation!", and since
  N > M (6 > 5), also prints "Insufficient classrooms."


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

Courses (students): AI(40), CN(50), DBMS(30), OS(60), ML(45), DAA(35)
Classrooms (cap)  : C1(40), C2(60), C3(50), C4(70), C5(45)

1. AI (40)   -> tries C1 (cap 40) -> Safe!
2. CN (50)   -> C1 taken; tries C2 (cap 60) -> Safe!
3. DBMS (30) -> C1, C2 taken; tries C3 (cap 50) -> Safe!
4. OS (60)   -> C1, C2, C3 taken; tries C4 (cap 70) -> Safe!
5. ML (45)   -> C1..C4 taken; tries C5 (cap 45) -> Safe!
6. DAA (35)  -> ALL 5 classrooms (C1..C5) are already occupied!
                isSafe() returns false for every classroom.
                solve(5) returns false -> BACKTRACKS!

- Backtracking tries every other valid permutation of the first 5
  courses, but every single time it reaches DAA (course 6), all 5
  classrooms are full.
- Finally, solve(0) returns false.

FINAL OUTPUT:
  No valid classroom allocation!
  Insufficient classrooms.

(Note: If we add a 6th classroom with capacity >= 35, or reduce the
number of courses to 5, solve(0) immediately finds a valid
allocation and prints it!)


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have modelled the university classroom allocation
problem as a Constraint Satisfaction Problem using backtracking.
The 6 courses are the variables, the 5 classrooms are the domains,
and there are two constraints: a unary constraint that classroom
capacity must be greater than or equal to student strength, and an
all-different constraint that no classroom can hold two courses at
the same time. The solve function assigns classrooms recursively
using isSafe and backtracks when a dead end is reached. Because
there are 6 courses and only 5 classrooms in the same time slot,
the CSP is unsatisfiable by the Pigeonhole Principle, so the
program correctly detects this and prints 'No valid classroom
allocation! Insufficient classrooms.'"


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = number of courses = 6, M = number of classrooms = 5)

TIME COMPLEXITY: O(M^N) in the worst case (or O(M!) permutations)
- Backtracking tries up to M classrooms for each of the N courses.
  Because no classroom can be reused, at most M! valid assignments
  of the first M courses are explored before proving no solution.

SPACE COMPLEXITY: O(N)
- The assignment[] array and the recursion call stack both take
  O(N) space (proportional to the number of courses).


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What are the variables, domains, and constraints in this CSP?
A1. Variables: the 6 courses (AI, CN, DBMS, OS, ML, DAA).
    Domains: the 5 classrooms (Classroom 1 to 5).
    Constraints: classroom capacity >= student strength, and no
    classroom can be allocated to more than one course at once.

Q2. Why does your program output "No valid classroom allocation!"?
A2. Because the problem statement gives 6 courses and only 5
    classrooms during the same time period. By the Pigeonhole
    Principle, 6 courses cannot be placed into 5 distinct rooms
    simultaneously, so no valid solution exists.

Q3. What is a unary constraint vs a binary constraint in this code?
A3. "students[index] <= capacity[value]" is a unary constraint
    because it depends on only one variable (course).
    "assignment[i] != value" is a binary (or all-different)
    constraint because it compares two variables to ensure they
    don't share a classroom.

Q4. How could we make this problem have a valid solution?
A4. Either by adding at least 1 more classroom (so M >= N), or by
    scheduling the courses across 2 different time slots instead of
    the same time period.

Q5. Why does your code still run solve(0) instead of immediately
    stopping when N > M?
A5. Running solve(0) demonstrates that the CSP backtracking search
    itself correctly explores the search space and detects
    unsatisfiability, and then main() explains the reason
    ("Insufficient classrooms.") to the user.

Q6. What is backtracking in solve()?
A6. When a course cannot be assigned any valid classroom, solve()
    returns false to the previous course, which resets its
    assignment to -1 and tries the next available classroom.

Q7. Why does isSafe() only check i < index for occupied rooms?
A7. Because courses 0 to index - 1 are the only ones assigned so
    far; courses after index are still unassigned (-1).

Q8. What is the time and space complexity of your code?
A8. Worst-case time complexity is O(M^N) (bounded by M! due to
    uniqueness of classrooms), and space complexity is O(N) for the
    assignment array and recursion stack.
*/
