#include <bits/stdc++.h>
using namespace std;

// 1. Action structure
struct Action
{
    string name;
    vector<string> preconditions;
    vector<string> addList;
    vector<string> deleteList;
};

// 2. Problem-specific data
set<string> state = {
    "At_Storage_A",
    "Package_At_A"
};

vector<string> goals = {
    "Package_Loaded"
};

map<string, Action> actions = {
    {
        "Holding_Package",
        {
            "Collect Package",
            {"At_Storage_A", "Package_At_A"},
            {"Holding_Package"},
            {"Package_At_A"}
        }
    },
    {
        "At_Loading_Area",
        {
            "Move to Loading Area",
            {"At_Storage_A", "Holding_Package"},
            {"At_Loading_Area"},
            {"At_Storage_A"}
        }
    },
    {
        "Package_Loaded",
        {
            "Load Package on Vehicle",
            {"At_Loading_Area", "Holding_Package"},
            {"Package_Loaded"},
            {"Holding_Package"}
        }
    }
};

// 3. Check whether condition is satisfied
bool satisfied(string condition)
{
    return state.count(condition) > 0;
}

// 4. Execute an action
void executeAction(Action a)
{
    for (string condition : a.deleteList)
        state.erase(condition);

    for (string condition : a.addList)
        state.insert(condition);
}

// 5. Goal Stack Planning algorithm
void goalStackPlanning()
{
    stack<pair<string, bool>> st;
    vector<string> plan;

    // false = goal, true = action
    for (int i = (int)goals.size() - 1; i >= 0; i--)
        st.push({goals[i], false});

    while (!st.empty())
    {
        string current = st.top().first;
        bool isAction = st.top().second;

        st.pop();

        // If stack contains a goal
        if (!isAction)
        {
            if (satisfied(current))
                continue;

            if (actions.count(current) == 0)
            {
                cout << "Goal cannot be achieved!\n";
                return;
            }

            Action a = actions[current];

            // Push action
            st.push({current, true});

            // Push preconditions
            for (int i = (int)a.preconditions.size()-1;
                 i >= 0; i--)
            {
                st.push({a.preconditions[i], false});
            }
        }

        // If stack contains an action
        else
        {
            Action a = actions[current];

            // Check all preconditions
            for (string condition : a.preconditions)
            {
                if (!satisfied(condition))
                {
                    cout << "Precondition failed!\n";
                    return;
                }
            }

            executeAction(a);
            plan.push_back(a.name);

            cout << "Executing: " << a.name << endl;
        }
    }

    // Verify final goals
    for (string goal : goals)
    {
        if (!satisfied(goal))
        {
            cout << "Goal not achieved!\n";
            return;
        }
    }

    // 6. Display final plan
    cout << "\n--- Final Plan ---\n";

    for (int i = 0; i < plan.size(); i++)
        cout << i + 1 << ". " << plan[i] << endl;

    cout << "\nGoal Achieved Successfully!\n";
}

// 7. Main function
int main()
{
    goalStackPlanning();

    return 0;
}


