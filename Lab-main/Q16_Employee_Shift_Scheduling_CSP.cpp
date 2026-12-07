#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;
const int M = 3;

string employees[N] = {
    "E1", "E2", "E3", "E4", "E5", "E6"
};

string shifts[M] = {
    "Morning", "Afternoon", "Night"
};

// 1 means employee is available
int available[N][M] = {
    {1, 1, 0},
    {1, 0, 1},
    {0, 1, 1},
    {1, 1, 0},
    {0, 1, 1},
    {1, 0, 1}
};

int minimumStaff[M] = {2, 2, 2};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    // Check employee availability
    if (available[index][value] == 0)
        return false;

    return true;
}

// Check minimum staffing requirement
bool checkStaff()
{
    int count[M] = {0};

    for (int i = 0; i < N; i++)
        count[assignment[i]]++;

    for (int i = 0; i < M; i++)
    {
        if (count[i] < minimumStaff[i])
            return false;
    }

    return true;
}

// 3. CSP using backtracking
bool solve(int index)
{
    if (index == N)
        return checkStaff();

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
    cout << "--- Employee Shift Schedule ---\n";

    int count[M] = {0};

    for (int i = 0; i < N; i++)
    {
        cout << employees[i] << " -> "
             << shifts[assignment[i]] << endl;

        count[assignment[i]]++;
    }

    cout << "\n--- Shift Staffing ---\n";

    for (int i = 0; i < M; i++)
    {
        cout << shifts[i] << ": "
             << count[i] << " employees\n";
    }
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid schedule!\n";

    return 0;
}



