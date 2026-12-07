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
    "Power_Available",
    "Lights_OFF",
    "AC_OFF",
    "Door_Locked",
    "Curtains_Closed"
};

vector<string> goals = {
    "Lights_ON",
    "AC_ON",
    "Door_Unlocked",
    "Curtains_Open"
};

map<string, Action> actions = {
    {
        "Lights_ON",
        {
            "Switch ON Lights",
            {"Power_Available", "Lights_OFF"},
            {"Lights_ON"},
            {"Lights_OFF"}
        }
    },
    {
        "AC_ON",
        {
            "Switch ON AC",
            {"Power_Available", "AC_OFF"},
            {"AC_ON"},
            {"AC_OFF"}
        }
    },
    {
        "Door_Unlocked",
        {
            "Unlock Main Door",
            {"Door_Locked"},
            {"Door_Unlocked"},
            {"Door_Locked"}
        }
    },
    {
        "Curtains_Open",
        {
            "Open Curtains",
            {"Curtains_Closed"},
            {"Curtains_Open"},
            {"Curtains_Closed"}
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
PROBLEM 10: SMART HOME ASSISTANT USING GOAL STACK PLANNING
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A smart home assistant must prepare a house before the resident
  arrives home.
- Right now, power is available, lights are OFF, AC is OFF, the main
  door is locked, and curtains are closed.
- The assistant must achieve 4 goals:
    1. Lights_ON
    2. AC_ON
    3. Door_Unlocked
    4. Curtains_Open
- We use GOAL STACK PLANNING (GSP) to generate the sequence of
  actions needed to reach all 4 goals.

WHAT IS AI PLANNING & STRIPS?
- In AI planning, we define:
    1. INITIAL STATE : facts that are true right now.
    2. GOAL STATE    : facts we want to be true at the end.
    3. ACTIONS       : rules for how the world can change.
- Each action uses STRIPS representation with 3 parts:
    * PRECONDITIONS : what MUST be true before doing the action.
    * ADD LIST      : new facts that become TRUE after the action.
    * DELETE LIST   : old facts that become FALSE after the action.
- Example: "Switch ON Lights"
    * Preconditions : Power_Available, Lights_OFF
    * Add list      : Lights_ON
    * Delete list   : Lights_OFF

WHAT IS GOAL STACK PLANNING (GSP)?
- Goal Stack Planning is a backward-chaining algorithm that uses a
  SINGLE STACK (Last In, First Out) holding both goals and actions.
- How it works:
    1. Push all target goals onto the stack.
    2. Pop the top item:
       - If it is a GOAL:
           * If it is already true in the current state, skip it.
           * If it is NOT true, find the action that achieves it.
             Push that ACTION onto the stack, then push all of its
             PRECONDITIONS on top so they are checked first.
       - If it is an ACTION:
           * Verify its preconditions are still true.
           * Execute it (remove deleteList, add addList) and record
             it in the final plan.
    3. Repeat until the stack is empty.

DIFFERENCE FROM PROBLEM 9 (WAREHOUSE ROBOT):
- In Problem 9, there was 1 final goal that depended on a chain of
  earlier actions (Collect -> Move -> Load).
- In Problem 10, there are 4 INDEPENDENT goals (conjunctive goals).
  None of them undo each other, so each goal is solved one by one
  from the stack.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, set, map, stack,
  pair, string) and lets us write cout instead of std::cout.

SECTION 1: Action STRUCTURE
- struct Action stores 4 pieces of data for each smart-home action:
    * name          : readable name (e.g., "Switch ON Lights")
    * preconditions : list of conditions required before running
    * addList       : facts added to state after running
    * deleteList    : facts removed from state after running

SECTION 2: PROBLEM DATA
- set<string> state: stores all facts currently true in the house:
  {"Power_Available", "Lights_OFF", "AC_OFF", "Door_Locked",
   "Curtains_Closed"}.
- vector<string> goals: the 4 goals we want to achieve:
  {"Lights_ON", "AC_ON", "Door_Unlocked", "Curtains_Open"}.
- map<string, Action> actions: maps each goal string to the Action
  that achieves it:
    * "Lights_ON"     -> Switch ON Lights
    * "AC_ON"         -> Switch ON AC
    * "Door_Unlocked" -> Unlock Main Door
    * "Curtains_Open" -> Open Curtains

SECTION 3: satisfied(string condition)
- Returns true if the condition is currently present in state
  (state.count(condition) > 0), otherwise false.

SECTION 4: executeAction(Action a)
- Performs the action on the world state:
    1. Erases every condition in a.deleteList from state.
    2. Inserts every condition in a.addList into state.

SECTION 5: goalStackPlanning()
Variables:
- stack<pair<string, bool>> st: the Goal Stack.
    * first  (string) : goal name or action key
    * second (bool)   : false = GOAL, true = ACTION.
- vector<string> plan: stores the final list of executed actions.

Steps:
 1. Push all 4 goals onto the stack in REVERSE order so that
    "Lights_ON" is on top and gets solved first.
 2. While the stack is not empty:
      a. Pop the top element into (current, isAction).
      b. IF IT IS A GOAL (!isAction):
           - If satisfied(current) is true, skip it (continue).
           - If no action exists for it in actions, print
             "Goal cannot be achieved!" and stop.
           - Otherwise, push the action ({current, true}) and push
             its preconditions ({precondition, false}) in reverse
             order on top of it.
      c. IF IT IS AN ACTION (isAction == true):
           - Check that all preconditions are satisfied. If any
             fails, print "Precondition failed!" and stop.
           - Call executeAction(a) to update state.
           - Add a.name to plan and print "Executing: ...".
 3. After the loop, verify that all 4 goals in goals[] are now true
    in state.

SECTION 6: DISPLAY FINAL PLAN
- Prints the numbered list of actions in plan:
  1. Switch ON Lights
  2. Switch ON AC
  3. Unlock Main Door
  4. Open Curtains
- Prints "Goal Achieved Successfully!".

SECTION 7: main()
- Calls goalStackPlanning().


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

Initial state:
  {Power_Available, Lights_OFF, AC_OFF, Door_Locked, Curtains_Closed}

Initial stack (top on right):
  [Goal: Curtains_Open, Goal: Door_Unlocked, Goal: AC_ON,
   Goal: Lights_ON]

1. Pop Goal: Lights_ON (not true).
   Push Action: Switch ON Lights, then preconditions: Lights_OFF,
   Power_Available.
   Pop Power_Available -> TRUE (skip).
   Pop Lights_OFF -> TRUE (skip).
   Pop Action: Switch ON Lights -> Execute!
   (State removes Lights_OFF, adds Lights_ON.)

2. Pop Goal: AC_ON (not true).
   Push Action: Switch ON AC, then preconditions: AC_OFF,
   Power_Available.
   Pop Power_Available -> TRUE (skip).
   Pop AC_OFF -> TRUE (skip).
   Pop Action: Switch ON AC -> Execute!
   (State removes AC_OFF, adds AC_ON.)

3. Pop Goal: Door_Unlocked (not true).
   Push Action: Unlock Main Door, then precondition: Door_Locked.
   Pop Door_Locked -> TRUE (skip).
   Pop Action: Unlock Main Door -> Execute!
   (State removes Door_Locked, adds Door_Unlocked.)

4. Pop Goal: Curtains_Open (not true).
   Push Action: Open Curtains, then precondition: Curtains_Closed.
   Pop Curtains_Closed -> TRUE (skip).
   Pop Action: Open Curtains -> Execute!
   (State removes Curtains_Closed, adds Curtains_Open.)

Stack is now empty. All 4 goals are true in state -> Success!

FINAL OUTPUT:
  Executing: Switch ON Lights
  Executing: Switch ON AC
  Executing: Unlock Main Door
  Executing: Open Curtains

  --- Final Plan ---
  1. Switch ON Lights
  2. Switch ON AC
  3. Unlock Main Door
  4. Open Curtains

  Goal Achieved Successfully!


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have designed a smart home assistant using Goal
Stack Planning. The current state of the house is stored in a set,
and each smart-home action is defined in STRIPS format with
preconditions, an add list, and a delete list. All four required
goals—Lights_ON, AC_ON, Door_Unlocked, and Curtains_Open—are pushed
onto a single stack. Whenever an unsatisfied goal is popped, the
planner pushes the corresponding action followed by its
preconditions on top. Once the preconditions are verified in the
current state, the action executes and updates the state. Because
all four goals are independent, the planner cleanly generates the
4-step plan: Switch ON Lights, Switch ON AC, Unlock Main Door, and
Open Curtains."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(A = number of actions executed, P = average preconditions/effects
per action, S = number of facts in the state)

TIME COMPLEXITY: O(A * P * log S)
- Each goal, action, and precondition is pushed and popped once, and
  checking or updating each fact in the C++ set takes O(log S) time.

SPACE COMPLEXITY: O(A * P + S)
- The stack stores pending goals, actions, and preconditions, while
  the state set and plan vector store the active facts and final
  steps.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is Goal Stack Planning?
A1. It is a backward-chaining AI planning algorithm that uses a
    single stack to hold both goals and actions. It breaks down
    unsatisfied goals into actions and their preconditions until
    all goals are achieved.

Q2. What are the 3 parts of a STRIPS action?
A2. Preconditions (what must be true before the action), Add list
    (what becomes true after), and Delete list (what becomes false
    after).

Q3. Why are the 4 goals pushed onto the stack in reverse order?
A3. Because a stack is LIFO (Last In, First Out). Pushing them in
    reverse order puts "Lights_ON" on top so the goals are solved
    in the exact order listed in the goals vector.

Q4. What happens if "Power_Available" is removed from the initial
    state?
A4. When the planner checks the precondition "Power_Available" for
    Switch ON Lights, it is not in state and has no action in the
    actions map to achieve it, so the program prints "Goal cannot
    be achieved!" and stops.

Q5. Are the 4 goals in this problem independent or dependent?
A5. They are independent. Achieving one goal (like turning on the
    lights) does not undo or block any other goal (like unlocking
    the door), so any order of these 4 actions would be valid.

Q6. Why does the stack store pair<string, bool>?
A6. Because the stack holds both goals and actions. The bool tells
    us whether the item is a goal (false) or an action (true).

Q7. Why do we check all final goals again at the end of
    goalStackPlanning()?
A7. In general planning, a later action might accidentally delete
    an earlier goal (goal clobbering). Checking all goals at the end
    confirms that every required condition is still true.

Q8. What is the difference between Problem 9 and Problem 10?
A8. Problem 9 has a single final goal with dependent subgoals that
    must happen in a strict chain. Problem 10 has 4 independent
    conjunctive goals that can be achieved in any order.

Q9. Why did you use a set<string> for state?
A9. A set prevents duplicate facts and allows fast O(log S) lookup,
    insertion, and deletion of conditions.

Q10. What is the final plan produced by your program?
A10. 1. Switch ON Lights, 2. Switch ON AC, 3. Unlock Main Door,
     4. Open Curtains.
*/
