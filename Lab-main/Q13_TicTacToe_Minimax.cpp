#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 3;
char board[N][N];

// 2. Display board
void display()
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            cout << board[i][j] << " ";

        cout << endl;
    }

    cout << endl;
}

// 3. Check winning condition
bool win(char p)
{
    for (int i = 0; i < N; i++)
    {
        // Check rows
        if (board[i][0] == p &&
            board[i][1] == p &&
            board[i][2] == p)
            return true;

        // Check columns
        if (board[0][i] == p &&
            board[1][i] == p &&
            board[2][i] == p)
            return true;
    }

    // Check diagonals
    if (board[0][0] == p &&
        board[1][1] == p &&
        board[2][2] == p)
        return true;

    if (board[0][2] == p &&
        board[1][1] == p &&
        board[2][0] == p)
        return true;

    return false;
}

// 4. Check draw condition
bool isFull()
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (board[i][j] == '.')
                return false;
        }
    }

    return true;
}

// 5. Minimax with Alpha-Beta pruning
int minimax(bool isMax, int depth,
            int alpha, int beta)
{
    if (win('X')) return 100 - depth;
    if (win('O')) return depth - 100;
    if (isFull()) return 0;

    int best = isMax ? INT_MIN : INT_MAX;

    for (int pos = 0; pos < N*N; pos++)
    {
        int row = pos / N;
        int col = pos % N;

        if (board[row][col] != '.')
            continue;

        board[row][col] = isMax ? 'X' : 'O';

        int score = minimax(!isMax, depth+1,
                            alpha, beta);

        // Undo move
        board[row][col] = '.';

        if (isMax)
        {
            best = max(best, score);
            alpha = max(alpha, best);
        }
        else
        {
            best = min(best, score);
            beta = min(beta, best);
        }

        if (beta <= alpha)
            break;
    }

    return best;
}

// 6. Find best move for AI
pair<int, int> bestMove()
{
    int best = INT_MIN;
    pair<int, int> move = {-1, -1};

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (board[i][j] == '.')
            {
                board[i][j] = 'X';

                int score = minimax(false, 0,
                                    INT_MIN, INT_MAX);

                board[i][j] = '.';

                if (score > best)
                {
                    best = score;
                    move = {i, j};
                }
            }
        }
    }

    return move;
}

// 7. Main function
int main()
{
    memset(board, '.', sizeof(board));

    cout << "Human: O | AI: X\n";
    display();

    while (true)
    {
        int row, col;

        cout << "Enter row and column (1-3): ";

        if (!(cin >> row >> col))
            return 0;

        row--;
        col--;

        if (row < 0 || row >= N ||
            col < 0 || col >= N ||
            board[row][col] != '.')
        {
            cout << "Invalid move!\n";
            continue;
        }

        board[row][col] = 'O';
        display();

        if (win('O'))
        {
            cout << "Human wins!\n";
            break;
        }

        if (isFull())
        {
            cout << "Draw!\n";
            break;
        }

        pair<int, int> move = bestMove();

        board[move.first][move.second] = 'X';

        cout << "AI Move:\n";
        display();

        if (win('X'))
        {
            cout << "AI wins!\n";
            break;
        }

        if (isFull())
        {
            cout << "Draw!\n";
            break;
        }
    }

    return 0;
}