/*
=====================================================================
PROBLEM 16: HOSPITAL EMPLOYEE SHIFT SCHEDULING USING CSP
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A hospital has 6 employees (E1 to E6) and 3 shifts for a day:
  Morning, Afternoon, and Night.
- Every employee is only available for certain shifts (for example,
  E1 can work Morning or Afternoon, but NOT Night).
- Also, EVERY shift needs at least 2 employees (minimum staffing
  requirement).
- We need to assign 1 shift to each employee using a CONSTRAINT
  SATISFACTION PROBLEM (CSP) approach so that all rules are met.

WHAT ARE THE 3 PARTS OF THIS CSP? (very important for the viva)
- VARIABLES  : the 6 employees (E1, E2, E3, E4, E5, E6).
- DOMAINS    : the 3 shifts (Morning, Afternoon, Night).
- CONSTRAINTS:
    1. UNARY constraint (checked immediately in isSafe):
       an employee can only be assigned to a shift where they are
       available (available[employee][shift] == 1).
    2. GLOBAL constraint (checked at the end in checkStaff):
       every shift must have at least minimumStaff[shift] employees
       (here, at least 2 employees in each shift).

WHAT IS BACKTRACKING SEARCH?
- Backtracking assigns one employee at a time:
    1. Try assigning a shift (Morning, Afternoon, or Night) to the
       current employee.
    2. Check if the employee is available for that shift (isSafe).
    3. If yes, move to the next employee.
    4. Once ALL 6 employees are assigned, call checkStaff() to check
       if every shift has at least 2 employees.
    5. If checkStaff() fails, go back (BACKTRACK), undo the last
       employee's shift, and try a different shift until a valid
       schedule is found.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, fill, string) and lets us
  write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 6; number of employees (variables).
- const int M = 3; number of shifts (domain size).
- string employees[N] = {"E1", "E2", "E3", "E4", "E5", "E6"};
- string shifts[M]    = {"Morning", "Afternoon", "Night"};
- int available[N][M]: a 6 x 3 table where 1 means the employee is
  available for that shift, and 0 means NOT available:
    * E1: Morning, Afternoon
    * E2: Morning, Night
    * E3: Afternoon, Night
    * E4: Morning, Afternoon
    * E5: Afternoon, Night
    * E6: Morning, Night
- int minimumStaff[M] = {2, 2, 2}; each shift requires at least 2
  employees.
- int assignment[N]; stores which shift (0, 1, or 2) is assigned to
  each employee. -1 means "not assigned yet".

SECTION 2: isSafe() AND checkStaff()
- isSafe(int index, int value):
    * Checks the availability constraint for one employee.
    * If available[index][value] == 0, returns false; otherwise true.
- checkStaff():
    * Creates an array count[M] = {0} to count how many employees
      were assigned to each shift.
    * Loops through all N employees and increments
      count[assignment[i]].
    * Loops through all M shifts; if any shift has fewer employees
      than minimumStaff[i], returns false. Otherwise returns true.

SECTION 3: solve(int index)
- RECURSIVE backtracking function.
- BASE CASE: If index == N (all 6 employees have been assigned a
  shift), it calls checkStaff() and returns true only if minimum
  staffing is satisfied.
- Loops value from 0 to M - 1 (tries Morning, Afternoon, Night):
    1. If isSafe(index, value) is true:
         - Assign assignment[index] = value.
         - Recursively call solve(index + 1) for the next employee.
         - If that returns true, return true immediately!
         - Otherwise, undo the assignment (assignment[index] = -1).
           This is BACKTRACKING.
- If no shift works, return false.

SECTION 4: display()
- Prints each employee and their assigned shift.
- Counts how many employees are in each shift and prints the
  "Shift Staffing" summary at the bottom.

SECTION 5: main()
- Uses fill(assignment, assignment + N, -1) to mark all employees
  as unassigned.
- Calls solve(0). If true, calls display(); otherwise prints
  "No valid schedule!".


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

1. E1 -> tries Morning (available) -> assigned Morning.
2. E2 -> tries Morning (available) -> assigned Morning.
3. E3 -> Morning not available; tries Afternoon -> assigned Afternoon.
4. E4 -> tries Morning first -> leads to 3 in Morning, so later
         checkStaff() fails (not enough left for Afternoon & Night).
         BACKTRACKS!
   E4 -> tries Afternoon (available) -> assigned Afternoon.
5. E5 -> tries Afternoon first -> leads to 3 in Afternoon, so
         checkStaff() fails. BACKTRACKS!
   E5 -> tries Night (available) -> assigned Night.
6. E6 -> tries Morning first -> leads to 3 in Morning and only 1 in
         Night, so checkStaff() fails. BACKTRACKS!
   E6 -> tries Night (available) -> assigned Night.
7. index == 6 == N -> checkStaff() counts:
   Morning = 2, Afternoon = 2, Night = 2 -> All >= 2 -> TRUE!

FINAL OUTPUT:
  --- Employee Shift Schedule ---
  E1 -> Morning
  E2 -> Morning
  E3 -> Afternoon
  E4 -> Afternoon
  E5 -> Night
  E6 -> Night

  --- Shift Staffing ---
  Morning: 2 employees
  Afternoon: 2 employees
  Night: 2 employees


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have developed a hospital employee shift
scheduling system as a Constraint Satisfaction Problem using
backtracking. The 6 employees are the variables, and the 3 shifts
—Morning, Afternoon, and Night—are the domains. There are two
constraints: a unary availability constraint checked immediately in
isSafe so employees only get shifts they are available for, and a
global minimum staffing constraint checked in checkStaff once all
employees are assigned. If a complete assignment does not meet the
minimum of 2 employees per shift, the algorithm backtracks and
tries another shift. The program produces a valid schedule with E1
and E2 in Morning, E3 and E4 in Afternoon, and E5 and E6 in Night."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = number of employees = 6, M = number of shifts = 3)

TIME COMPLEXITY: O(M^N * (N + M)) in the worst case
- Each of the N employees can be assigned up to M shifts (M^N
  combinations), and at each leaf node checkStaff() takes O(N + M)
  time to count and verify shift staffing.

SPACE COMPLEXITY: O(N * M)
- The available[N][M] matrix takes O(N * M) space, while the
  assignment[] array and recursion call stack take O(N) space.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What are the variables, domains, and constraints in this CSP?
A1. Variables: the 6 employees (E1 to E6).
    Domains: the 3 shifts (Morning, Afternoon, Night).
    Constraints: each employee can only work an available shift,
    and each shift must have at least 2 employees.

Q2. What is the difference between isSafe() and checkStaff() in
    your code?
A2. isSafe() checks the local (unary) availability constraint for
    one employee BEFORE assigning a shift. checkStaff() checks the
    global minimum staffing constraint AFTER all 6 employees have
    been assigned.

Q3. Why can't we check minimumStaff inside isSafe()?
A3. Because minimum staffing requires knowing the final count of
    employees in each shift. When we are only partway through
    assigning employees (say at E2), shifts naturally have fewer
    than 2 employees yet.

Q4. How could you make this backtracking search even faster?
A4. By adding pruning (forward checking): if the number of
    remaining unassigned employees is less than the total staff
    still needed to reach minimumStaff across all shifts, we can
    backtrack immediately without reaching index == N.

Q5. What happens if minimumStaff is changed to {3, 2, 2}?
A5. The total required staff would be 3 + 2 + 2 = 7, which is more
    than the 6 available employees. checkStaff() would always
    return false, and the program would print "No valid schedule!".

Q6. What is backtracking in solve()?
A6. When a branch fails to satisfy checkStaff() (or no shift is
    available), solve() returns false, resets assignment[index] to
    -1, and tries the next available shift for that employee.

Q7. Can an employee be assigned to two shifts on the same day in
    your program?
A7. No. Each employee has a single entry in assignment[N], so every
    employee is assigned to exactly one shift.

Q8. What is the time and space complexity of your code?
A8. Worst-case time complexity is O(M^N * (N + M)), and space
    complexity is O(N * M) for the availability matrix plus O(N)
    for the assignment array and recursion stack.
*/
