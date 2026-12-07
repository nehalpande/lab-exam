#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 5;
const int M = 12;

string subjects[N] = {
    "AI", "CN", "DBMS", "OS", "ML"
};

// 1 means subjects have common students
int conflict[N][N] = {
    {0, 1, 1, 0, 1},
    {1, 0, 0, 1, 0},
    {1, 0, 0, 1, 1},
    {0, 1, 1, 0, 0},
    {1, 0, 1, 0, 0}
};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    for (int i = 0; i < index; i++)
    {
        if (conflict[index][i] == 1 &&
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
    cout << "--- Examination Timetable ---\n";

    for (int i = 0; i < N; i++)
    {
        int day = assignment[i] / 4 + 1;
        int slot = assignment[i] % 4 + 1;

        cout << subjects[i]
             << " -> Day " << day
             << ", Slot " << slot << endl;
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
PROBLEM 14: EXAMINATION TIMETABLE SCHEDULING USING CSP
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A university has 5 subjects to schedule for exams: AI, CN, DBMS,
  OS, and ML.
- There are 3 days with 4 time slots per day, which gives a total
  of 3 x 4 = 12 available time slots.
- Some students are enrolled in more than one subject, so those
  conflicting subjects CANNOT be scheduled in the same time slot.
- We need to assign a valid (Day, Slot) to every subject using a
  CONSTRAINT SATISFACTION PROBLEM (CSP) approach.

WHAT IS A CSP (CONSTRAINT SATISFACTION PROBLEM)?
- A CSP is a problem defined by 3 main parts (very important for
  your viva):
    1. VARIABLES  : the things we need to assign values to.
                    Here, the 5 subjects (AI, CN, DBMS, OS, ML).
    2. DOMAINS    : the possible values each variable can take.
                    Here, the 12 time slots (numbered 0 to 11).
    3. CONSTRAINTS: rules that restrict which values can be assigned.
                    Here, two subjects with common students cannot
                    get the same time slot.

HOW IS THIS PROBLEM SIMILAR TO GRAPH COLORING?
- Think of each subject as a NODE in a graph, and a conflict
  between two subjects as an EDGE connecting them.
- Each of the 12 time slots is like a "color".
- Assigning time slots so no two conflicting subjects share a slot
  is the exact same idea as Graph Coloring!

WHAT IS BACKTRACKING SEARCH?
- Backtracking is a systematic trial-and-error method for solving
  CSPs:
    1. Pick one subject at a time.
    2. Try assigning a time slot from 0 to 11.
    3. Check if it breaks any constraint (isSafe).
    4. If it is safe, move on to the next subject.
    5. If NO time slot works for a subject, go back (BACKTRACK) to
       the previous subject, undo its slot, and try a different slot.
- Simple way to say it: "Assign one subject at a time, check for
  conflicts, and if we hit a dead end, step back and try another
  slot."


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, fill, string) and lets us
  write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 5; number of subjects (variables).
- const int M = 12; total time slots (3 days x 4 slots = 12).
- string subjects[N] = {"AI", "CN", "DBMS", "OS", "ML"}; stores the
  subject names for indices 0 to 4.
- int conflict[N][N]: a 5 x 5 matrix where 1 means the two subjects
  share common students (cannot be at the same time), and 0 means
  no conflict:
    * AI (0)   conflicts with: CN, DBMS, ML
    * CN (1)   conflicts with: AI, OS
    * DBMS (2) conflicts with: AI, OS, ML
    * OS (3)   conflicts with: CN, DBMS
    * ML (4)   conflicts with: AI, DBMS
- int assignment[N]: stores the assigned slot number (0 to 11) for
  each subject. -1 means "not assigned yet".

SECTION 2: isSafe(int index, int value)
- Checks if assigning time slot "value" to subject "index" is valid.
- Loops through all ALREADY assigned subjects (i = 0 to index - 1).
- If subject "index" conflicts with subject "i" (conflict[index][i]
  == 1) AND subject "i" already has the same slot (assignment[i] ==
  value), it returns false (not safe).
- If no conflict is found, it returns true (safe).

SECTION 3: solve(int index)
- This is the RECURSIVE backtracking function.
- BASE CASE: If index == N (all 5 subjects have been assigned),
  return true (solution found!).
- Loop value from 0 to M - 1 (try each of the 12 time slots):
    1. If isSafe(index, value) is true:
         - Assign assignment[index] = value.
         - Recursively call solve(index + 1) for the next subject.
         - If that returns true, return true immediately!
         - Otherwise, UNDO the assignment (assignment[index] = -1).
           This is the BACKTRACKING step.
- If no slot from 0 to 11 works, return false to tell the previous
  call to try another slot.

SECTION 4: display()
- Prints the final timetable.
- Converts the single slot number (0 to 11) into Day (1 to 3) and
  Slot (1 to 4) using simple math:
    * day  = assignment[i] / 4 + 1
    * slot = assignment[i] % 4 + 1
  Example: value 0 -> Day 1, Slot 1; value 5 -> Day 2, Slot 2.

SECTION 5: main()
- Uses fill(assignment, assignment + N, -1) to mark all subjects as
  unassigned.
- Calls solve(0) starting from the first subject (AI).
- If solve(0) returns true, calls display(); otherwise prints
  "No valid solution!".


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

1. Subject 0 (AI):
   - Tries slot 0 (Day 1, Slot 1). No previous subjects -> Safe!
   - assignment[AI] = 0.

2. Subject 1 (CN) [conflicts with AI]:
   - Tries slot 0 -> conflicts with AI! Skip.
   - Tries slot 1 (Day 1, Slot 2) -> Safe!
   - assignment[CN] = 1.

3. Subject 2 (DBMS) [conflicts with AI]:
   - Tries slot 0 -> conflicts with AI! Skip.
   - Tries slot 1 (Day 1, Slot 2) -> CN is in slot 1, and DBMS does
     NOT conflict with CN -> Safe!
   - assignment[DBMS] = 1.

4. Subject 3 (OS) [conflicts with CN, DBMS]:
   - Tries slot 0 (Day 1, Slot 1) -> AI is in slot 0, and OS does
     NOT conflict with AI -> Safe!
   - assignment[OS] = 0.

5. Subject 4 (ML) [conflicts with AI, DBMS]:
   - Tries slot 0 -> conflicts with AI! Skip.
   - Tries slot 1 -> conflicts with DBMS! Skip.
   - Tries slot 2 (Day 1, Slot 3) -> Safe!
   - assignment[ML] = 2.

6. index == 5 == N -> Returns true!

FINAL OUTPUT:
  --- Examination Timetable ---
  AI -> Day 1, Slot 1
  CN -> Day 1, Slot 2
  DBMS -> Day 1, Slot 2
  OS -> Day 1, Slot 1
  ML -> Day 1, Slot 3

Notice that all 5 exams fit into just 3 slots with zero student
conflicts!


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have solved the university examination timetable
problem as a Constraint Satisfaction Problem using backtracking.
The 5 subjects are the variables, the 12 time slots across 3 days
are the domains, and the conflict matrix represents the binary
constraints where subjects sharing common students cannot be
scheduled in the same slot. The solve function assigns one subject
at a time, checks validity using isSafe, and backtracks by resetting
the assignment to -1 if a dead end is reached. Finally, the display
function converts each slot number from 0 to 11 into a Day and Slot
using division and modulo by 4, producing a completely conflict-free
timetable."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = number of subjects = 5, M = number of time slots = 12)

TIME COMPLEXITY: O(M^N) in the worst case
- Each of the N subjects can try up to M time slots in the search
  tree. (In practice, backtracking prunes invalid branches early,
  so it finishes almost instantly.)

SPACE COMPLEXITY: O(N^2)
- The conflict[N][N] matrix takes O(N^2) space, while the
  assignment[] array and the recursion call stack take O(N) space.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is a Constraint Satisfaction Problem (CSP)?
A1. A problem defined by a set of variables, a domain of possible
    values for each variable, and a set of constraints that the
    assigned values must satisfy.

Q2. What are the variables, domains, and constraints in your
    program?
A2. Variables: the 5 subjects (AI, CN, DBMS, OS, ML).
    Domains: the 12 time slots (3 days x 4 slots per day).
    Constraints: subjects with common students (conflict[i][j] == 1)
    cannot be assigned the same time slot.

Q3. How does backtracking work in your solve() function?
A3. It assigns a safe slot to the current subject and recursively
    solves the next subject. If no valid slot works for a later
    subject, it returns false, resets assignment[index] = -1, and
    tries the next slot for the current subject.

Q4. Why does isSafe() only loop from i = 0 to index - 1?
A4. Because subjects from 0 to index - 1 are the only ones that
    have been assigned a slot so far. Subjects after index are
    still unassigned (-1).

Q5. How do you convert a single slot number (0 to 11) into Day and
    Slot?
A5. Since there are 4 slots per day, day = value / 4 + 1 and
    slot = value % 4 + 1. We add 1 so days print as 1 to 3 and
    slots print as 1 to 4 instead of starting from 0.

Q6. Why is the conflict matrix symmetric?
A6. Because if subject A shares students with subject B, then
    subject B also shares students with subject A, so
    conflict[A][B] == conflict[B][A].

Q7. Why did CN and DBMS get the exact same Day 1, Slot 2? Is that
    an error?
A7. No, it is valid! In the conflict matrix, conflict[CN][DBMS] is
    0, meaning they have no common students, so they can safely be
    held at the same time.

Q8. What happens if M is too small (for example, M = 2 slots)?
A8. AI, DBMS, and ML all conflict with each other (a triangle of 3
    subjects), so they need at least 3 different slots. With M = 2,
    solve(0) will backtrack completely, return false, and print
    "No valid solution!".

Q9. How can CSP backtracking be made faster for larger problems?
A9. By using heuristics like MRV (Minimum Remaining Values—pick the
    most constrained variable first), Forward Checking, or Arc
    Consistency (AC-3) to prune invalid values early.

Q10. What is the time and space complexity of your code?
A10. Worst-case time complexity is O(M^N) and space complexity is
     O(N^2) for the conflict matrix (plus O(N) for the recursion
     stack and assignment array).
*/