/*
=====================================================================
PROBLEM 13: INTELLIGENT TIC-TAC-TOE GAME USING MINIMAX ALGORITHM
            (WITH ALPHA-BETA PRUNING)
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- We are building a Tic-Tac-Toe game on a 3 x 3 board where a Human
  player ('O') plays against an AI agent ('X').
- The AI must always pick the BEST possible move using the MINIMAX
  algorithm (improved with Alpha-Beta pruning), making the AI
  unbeatable.

IMPORTANT GAME TERMS (good to say in the viva):
- DETERMINISTIC: no luck or dice; a move always gives the same
  result.
- ZERO-SUM: one player's win is the other player's loss. So a single
  score works for both players.
- TURN-BASED: players take turns one after the other.
- MAX PLAYER: tries to make the score as HIGH as possible (AI 'X').
- MIN PLAYER: tries to make the score as LOW as possible (Human 'O').

WHAT IS A GAME TREE?
- The current board is the root of a tree. Every empty cell where a
  player can move creates a child (a new board).
- From each child, the opponent's moves create more children, and so
  on, until the game ends (X wins, O wins, or Draw).
- The end positions are called TERMINAL STATES.

WHAT IS THE MINIMAX ALGORITHM?
- Minimax looks ahead through the entire game tree and assumes that
  BOTH players play perfectly.
- Terminal states get a score:
    * X (AI) wins    -> 100 - depth  (positive score)
    * O (Human) wins -> depth - 100  (negative score)
    * Draw           -> 0
- Then scores are passed UP the tree:
    * On MAX's (AI) turn, pick the HIGHEST score.
    * On MIN's (Human) turn, pick the LOWEST score.
- Why use "depth" in the score?
    * So the AI prefers FASTER wins (e.g., winning in 1 move gives
      99, winning in 3 moves gives 97) and SLOWER losses (e.g.,
      losing in 3 moves gives -97, which is better than -99).

WHAT IS ALPHA-BETA PRUNING?
- Plain Minimax checks every single branch, which can be slow.
- Alpha-Beta pruning SKIPS branches that cannot change the final
  choice. It gives the EXACT same move as Minimax, just faster.
- ALPHA = best (highest) score MAX can already guarantee so far.
- BETA  = best (lowest) score MIN can already guarantee so far.
- Whenever beta <= alpha, we stop checking the rest of the moves in
  that branch (this is called PRUNING or a CUTOFF).


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, cin, memset, pair, max,
  min, INT_MIN, INT_MAX) and lets us write cout instead of std::cout.

SECTION 1: PROBLEM DATA
- const int N = 3; the board is 3 x 3.
- char board[N][N]; stores the board cells:
    '.' = empty cell, 'O' = Human, 'X' = AI.

SECTION 2: display()
- Prints all 3 rows and 3 columns of the board with spaces between
  cells.

SECTION 3: win(char p)
- Checks if player p ('X' or 'O') has 3 in a row:
    1. Loops i from 0 to 2 to check all 3 ROWS and all 3 COLUMNS.
    2. Checks the main diagonal: (0,0), (1,1), (2,2).
    3. Checks the anti-diagonal: (0,2), (1,1), (2,0).
- Returns true if any line matches, otherwise returns false.

SECTION 4: isFull()
- Checks every cell of the 3 x 3 board.
- If any cell is still '.', the board is not full (returns false).
- If no '.' is found, the board is full (returns true -> Draw).

SECTION 5: minimax(isMax, depth, alpha, beta)
- A RECURSIVE function that returns the best score from the current
  board.
- Step 1 (Base cases / Terminal states):
    * If X wins, return 100 - depth.
    * If O wins, return depth - 100.
    * If board is full, return 0.
- Step 2 (Initialize best):
    * best = INT_MIN for MAX, or INT_MAX for MIN.
- Step 3 (Try all 9 cells):
    * Loops pos from 0 to 8 (N*N - 1).
    * Converts 1D index pos into 2D coordinates:
          row = pos / 3,  col = pos % 3.
    * If board[row][col] is not '.', skip it (continue).
    * Place 'X' (if isMax) or 'O' (if not isMax) on the cell.
    * Call minimax() for the other player (!isMax) with depth + 1.
    * UNDO THE MOVE: board[row][col] = '.' (BACKTRACKING, so we
      reuse the same single board without copying it).
    * Update best and alpha (for MAX) or beta (for MIN).
    * If beta <= alpha, break out of the loop (Alpha-Beta pruning).
- Step 4: Return best.

SECTION 6: bestMove()
- Finds the best (row, col) for the AI ('X') to play right now.
- Returns a pair<int, int> holding {row, col}.
- Loops through every empty cell (i, j):
    * Temporarily places 'X' at (i, j).
    * Calls minimax(false, 0, INT_MIN, INT_MAX) to see the score
      after the Human's best reply.
    * Undoes the move (sets it back to '.').
    * If score > best, saves best = score and move = {i, j}.
- Returns the best {row, col} found.

SECTION 7: main()
- memset(board, '.', sizeof(board)) fills all 9 cells with '.'.
- Prints "Human: O | AI: X" and shows the empty board.
- Repeats in a while(true) loop:
   HUMAN TURN:
    1. Reads row and col (1 to 3) from the user.
    2. Subtracts 1 from both (row--, col--) to convert to 0 to 2.
    3. If out of range or cell is already taken, prints
       "Invalid move!" and asks again.
    4. Places 'O', displays the board, and checks win('O') or
       isFull().
   AI TURN:
    1. Calls bestMove() to get the best {row, col} and places 'X'.
    2. Displays the board and checks win('X') or isFull().


=====================================================================
PART 3: DRY RUN (small example to explain in the viva)
=====================================================================

Suppose the board looks like this, and it is the AI's ('X') turn:
    X X .
    O O .
    . . .

- bestMove() tries every empty cell for 'X':
   1. Try (0, 2): Board top row becomes X X X.
      minimax() immediately sees win('X') == true and returns
      100 - 0 = 100!
   2. Try (1, 2): Blocks O, game continues, returns a lower score
      (e.g., 0 for draw or 98 for a later win).
   3. Try bottom row cells: O immediately plays (1, 2) and wins,
      giving a negative score (e.g., 1 - 100 = -99).
- Highest score is 100 at (0, 2), so the AI plays (0, 2) and wins
  immediately.

If X did NOT have a winning move at (0, 2):
- Playing anywhere except (1, 2) lets O win on the next turn (-99).
- Playing (1, 2) blocks O and leads to at least a draw (0).
- Since 0 > -99, the AI automatically blocks the human!


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have developed an intelligent Tic-Tac-Toe game
where a human plays O and an AI agent plays X on a 3 by 3 board.
The AI uses the Minimax algorithm with Alpha-Beta pruning to choose
its move. Minimax explores the game tree assuming both players play
optimally—MAX (the AI) maximizes the score, and MIN (the human)
minimizes it. Terminal states are scored as 100 minus depth for an
AI win, depth minus 100 for a human win, and 0 for a draw, so the
AI prefers faster wins and slower losses. Alpha-Beta pruning skips
unnecessary branches whenever beta is less than or equal to alpha,
making the search faster without changing the result. Because
Tic-Tac-Toe is small enough to search completely, the AI is
unbeatable and will always either win or force a draw."


=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(b = branching factor, up to 9 empty cells; d = max depth = 9 moves)

TIME COMPLEXITY: O(b^d) worst case (at most 9! = 362,880 states)
- Plain Minimax explores up to 9! board states in the worst case.
  With Alpha-Beta pruning, the best case drops to O(b^(d/2)),
  skipping many branches while giving the exact same move.

SPACE COMPLEXITY: O(d) = O(9)
- The board is a fixed 3 x 3 array (constant space), and we undo
  each move (backtracking), so the only extra memory is the
  recursion stack, which goes at most 9 calls deep.


=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is the Minimax algorithm?
A1. It is a decision-making algorithm for two-player zero-sum games.
    It searches the game tree assuming both players play perfectly:
    MAX picks the highest score and MIN picks the lowest score.

Q2. Who is MAX and who is MIN in your program?
A2. The AI ('X') is MAX and the Human ('O') is MIN.

Q3. Can the human ever beat the AI in this game?
A3. No. Because Tic-Tac-Toe is a solved game with a small game tree,
    Minimax searches all the way to the end. The best a human can
    achieve against this AI is a draw.

Q4. Why do you return "100 - depth" and "depth - 100" instead of
    just +1 and -1?
A4. So the AI prefers to win as quickly as possible (higher score at
    smaller depth) and, if losing, tries to delay the loss as long
    as possible.

Q5. What is Alpha-Beta pruning? Does it change the AI's move?
A5. Alpha-Beta pruning is an optimization of Minimax that skips
    branches that cannot affect the final decision (when
    beta <= alpha). It does NOT change the final move—it only makes
    the search faster.

Q6. What are the initial values of alpha and beta?
A6. Alpha starts at INT_MIN (minus infinity) and beta starts at
    INT_MAX (plus infinity).

Q7. Why do you undo the move (board[row][col] = '.') after calling
    minimax()?
A7. Because we use a single shared 3 x 3 board for the entire
    search. Undoing the move (backtracking) restores the board so
    the next candidate move can be tested cleanly.

Q8. What do "pos / N" and "pos % N" do in minimax()?
A8. They convert a single 1D loop number (0 to 8) into 2D board
    coordinates (row and column). For example, pos = 5 gives
    row = 5 / 3 = 1 and col = 5 % 3 = 2.

Q9. Why does bestMove() return pair<int, int>?
A9. Because a Tic-Tac-Toe move needs two numbers: a row and a
    column. pair<int, int> lets the function return both together.

Q10. Why do we subtract 1 from row and col in main()?
A10. Humans count rows and columns from 1 to 3, while C++ arrays
     are 0-indexed (0 to 2).

Q11. What is the time and space complexity of your program?
A11. Worst-case time complexity is O(b^d) (at most 9! states, much
     faster with Alpha-Beta pruning). Space complexity is O(d) = O(9)
     for the recursion stack.

Q12. What is the difference between Minimax for Tic-Tac-Toe and
     for Chess?
A12. Tic-Tac-Toe has a tiny game tree (at most 9 moves), so Minimax
     can search all the way to the end. Chess has a huge game tree,
     so it requires a depth limit and a heuristic evaluation
     function to estimate board strength.
*/
