#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 3;
const int S = 6;

string projects[N] = {
    "AI Project", "Web Project", "Data Project"
};

string students[S] = {
    "S1", "S2", "S3", "S4", "S5", "S6"
};

// Student skills
set<string> skills[S] = {
    {"Python"},
    {"ML"},
    {"HTML"},
    {"CSS"},
    {"Python"},
    {"SQL"}
};

// Project requirements
set<string> required[N] = {
    {"Python", "ML"},
    {"HTML", "CSS"},
    {"Python", "SQL"}
};

vector<pair<int, int>> groups;
int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    int a = groups[value].first;
    int b = groups[value].second;

    // Combine skills of both students
    set<string> combined = skills[a];

    combined.insert(skills[b].begin(),
                    skills[b].end());

    // Check required skills
    for (string skill : required[index])
    {
        if (!combined.count(skill))
            return false;
    }

    // Check whether students are already assigned
    for (int i = 0; i < index; i++)
    {
        int x = groups[assignment[i]].first;
        int y = groups[assignment[i]].second;

        if (a == x || a == y ||
            b == x || b == y)
            return false;
    }

    return true;
}

// 3. CSP using backtracking
bool solve(int index)
{
    if (index == N)
        return true;

    for (int value = 0; value < groups.size(); value++)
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
    cout << "--- Project Allocation ---\n";

    for (int i = 0; i < N; i++)
    {
        int a = groups[assignment[i]].first;
        int b = groups[assignment[i]].second;

        cout << projects[i] << " -> "
             << students[a] << ", "
             << students[b] << endl;
    }
}

// 5. Main function
int main()
{
    // Generate all possible student pairs
    for (int i = 0; i < S; i++)
    {
        for (int j = i + 1; j < S; j++)
            groups.push_back({i, j});
    }

    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid allocation!\n";

    return 0;
}


