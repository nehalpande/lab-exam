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
    "Patient_Arrived",
    "Doctor_Available",
    "Bed_Available"
};

vector<string> goals = {
    "Admission_Confirmed"
};

map<string, Action> actions = {
    {
        "Registered",
        {
            "Patient Registration",
            {"Patient_Arrived"},
            {"Registered"},
            {}
        }
    },
    {
        "Examined",
        {
            "Medical Examination",
            {"Registered", "Doctor_Available"},
            {"Examined"},
            {}
        }
    },
    {
        "Bed_Allocated",
        {
            "Allocate Bed",
            {"Examined", "Bed_Available"},
            {"Bed_Allocated"},
            {"Bed_Available"}
        }
    },
    {
        "Admission_Confirmed",
        {
            "Confirm Admission",
            {"Registered", "Examined", "Bed_Allocated"},
            {"Admission_Confirmed"},
            {}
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
    for (int i = (int)goals.size()-1; i >= 0; i--)
        st.push({goals[i], false});

    while (!st.empty())
    {
        string current = st.top().first;
        bool isAction = st.top().second;

        st.pop();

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

            st.push({current, true});

            // Push preconditions
            for (int i = (int)a.preconditions.size()-1;
                 i >= 0; i--)
            {
                st.push({a.preconditions[i], false});
            }
        }
        else
        {
            Action a = actions[current];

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
PROBLEM 11: HOSPITAL PATIENT ADMISSION USING GOAL STACK PLANNING
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- A hospital needs to admit a patient who has just arrived.
- Right now, the patient has arrived, a doctor is available, and a
  bed is available.
- Before admission can be confirmed, the patient must go through a
  strict sequence of steps:
    1. Patient Registration
    2. Medical Examination
    3. Bed Allocation
    4. Admission Confirmation
- We use GOAL STACK PLANNING (GSP) to automatically figure out this
  valid sequence of activities.

WHAT IS AI PLANNING & STRIPS?
- In AI planning, we give the system:
    1. INITIAL STATE : what is true right now
       (Patient_Arrived, Doctor_Available, Bed_Available).
    2. GOAL STATE    : what we want to achieve
       (Admission_Confirmed).
    3. ACTIONS       : rules for each hospital activity.
- Each action is written in STRIPS format with 3 lists:
    * PRECONDITIONS : what MUST be true before the step can happen.
    * ADD LIST      : new facts that become TRUE after the step.
    * DELETE LIST   : old facts that become FALSE after the step.
- Example: "Allocate Bed"
    * Preconditions : Examined, Bed_Available
    * Add list      : Bed_Allocated
    * Delete list   : Bed_Available (that bed is now occupied!)

WHAT IS GOAL STACK PLANNING (GSP)?
- Goal Stack Planning is a backward-chaining planning algorithm
  that uses a SINGLE STACK (Last In, First Out) holding both goals
  and actions.
- How it works:
    1. Push the final goal (Admission_Confirmed) onto the stack.
    2. Pop the top item from the stack:
       - If it is a GOAL:
           * If it is already true in the current state, skip it.
           * If it is NOT true, find the action that achieves it.
             Push that ACTION onto the stack, then push all of its
             PRECONDITIONS on top so they get solved first.
       - If it is an ACTION:
           * Check that all of its preconditions are true.
           * Execute it (erase deleteList, insert addList) and add
             it to the final plan.
    3. Repeat until the stack is empty.
- Simple way to say it: "Start from the final goal (Confirm
  Admission) and work backwards, putting every required step and its
  prerequisites onto a stack until everything is ready to execute."


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, vector, set, map, stack,
  pair, string) and lets us write cout instead of std::cout.

SECTION 1: Action STRUCTURE
- struct Action stores 4 pieces of information for each hospital
  activity:
    * name          : readable name (e.g., "Medical Examination")
    * preconditions : conditions required before doing the activity
    * addList       : facts added to state after doing the activity
    * deleteList    : facts removed from state after doing it

SECTION 2: PROBLEM DATA
- set<string> state: stores all facts currently true in the
  hospital: {"Patient_Arrived", "Doctor_Available", "Bed_Available"}.
- vector<string> goals: the final goal: {"Admission_Confirmed"}.
- map<string, Action> actions: connects each goal/effect string to
  the Action that achieves it:
    * "Registered"          -> Patient Registration
    * "Examined"            -> Medical Examination
    * "Bed_Allocated"       -> Allocate Bed
    * "Admission_Confirmed" -> Confirm Admission
- Notice that most actions have an empty deleteList {}, except
  "Allocate Bed", which deletes "Bed_Available" because the bed is
  now taken by the patient.

SECTION 3: satisfied(string condition)
- Checks if a condition is currently true in state
  (state.count(condition) > 0).

SECTION 4: executeAction(Action a)
- Updates the hospital state when an action is performed:
    1. Removes every condition in a.deleteList from state.
    2. Inserts every condition in a.addList into state.

SECTION 5: goalStackPlanning()
Variables:
- stack<pair<string, bool>> st: the Goal Stack.
    * first  (string) : goal name or action key
    * second (bool)   : false = GOAL, true = ACTION.
- vector<string> plan: stores the final sequence of executed
  activities.

Steps:
 1. Push all goals onto the stack in reverse order.
 2. While the stack is not empty:
      a. Pop the top item into (current, isAction).
      b. IF IT IS A GOAL (!isAction):
           - If satisfied(current) is true, skip it (continue).
           - If no action exists for it in actions, print
             "Goal cannot be achieved!" and stop.
           - Otherwise, push the action ({current, true}) and push
             its preconditions ({precondition, false}) in reverse
             order on top of it.
      c. IF IT IS AN ACTION (isAction == true):
           - Check that all preconditions are currently true. If
             any fails, print "Precondition failed!" and stop.
           - Call executeAction(a) to update state.
           - Save a.name in plan and print "Executing: ...".
 3. After the stack is empty, verify that all final goals are true
    in state.

SECTION 6: DISPLAY FINAL PLAN
- Prints the numbered list of activities in plan:
  1. Patient Registration
  2. Medical Examination
  3. Allocate Bed
  4. Confirm Admission
- Prints "Goal Achieved Successfully!".

SECTION 7: main()
- Calls goalStackPlanning().


=====================================================================
PART 3: DRY RUN (what the program prints, so you can explain it)
=====================================================================

Initial state: {Patient_Arrived, Doctor_Available, Bed_Available}
Initial stack: [Goal: Admission_Confirmed]

1. Pop Goal: Admission_Confirmed (not true).
   Push Action: Confirm Admission, then its 3 preconditions in
   reverse order (Bed_Allocated, Examined, Registered).
   Stack (top on right):
   [Act: Confirm, Goal: Bed_Allocated, Goal: Examined,
    Goal: Registered]

2. Pop Goal: Registered (not true).
   Push Action: Patient Registration, then precondition
   Patient_Arrived.
   Pop Patient_Arrived -> TRUE (skip).
   Pop Act: Patient Registration -> Execute!
   State adds: Registered.

3. Pop Goal: Examined (not true).
   Push Action: Medical Examination, then preconditions
   Doctor_Available, Registered.
   Pop Registered -> TRUE (skip).
   Pop Doctor_Available -> TRUE (skip).
   Pop Act: Medical Examination -> Execute!
   State adds: Examined.

4. Pop Goal: Bed_Allocated (not true).
   Push Action: Allocate Bed, then preconditions Bed_Available,
   Examined.
   Pop Examined -> TRUE (skip).
   Pop Bed_Available -> TRUE (skip).
   Pop Act: Allocate Bed -> Execute!
   State deletes: Bed_Available. State adds: Bed_Allocated.

5. Pop Act: Confirm Admission -> All 3 preconditions (Registered,
   Examined, Bed_Allocated) are TRUE!
   Execute! State adds: Admission_Confirmed.

Stack is now empty. Admission_Confirmed is in state -> Success!

FINAL OUTPUT:
  Executing: Patient Registration
  Executing: Medical Examination
  Executing: Allocate Bed
  Executing: Confirm Admission

  --- Final Plan ---
  1. Patient Registration
  2. Medical Examination
  3. Allocate Bed
  4. Confirm Admission

  Goal Achieved Successfully!


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have designed a hospital patient admission
planning system using Goal Stack Planning. The initial state
contains Patient_Arrived, Doctor_Available, and Bed_Available, and
each hospital activity is represented in STRIPS format with
preconditions, an add list, and a delete list. We push the final
goal, Admission_Confirmed, onto a single stack. The planner works
backwards, pushing each required action and its preconditions onto
the stack until the preconditions match the current state. As each
action executes, it updates the state—for example, Allocate Bed
removes Bed_Available and adds Bed_Allocated. The planner generates
the valid 4-step admission sequence: Patient Registration, Medical
Examination, Allocate Bed, and Confirm Admission."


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
  the state set and plan vector store the active hospital facts and
  final steps.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is Goal Stack Planning?
A1. It is a backward-chaining AI planning algorithm that uses a
    single stack to hold both goals and actions. It breaks down
    unsatisfied goals into actions and their preconditions until
    a valid plan is generated.

Q2. Why is "Bed_Available" in the deleteList of "Allocate Bed"?
A2. Because once a bed is allocated to this patient, that bed is
    occupied and is no longer available for other patients.

Q3. Why are the deleteLists empty for Registration, Examination,
    and Confirm Admission?
A3. Because those activities only add new status facts (Registered,
    Examined, Admission_Confirmed) without consuming or removing
    any existing condition.

Q4. Why do we push preconditions onto the stack in reverse order?
A4. Because a stack is LIFO (Last In, First Out). Pushing
    preconditions in reverse order ensures the first precondition
    (e.g., Registered) is on top and gets solved before Examined
    and Bed_Allocated.

Q5. What happens if no doctor is available (Doctor_Available is
    removed from the initial state)?
A5. When the planner tries to satisfy Doctor_Available, it is not
    in state and has no action in the actions map to create it, so
    the program prints "Goal cannot be achieved!" and stops.

Q6. Why does the stack use pair<string, bool>?
A6. Because the stack stores both goals and actions together. The
    boolean flag distinguishes them: false means it is a goal, and
    true means it is an action ready to execute.

Q7. Why is the order of activities strictly fixed in this problem?
A7. Because of preconditions: Medical Examination requires Registered,
    Allocate Bed requires Examined, and Confirm Admission requires
    all three. So no step can be skipped or done out of order.

Q8. What is STRIPS representation?
A8. A standard way to define AI planning actions using three lists:
    Preconditions (requirements before running), Add list (facts
    made true), and Delete list (facts made false).

Q9. Why did you use a set<string> to store the state?
A9. A set prevents duplicate facts and allows fast O(log S) lookup,
    insertion, and deletion of conditions.

Q10. What is the final admission plan generated by your program?
A10. 1. Patient Registration, 2. Medical Examination, 3. Allocate
     Bed, 4. Confirm Admission.
*/