/*
=====================================================================
PROBLEM 9: AUTOMATED WAREHOUSE ROBOT USING GOAL STACK PLANNING
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- An automated robot is inside a warehouse at Storage Area A, where
  a package is waiting.
- The robot must:
    1. Collect the package from Storage Area A.
    2. Move to the loading area.
    3. Load the package onto a delivery vehicle.
- We need an AI Planning system using GOAL STACK PLANNING (GSP) to
  automatically figure out the correct sequence of actions.

WHAT IS AI PLANNING?
- In AI planning, we give the system three things:
    1. INITIAL STATE: what is true right now
       (At_Storage_A, Package_At_A).
    2. GOAL STATE: what we want to be true at the end
       (Package_Loaded).
    3. ACTIONS: what the robot is allowed to do, and how each action
       changes the world.
- The planner's job is to find the right order of actions to go from
  the Initial State to the Goal State.

WHAT IS STRIPS REPRESENTATION OF AN ACTION?
- Every action has 3 parts (called STRIPS rules):
    1. PRECONDITIONS : conditions that MUST be true before the robot
                       can do this action.
    2. ADD LIST      : new facts that become TRUE after the action.
    3. DELETE LIST   : old facts that become FALSE after the action.
- Example: "Collect Package"
    * Preconditions : At_Storage_A, Package_At_A
    * Add list      : Holding_Package
    * Delete list   : Package_At_A (package is no longer on shelf A)

WHAT IS GOAL STACK PLANNING (GSP)?
- Goal Stack Planning is a classic backward-chaining planning
  algorithm that uses a SINGLE STACK (Last In, First Out).
- The stack can hold BOTH goals (conditions we want) and actions
  (steps to execute).
- How it works:
    1. Push the final goal onto the stack.
    2. Look at the top of the stack and pop it:
       - If it is a GOAL:
           * If it is already true in the current state, ignore it!
           * If it is NOT true, find an action that adds this goal.
             Push that ACTION onto the stack, and then push all of
             its PRECONDITIONS on top of it (because preconditions
             must be satisfied BEFORE the action can run).
       - If it is an ACTION:
           * Check that all its preconditions are true.
           * Execute the action (update the state using deleteList
             and addList) and add it to our final plan.
    3. Repeat until the stack is empty.
- Simple way to say it: "Work backwards from the final goal—if a
  goal isn't true yet, put the action that achieves it on the stack,
  and put its requirements on top so they get solved first."


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, set, map, stack,
  pair, string) and lets us write cout instead of std::cout.

SECTION 1: Action STRUCTURE
- struct Action groups 4 things together for each robot action:
    * name          : readable name (e.g., "Collect Package")
    * preconditions : list of conditions needed before running
    * addList       : facts added to state after running
    * deleteList    : facts removed from state after running

SECTION 2: PROBLEM DATA
- set<string> state: stores all facts currently true in the world.
  Starts with {"At_Storage_A", "Package_At_A"}.
  Using a set makes checking, adding, and deleting facts very fast.
- vector<string> goals: the final goal we want: {"Package_Loaded"}.
- map<string, Action> actions: connects each goal/effect string to
  the Action that achieves it:
    * "Holding_Package" -> Collect Package
    * "At_Loading_Area" -> Move to Loading Area
    * "Package_Loaded"  -> Load Package on Vehicle

SECTION 3: satisfied(string condition)
- Checks if a condition is currently true in state.
- state.count(condition) > 0 returns true if the condition is inside
  the set, and false otherwise.

SECTION 4: executeAction(Action a)
- Updates the world state when an action is performed:
    1. Erases every condition in a.deleteList from state.
    2. Inserts every condition in a.addList into state.

SECTION 5: goalStackPlanning()
Variables:
- stack<pair<string, bool>> st: the Goal Stack. Each item stores:
    * first  (string) : name of the goal or the action's key
    * second (bool)   : false means it is a GOAL, true means it is
                        an ACTION.
- vector<string> plan: stores the sequence of executed action names.

Steps:
 1. Push all initial goals onto the stack in reverse order (so the
    first goal is on top).
 2. While the stack is not empty:
      a. Pop the top item into (current, isAction).
      b. IF IT IS A GOAL (!isAction):
           - If satisfied(current) is true, skip it (continue).
           - If no action exists for it in actions map, print
             "Goal cannot be achieved!" and stop.
           - Otherwise, push the action ({current, true}) onto the
             stack, and then push all of its preconditions
             ({precondition, false}) in reverse order on top of it.
      c. IF IT IS AN ACTION (isAction == true):
           - Double-check that all preconditions are currently true.
             If any fails, print "Precondition failed!" and stop.
           - Call executeAction(a) to update the state.
           - Save a.name in plan and print "Executing: ...".
 3. After the stack is empty, verify that all final goals are true
    in state.

SECTION 6: DISPLAY FINAL PLAN
- Loops through the plan vector and prints the numbered steps:
  1. Collect Package
  2. Move to Loading Area
  3. Load Package on Vehicle
- Prints "Goal Achieved Successfully!".

SECTION 7: main()
- Calls goalStackPlanning().


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

Initial state: {At_Storage_A, Package_At_A}
Initial stack: [Goal: Package_Loaded]

1. Pop Goal: Package_Loaded (not true).
   Push Action: Load Package, then its preconditions on top.
   Stack (top on right):
   [Act: Load, Goal: Holding_Package, Goal: At_Loading_Area]

2. Pop Goal: At_Loading_Area (not true).
   Push Action: Move to Loading Area, then its preconditions on top.
   Stack:
   [Act: Load, Goal: Holding_Package, Act: Move,
    Goal: Holding_Package, Goal: At_Storage_A]

3. Pop Goal: At_Storage_A -> ALREADY TRUE! Skip.

4. Pop Goal: Holding_Package (not true).
   Push Action: Collect Package, then its preconditions on top.
   Stack:
   [Act: Load, Goal: Holding_Package, Act: Move,
    Act: Collect, Goal: Package_At_A, Goal: At_Storage_A]

5. Pop Goal: At_Storage_A -> ALREADY TRUE! Skip.
6. Pop Goal: Package_At_A -> ALREADY TRUE! Skip.

7. Pop Act: Collect Package -> All preconditions true!
   Execute! State becomes: {At_Storage_A, Holding_Package}
   Prints: Executing: Collect Package

8. Pop Act: Move to Loading Area -> All preconditions true!
   Execute! State becomes: {At_Loading_Area, Holding_Package}
   Prints: Executing: Move to Loading Area

9. Pop Goal: Holding_Package -> ALREADY TRUE! Skip.

10. Pop Act: Load Package on Vehicle -> All preconditions true!
    Execute! State becomes: {At_Loading_Area, Package_Loaded}
    Prints: Executing: Load Package on Vehicle

Stack is now empty. Package_Loaded is in state -> Success!

FINAL OUTPUT:
  Executing: Collect Package
  Executing: Move to Loading Area
  Executing: Load Package on Vehicle

  --- Final Plan ---
  1. Collect Package
  2. Move to Loading Area
  3. Load Package on Vehicle

  Goal Achieved Successfully!


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented an AI planning system for an
automated warehouse robot using Goal Stack Planning. Each action is
represented in STRIPS format with preconditions, an add list, and a
delete list. The current world state is stored in a set, and we use
a single stack that holds both goals and actions. We start by
pushing the final goal, Package_Loaded, onto the stack. Whenever a
goal on top is not yet satisfied, we push the action that achieves
it followed by that action's preconditions on top. Once all
preconditions of an action are satisfied, the action is executed,
updating the state and adding the step to our plan. The planner
automatically generates the valid 3-step sequence: Collect Package,
Move to Loading Area, and Load Package on Vehicle."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(A = number of actions executed, P = average preconditions/effects
per action, S = number of facts in the state)

TIME COMPLEXITY: O(A * P * log S)
- Each action and its preconditions are pushed and popped from the
  stack once, and checking/updating each fact in the C++ set takes
  O(log S) time. (Since the problem has only 3 actions, it runs
  almost instantly.)

SPACE COMPLEXITY: O(A * P + S)
- The stack stores pending actions and preconditions, while the
  state set and plan vector store the active world facts and final
  steps.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is Goal Stack Planning (GSP)?
A1. It is a classic AI planning algorithm that uses a single stack
    to store both goals and actions. It works backwards from the
    final goal, breaking unsatisfied goals into actions and their
    preconditions until a valid plan is found.

Q2. What is STRIPS representation?
A2. STRIPS stands for Stanford Research Institute Problem Solver.
    It represents every action using three lists: Preconditions
    (what must be true before), Add list (what becomes true after),
    and Delete list (what becomes false after).

Q3. Why do we push preconditions in REVERSE order onto the stack?
A3. Because a stack is LIFO (Last In, First Out). Pushing
    preconditions in reverse order ensures that the FIRST
    precondition ends up on the top of the stack and is checked
    first.

Q4. Why does the stack store pair<string, bool>?
A4. Because the same stack holds both goals and actions. The boolean
    flag tells us which one it is: false means it is a goal to
    check, and true means it is an action ready to execute.

Q5. Why did you use a set<string> to store the state?
A5. A set automatically avoids duplicate facts and lets us check,
    insert, and delete conditions quickly in O(log S) time.

Q6. What happens if a goal popped from the stack is already true
    in the current state?
A6. We simply skip it (continue) because it is already satisfied and
    no action is needed for it.

Q7. Why do we delete facts in deleteList BEFORE adding facts in
    addList?
A7. In case a condition appears in both or needs to be refreshed,
    deleting old outdated facts first and then inserting new facts
    keeps the world state accurate and consistent.

Q8. Is Goal Stack Planning forward chaining or backward chaining?
A8. It is backward chaining (goal-directed), because it starts from
    the final goal (Package_Loaded) and works backwards to find
    actions whose preconditions match the initial state.

Q9. What is a limitation of Goal Stack Planning?
A9. It can struggle with interacting subgoals (like the Sussman
    Anomaly), where achieving a second subgoal accidentally undoes
    a first subgoal, leading to non-optimal or extra steps.

Q10. What is the difference between Goal Stack Planning and Partial
     Order Planning (Problem 12)?
A10. Goal Stack Planning commits to a strict linear order of actions
     right away. Partial Order Planning only orders actions when
     strictly necessary, allowing independent actions to remain
     unordered until the end.

Q11. What is the final plan generated by your program?
A11. 1. Collect Package, 2. Move to Loading Area, 3. Load Package
     on Vehicle.
*/