/*
=====================================================================
PROBLEM 21: STUDENT PROJECT GROUP ALLOCATION SYSTEM USING CSP
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A university has 3 projects (AI Project, Web Project, Data Project)
  and 6 students (S1 to S6).
- Each student has specific skills (e.g., S1 knows Python, S2 knows
  ML), and each project requires a set of skills (e.g., AI Project
  needs Python and ML).
- We need to form student pairs (groups of 2) and assign one group
  to each project using a CONSTRAINT SATISFACTION PROBLEM (CSP)
  approach while following 2 rules:
    1. SKILL REQUIREMENT : the combined skills of the two students
       in a group must cover ALL skills required by that project.
    2. NO DUPLICATE STUDENT: a student can participate in ONLY ONE
       project (no student can be in two groups).

WHAT ARE THE 3 PARTS OF THIS CSP? (very important for the viva)
- VARIABLES  : the 3 projects (AI Project, Web Project, Data Project).
- DOMAINS    : all possible student pairs (groups of 2) formed from
               the 6 students. With 6 students, there are
               (6 x 5) / 2 = 15 possible pairs.
- CONSTRAINTS:
    * UNARY constraint  : the group's combined skills must include
                          all required skills of that project.
    * BINARY constraint : two different projects cannot share any
                          student (disjoint groups).

WHAT IS BACKTRACKING SEARCH?
- Backtracking assigns one project at a time:
    1. Try assigning a student pair from the groups list to the
       current project.
    2. Check if the pair has the required skills and neither student
       is already assigned to an earlier project (isSafe).
    3. If safe, move to the next project.
    4. If no pair works, go back (BACKTRACK) to the previous project,
       undo its assignment, and try another pair.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, set, pair, fill,
  string) and lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 3; number of projects (variables).
- const int S = 6; number of students.
- string projects[N] : names of the 3 projects.
- string students[S] : names "S1" to "S6".
- set<string> skills[S]: each student's skill set:
    S1: {Python}, S2: {ML}, S3: {HTML},
    S4: {CSS},    S5: {Python}, S6: {SQL}
- set<string> required[N]: required skills for each project:
    AI Project  : {Python, ML}
    Web Project : {HTML, CSS}
    Data Project: {Python, SQL}
- vector<pair<int, int>> groups: stores all 15 possible pairs of
  students (filled in main()).
- int assignment[N]: stores the index of the chosen pair in groups
  for each project. -1 means "not assigned yet".

SECTION 2: isSafe(int index, int value)
- Checks if student pair groups[value] (students a and b) can be
  safely assigned to project "index":
    1. COMBINE SKILLS: copies skills[a] into a set called "combined"
       and inserts all of skills[b] into it (set union).
    2. SKILL CHECK: loops through every skill in required[index].
       If combined.count(skill) is 0 (missing skill), returns false.
    3. OVERLAP CHECK: loops through all ALREADY-assigned projects
       (i = 0 to index - 1), gets their assigned students (x and y),
       and checks if a or b matches x or y. If any student is
       already used, returns false.
- If both checks pass, returns true.

SECTION 3: solve(int index)
- RECURSIVE backtracking function.
- BASE CASE: If index == N (all 3 projects assigned), return true.
- Loops value from 0 to groups.size() - 1 (tries all 15 pairs):
    1. If isSafe(index, value) is true:
         - Assign assignment[index] = value.
         - Recursively call solve(index + 1) for the next project.
         - If that returns true, return true immediately!
         - Otherwise, undo the assignment (assignment[index] = -1).
           This is BACKTRACKING.
- If no pair works, return false.

SECTION 4: display()
- Loops through all 3 projects, gets the two student indices (a, b)
  from groups[assignment[i]], and prints each project with its
  assigned students.

SECTION 5: main()
- Uses two nested loops (i from 0 to S-1, j from i+1 to S-1) to
  generate all unique student pairs and store them in groups.
- Uses fill(assignment, assignment + N, -1) to mark all projects as
  unassigned.
- Calls solve(0). If true, calls display(); otherwise prints
  "No valid allocation!".


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

Generated pairs in groups (15 pairs):
  (S1,S2), (S1,S3), ..., (S3,S4), ..., (S5,S6)

1. Project 0 (AI Project — needs Python, ML):
   - Tries pair 0: (S1, S2). Combined skills = {Python, ML}.
   - Has both required skills, no previous projects -> Safe!
   - Assigned: AI Project -> S1, S2.

2. Project 1 (Web Project — needs HTML, CSS):
   - Skips pairs containing S1 or S2, or missing HTML/CSS.
   - Tries pair (S3, S4). Combined skills = {HTML, CSS}.
   - Has both required skills, neither S3 nor S4 is used -> Safe!
   - Assigned: Web Project -> S3, S4.

3. Project 2 (Data Project — needs Python, SQL):
   - Skips pairs containing S1, S2, S3, or S4.
   - Tries pair (S5, S6). Combined skills = {Python, SQL}.
   - Has both required skills, neither S5 nor S6 is used -> Safe!
   - Assigned: Data Project -> S5, S6.

4. index == 3 == N -> Returns true!

FINAL OUTPUT:
  --- Project Allocation ---
  AI Project -> S1, S2
  Web Project -> S3, S4
  Data Project -> S5, S6


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have modelled the university student project
allocation problem as a Constraint Satisfaction Problem using
backtracking. The 3 projects are the variables, and all 15 possible
student pairs generated from the 6 students form the domain. For
each project, the isSafe function takes the union of both students'
skill sets to verify that all required project skills are covered,
and checks all previously assigned projects to ensure no student is
assigned twice. Backtracking explores valid pairs and undoes
assignments if a dead end is reached. The program generates a valid
allocation assigning S1 and S2 to AI Project, S3 and S4 to Web
Project, and S5 and S6 to Data Project."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(N = number of projects = 3, G = number of student pairs = S*(S-1)/2 = 15)

TIME COMPLEXITY: O(G^N * N) in the worst case
- Each of the N projects can try up to G student pairs in the
  backtracking search tree, and each isSafe() call checks skills
  and up to N previously assigned projects.

SPACE COMPLEXITY: O(G + N)
- The groups vector stores all G student pairs (O(S^2)), while the
  assignment[] array and recursion call stack take O(N) space.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What are the variables, domains, and constraints in this CSP?
A1. Variables: the 3 projects (AI, Web, Data).
    Domains: all 15 possible pairs of students (groups of 2).
    Constraints: each project must receive all its required skills,
    and no student can be assigned to more than one project.

Q2. Why did the nested loop in main() use "j = i + 1" instead of
    "j = 0"?
A2. To avoid pairing a student with themselves (like S1, S1) and to
    avoid duplicate pairs in reverse order (like generating both
    {S1, S2} and {S2, S1}).

Q3. How does your code combine the skills of two students?
A3. It copies the first student's set<string> into a new set called
    "combined" and inserts all elements of the second student's set
    into it. Since it is a set, duplicate skills are handled
    automatically.

Q4. Why did you use set<string> for skills instead of vector<string>?
A4. A set automatically avoids duplicates and lets us check if a
    required skill exists quickly using combined.count(skill).

Q5. What happens if S5's skill is changed from "Python" to "Java"?
A5. Then S1 is the only student who knows Python, so both AI Project
    and Data Project would need S1. Since a student cannot join two
    projects, solve(0) will backtrack, return false, and print
    "No valid allocation!".

Q6. How does isSafe() ensure no student is assigned to two projects?
A6. It loops through all already-assigned projects (0 to index - 1)
    and checks if either student (a or b) in the current pair
    matches either student (x or y) in any earlier pair.

Q7. What is the time and space complexity of your code?
A7. Worst-case time complexity is O(G^N * N) where G = S*(S-1)/2 is
    the number of pairs, and space complexity is O(G + N).
*/
