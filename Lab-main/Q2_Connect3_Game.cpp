#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 4;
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

    cout << "1 2 3 4\n\n";
}

// 3. Check winning condition
bool win(char p)
{
    int dr[] = {0, 1, 1, 1};
    int dc[] = {1, 0, 1, -1};

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            for (int k = 0; k < 4; k++)
            {
                int r = i + 2 * dr[k];
                int c = j + 2 * dc[k];

                if (r >= 0 && r < N &&
                    c >= 0 && c < N)
                {
                    if (board[i][j] == p &&
                        board[i+dr[k]][j+dc[k]] == p &&
                        board[r][c] == p)
                        return true;
                }
            }
        }
    }
    return false;
}

// 4. Check draw condition
bool isFull()
{
    for (int j = 0; j < N; j++)
        if (board[0][j] == '.')
            return false;

    return true;
}

// 5. Drop piece into column
int drop(int col, char p)
{
    for (int i = N - 1; i >= 0; i--)
    {
        if (board[i][col] == '.')
        {
            board[i][col] = p;
            return i;
        }
    }
    return -1;
}

// 6. Minimax with Alpha-Beta pruning
int minimax(bool isMax, int depth,
            int alpha, int beta)
{
    if (win('X')) return 100 - depth;
    if (win('O')) return depth - 100;
    if (isFull()) return 0;

    int best = isMax ? INT_MIN : INT_MAX;

    for (int col = 0; col < N; col++)
    {
        int row = drop(col, isMax ? 'X' : 'O');

        if (row == -1)
            continue;

        int score = minimax(!isMax, depth + 1,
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

// 7. Find best move for AI (MAX)
int bestMove()
{
    int best = INT_MIN;
    int move = -1;

    for (int col = 0; col < N; col++)
    {
        int row = drop(col, 'X');

        if (row == -1)
            continue;

        int score = minimax(false, 0,
                            INT_MIN, INT_MAX);

        board[row][col] = '.';

        if (score > best)
        {
            best = score;
            move = col;
        }
    }
    return move;
}

// 8. Main function
int main()
{
    memset(board, '.', sizeof(board));

    cout << "Human: O | AI: X\n";
    display();

    while (true)
    {
        int col;

        cout << "Enter column (1-4): ";
        if (!(cin >> col))
            return 0;

        col--;

        if (col < 0 || col >= N ||
            drop(col, 'O') == -1)
        {
            cout << "Invalid move!\n";
            continue;
        }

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

        int move = bestMove();
        drop(move, 'X');

        cout << "AI selected column: "
             << move + 1 << endl;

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
PROBLEM 2: CONNECT-3 GAME USING MINIMAX WITH ALPHA-BETA PRUNING
=====================================================================


=====================================================================
PART 1: CONCEPT EXPLANATION (read this first)
=====================================================================

WHAT IS THE PROBLEM?
- Connect-3 is a two-player game on a 4 x 4 vertical grid (like a
  small Connect-4). Players drop pieces into columns. A piece falls
  down to the lowest empty cell of that column (gravity).
- The first player to get 3 pieces in a line (horizontal, vertical
  or diagonal) wins. If all 16 cells are full and nobody has 3 in a
  line, it is a draw.
- Here the human plays 'O' and the AI plays 'X'. The AI must choose
  its moves using the Minimax algorithm (with Alpha-Beta pruning).

IMPORTANT GAME TERMS (the problem statement uses these words):
- DETERMINISTIC: there is no luck or dice. The same move always gives
  the same result.
- ZERO-SUM: if one player gains, the other loses the same amount.
  My win is your loss. So one score is enough for both players.
- TURN-BASED: players move one after the other.
- MAX player: tries to make the score as HIGH as possible. This is
  the AI ('X').
- MIN player: tries to make the score as LOW as possible. This is the
  opponent ('O').

WHAT IS A GAME TREE?
- Imagine the current board as the root of a tree. Every possible move
  creates a child (a new board). From each child, the opponent's
  moves create more children, and so on, until the game ends (win,
  loss or draw). The end positions are called TERMINAL STATES.
- Here the BRANCHING FACTOR (number of choices per turn) is at most 4,
  because there are only 4 columns.

WHAT IS MINIMAX?
- Minimax looks ahead through the whole game tree and assumes that
  BOTH players play perfectly.
- Terminal states get a score: positive when X wins, negative when O
  wins, 0 for a draw.
- Then the scores are passed UP the tree:
     * On MAX's turn, choose the child with the HIGHEST score.
     * On MIN's turn, choose the child with the LOWEST score.
- At the root, the AI picks the move that leads to the best score
  it can guarantee, even if the opponent plays the best way.
- Simple way to say it: "I pick the move that gives me the best
  result, assuming my opponent will always pick the move that is
  worst for me."

WHAT IS ALPHA-BETA PRUNING?
- Plain Minimax checks every branch. That is slow. Alpha-Beta is an
  improvement that SKIPS branches that cannot change the final
  decision. The answer stays exactly the same, only faster.
- ALPHA = the best score MAX can already guarantee on the path so far
  (starts at minus infinity).
- BETA  = the best score MIN can already guarantee on the path so far
  (starts at plus infinity).
- If at any point beta <= alpha, the remaining children of this node
  cannot matter, so we STOP looking at them. This is called a CUTOFF
  or PRUNING.
- Small example: MAX already has a move worth 5. Now MAX checks
  another move and sees that MIN can answer it with a score of 2. MAX
  will never choose this move (2 is less than 5), so there is no need
  to check MIN's other replies for this move.

WHAT IS THE EVALUATION (SCORE) IN THIS PROGRAM?
- X wins  -> score = 100 - depth    (a positive number)
- O wins  -> score = depth - 100    (a negative number)
- Draw    -> score = 0
- The "depth" is subtracted so the AI prefers FASTER wins and, if it
  is losing, tries to DELAY the loss. Example: a win in 2 moves gives
  98, but a win in 4 moves gives 96. So the AI chooses the quicker
  win. In the same way, a loss that comes later (-96) is better for
  the AI than a loss that comes sooner (-98).

COMPLEXITY (good to know):
- Plain Minimax: O(b^d), where b = branching factor (4) and
  d = depth of the game (at most 16 moves).
- Alpha-Beta: in the best case O(b^(d/2)). That means it can search
  about twice as deep in the same time.
- This board is tiny, so the program can search the whole game to the
  end without any depth limit. Bigger games (chess) need a depth
  limit and a heuristic evaluation function.


=====================================================================
PART 2: CODE EXPLANATION (block by block)
=====================================================================

#include <bits/stdc++.h> and using namespace std;
- Brings in all standard C++ tools (cout, cin, memset, max, min,
  INT_MAX and so on) and lets us skip writing std:: every time.

SECTION 1: PROBLEM DATA
- const int N = 4; the board size is 4 x 4.
- char board[N][N]; the board itself. Each cell holds one character:
     'X' = AI piece, 'O' = human piece, '.' = empty cell.
- Row 0 is the TOP of the board and row 3 is the BOTTOM. Pieces are
  placed from the bottom upwards.

SECTION 2: display()
- Prints the board row by row, with a space after each cell.
- After the board it prints "1 2 3 4" so the user can see which column
  number to type.

SECTION 3: win(char p)
- Checks whether player p (either 'X' or 'O') has 3 in a row.
- The two arrays dr[] and dc[] hold the 4 directions to check. Each
  pair (dr, dc) means "change in row, change in column":
     (0, 1)  = go right            -> horizontal line
     (1, 0)  = go down             -> vertical line
     (1, 1)  = go down-right       -> diagonal line
     (1, -1) = go down-left        -> the other diagonal line
  We only need these four, because the opposite directions would
  just find the same lines again.
- The three loops mean: for every cell (i, j), and for each of the 4
  directions k:
     * Find the cell 2 steps away: r = i + 2*dr[k], c = j + 2*dc[k].
     * If that cell is inside the board (0 to 3 for both), then the
       three cells (start, middle, end) are all inside the board.
     * If all three cells hold p, return true (p has won).
- If no line is found after all checks, return false.

SECTION 4: isFull()
- Checks the draw condition (board full).
- Pieces fall from the bottom, so a column is full only when its TOP
  cell (row 0) is filled. So it is enough to check row 0.
- If any top cell is '.', there is still space, so return false.
  Otherwise the board is full, so return true.

SECTION 5: drop(int col, char p)
- Drops piece p into column col.
- It scans from the bottom row (N-1) upwards to find the first empty
  cell. It places the piece there and RETURNS that row number.
- If the column is completely full, it returns -1 (meaning "invalid
  move").
- The returned row number is useful because later we need it to UNDO
  the move.

SECTION 6: minimax(isMax, depth, alpha, beta)
- This is the heart of the program. It is a RECURSIVE function (it
  calls itself). It returns the score of the current board.
- Parameters:
     isMax = true if it is MAX's (X) turn, false if MIN's (O) turn.
     depth = how many moves ahead we are from the starting position.
     alpha, beta = the pruning limits explained in Part 1.
- Step 1, TERMINAL CHECKS (base cases, where the recursion stops):
     * If X has won, return 100 - depth.
     * If O has won, return depth - 100.
     * If the board is full, return 0 (draw).
- Step 2, set best:
     * best starts at INT_MIN (very small) for MAX, so any real score
       is larger.
     * best starts at INT_MAX (very large) for MIN, so any real score
       is smaller.
- Step 3, TRY EVERY COLUMN (0 to 3):
     * drop() places a piece (X if isMax, otherwise O). If it returns
       -1, the column is full, so skip it (continue).
     * Call minimax again for the OTHER player (!isMax) with depth + 1.
       This is the recursion that goes deeper into the game.
     * UNDO THE MOVE: board[row][col] = '.'. This is called
       BACKTRACKING. We use only one board for the whole search, so
       we must clean up after trying each move.
     * Update the score:
         - If MAX: best = the larger of best and score; then update
           alpha = the larger of alpha and best.
         - If MIN: best = the smaller of best and score; then update
           beta = the smaller of beta and best.
     * PRUNING: if beta <= alpha, break out of the loop. The other
       columns cannot affect the final answer, so we skip them.
- Step 4, return best.

SECTION 7: bestMove()
- Finds the column where the AI (X) should play now.
- It tries each column: drop an X, then call minimax for the human's
  turn (isMax = false, depth = 0, alpha = minus infinity,
  beta = plus infinity). This gives the score of that move. Then it
  undoes the move.
- It remembers the column with the highest score. Because the
  comparison is "score > best" (strictly greater), if two columns
  have the same score, the FIRST (leftmost) column is kept.
- It returns that column number.

SECTION 8: main()
- memset(board, '.', sizeof(board)) fills the whole board with '.'
  so the game starts empty.
- It prints "Human: O | AI: X" and the empty board.
- The game loop (while(true)) works like this:
   HUMAN TURN:
     1. Ask for a column from 1 to 4. If the input fails (for example,
        end of input), the program exits.
     2. col-- converts it to the internal range 0 to 3.
     3. If the column is outside 0 to 3, or drop() returns -1 (column
        full), print "Invalid move!" and ask again. (The range check
        comes first, so drop() is never called with a bad column.)
        Note: when the column is valid, drop() inside this condition
        has already placed the O piece, so it is not placed again.
     4. Display the board.
     5. If O has won, print "Human wins!" and stop. If the board is
        full, print "Draw!" and stop.
   AI TURN:
     1. bestMove() chooses a column, and drop() places the X there.
     2. Print "AI selected column: " (move + 1 to show 1 to 4).
     3. Display the board.
     4. If X has won, print "AI wins!" and stop. If the board is full,
        print "Draw!" and stop.
- Because the human moves first here, the loop checks for the end of
  the game after every single move.


=====================================================================
PART 3: DRY RUN (a small example to explain minimax in the viva)
=====================================================================

Example: the AI (X) has two pieces in the bottom row at columns 1 and
2, and it is the AI's turn with columns 0 and 3 both open.

- bestMove() tries column 0: X is placed there, so the bottom row has
  X X X in a line. minimax is called, and the very first check
  win('X') is true, so it returns 100 - 0 = 100.
- bestMove() tries column 1, 2, 3 and gets lower scores, for example
  because the opponent can block or the result is a draw (0).
- Highest score is 100, so the AI plays the winning column.

Example of a score going upward (MIN node):
- Suppose it is MIN's turn and MIN has 2 choices:
     Choice 1 leads to a draw   -> score 0.
     Choice 2 leads to O wins   -> score depth - 100 (negative).
- MIN picks the LOWEST value, so the node returns the negative score.
  MAX knows this and avoids the move that leads to this node.

Example of pruning:
- At the root, MAX has already found a move worth 98, so alpha = 98.
- Inside the next move's subtree, MIN finds a reply with score 0, so
  beta = 0. Now beta (0) <= alpha (98), so MIN stops checking its
  remaining replies. MAX will never choose this move, because the
  opponent can already hold it to 0, which is worse than 98.
(Note: in this program alpha and beta are reset at the root for each
column, so the root-level move is not pruned. Pruning happens deeper
inside minimax().)


=====================================================================
PART 4: HOW TO SPEAK IN THE VIVA (short script)
=====================================================================

"In this program I have implemented the Connect-3 game on a 4 by 4
board where the human plays O and the AI plays X. The AI uses the
Minimax algorithm with Alpha-Beta pruning. Minimax searches the game
tree up to the end of the game, assuming both players play
optimally. The AI player is MAX and tries to maximise the score, and
the human is MIN and tries to minimise it. A win for X scores
100 minus depth, a win for O scores depth minus 100, and a draw
scores 0, so the AI prefers faster wins and slower losses.
Alpha-Beta pruning cuts the branches that cannot change the final
decision, so the result is the same as plain Minimax but the search
is faster. The program places a piece with the drop function, tries
every column recursively, and undoes each move after it is tested
(backtracking). The win function checks horizontal, vertical and
both diagonal lines of three. In the end, the best column is chosen
by the bestMove function."


/*
=====================================================================
PART 4B: TIME AND SPACE COMPLEXITY
=====================================================================

(b = branching factor = 4 columns, d = maximum depth = 16 moves)

TIME COMPLEXITY:
- Plain Minimax: O(b^d) = O(4^16). It checks every possible game.
- Alpha-Beta pruning: O(b^(d/2)) in the best case (when good moves
  are checked first), and O(b^d) in the worst case. The answer is the
  same as Minimax, only faster, because useless branches are skipped.
- Each node also calls win(), which checks 16 cells x 4 directions.
  This is a fixed amount of work (constant), so it does not change
  the big-O.

SPACE COMPLEXITY: O(d) = O(16)
- The board is a fixed 4 x 4 array, so it takes constant memory. The
  only extra memory is the recursion stack, which goes at most 16
  calls deep. We undo each move (backtracking), so we never copy the
  board.

=====================================================================
PART 5: VIVA QUESTIONS AND ANSWERS
=====================================================================

Q1. What is Minimax?
A1. It is an algorithm for two-player games. It searches the game
    tree and assumes both players play perfectly. MAX picks the
    highest value and MIN picks the lowest value. The AI chooses the
    move with the best guaranteed outcome.

Q2. What do deterministic and zero-sum mean?
A2. Deterministic means no randomness; a move always gives the same
    result. Zero-sum means one player's gain is exactly the other
    player's loss, so a single score works for both players.

Q3. Who is MAX and who is MIN in your program?
A3. The AI (X) is MAX and the human (O) is MIN.

Q4. What is Alpha-Beta pruning?
A4. An optimisation of Minimax that skips branches that cannot affect
    the final decision. Alpha is the best value MAX can guarantee so
    far and beta is the best value MIN can guarantee so far. When
    beta <= alpha, the rest of the branches are skipped.

Q5. Does Alpha-Beta change the final answer?
A5. No. It gives exactly the same result as Minimax. It only saves
    time by not visiting useless branches.

Q6. What is the initial value of alpha and beta?
A6. Alpha = minus infinity (INT_MIN) and beta = plus infinity
    (INT_MAX).

Q7. What is a terminal state?
A7. A state where the game is over: a win for X, a win for O, or a
    draw because the board is full. The recursion stops there.

Q8. Why do you use 100 - depth and depth - 100 instead of just +1
    and -1?
A8. So the AI prefers to win quickly and to lose slowly. A win in
    fewer moves gets a higher score, and a loss that comes later gets
    a higher (less negative) score. With only +1 and -1, the AI would
    not care how long the game takes.

Q9. Why is the draw score 0?
A9. It is between a win (positive) and a loss (negative), so a draw
    is better than losing but worse than winning.

Q10. What is the branching factor and the depth here?
A10. The branching factor is at most 4 (four columns). The maximum
     depth is 16, because the board has 16 cells.

Q11. What is the time complexity of your algorithm?
A11. Plain Minimax is O(b^d) = O(4^16) at worst. With Alpha-Beta it
     is O(b^(d/2)) in the best case, when moves are ordered well. In
     practice the game ends early, and many branches are pruned, so
     it is fast on a 4 x 4 board.

Q12. What is the space complexity?
A12. O(d), which is the depth of the recursion (at most 16 calls on
     the stack). The board itself is a fixed 4 x 4 array.

Q13. Why do you undo the move (board[row][col] = '.')?
A13. We use a single shared board. After testing a move and returning
     from recursion, the move must be removed so the next move is
     tested on the original board. This is called backtracking.

Q14. Why does drop() return the row number?
A14. To know exactly which cell to clear when undoing the move.

Q15. How does gravity work in your code?
A15. drop() scans from the bottom row up to the top and fills the
     first empty cell it finds, so the piece "falls" to the lowest
     free cell.

Q16. Why does isFull() check only row 0?
A16. Pieces stack from the bottom. If the top cell of a column is
     filled, the whole column is full. If all four top cells are
     filled, the entire board is full.

Q17. How does win() check the diagonals?
A17. It uses the direction pairs (1, 1) and (1, -1). From each cell
     it checks the cell one step away and the cell two steps away in
     that direction. If all three cells hold the same player's piece,
     that player has won.

Q18. Why do you check only the end cell for the board limits in
     win()?
A18. If the cell that is 2 steps away is inside the board, then the
     cell 1 step away is also inside the board, because it lies
     between the start and the end cell.

Q19. Why are only 4 directions checked and not 8?
A19. The other 4 are just the opposite directions and would find the
     same lines again.

Q20. What happens if two moves have the same score?
A20. The program keeps the first one (the leftmost column), because
     the comparison in bestMove() is strictly "greater than".

Q21. Why are alpha and beta reset to INT_MIN and INT_MAX in
     bestMove()?
A21. Each root move is evaluated independently to get its exact
     score, so we can compare them and pick the best. Pruning still
     works inside each call.

Q22. Can the AI lose?
A22. The AI always chooses the best possible result against a perfect
     opponent. It cannot be beaten if a draw or a win is available
     to it. Note that in this program the human moves first, so
     whether the AI can be forced to lose depends on the game
     itself. The AI will never miss a winning chance or fail to block
     a threat that it can see, because it searches to the end of the
     game.

Q23. In the problem statement Player 1 is X (MAX), but in your
     program the human (O) moves first. Is that a problem?
A23. No. The algorithm is the same. Only who starts is different.
     The AI is still MAX (X) and the human is still MIN (O). To make
     the AI start first, we can simply call bestMove() before the
     human's first turn.

Q24. Why is there no depth limit in your Minimax?
A24. The game is very small (at most 16 moves with 4 choices), so the
     whole tree can be searched to the end. For big games like chess,
     we need a depth limit and an evaluation function for non-final
     positions.

Q25. What is an evaluation function?
A25. A function that gives a score to a board position. In this
     program it is only used at game-over positions: 100 - depth for
     an X win, depth - 100 for an O win, and 0 for a draw.

Q26. What is the difference between Minimax for Tic-Tac-Toe and
     Connect-3?
A26. The logic is the same. The differences are the move rule (here a
     piece falls down a column, so there are only 4 choices, not 9)
     and the win check (3 in a line on a 4 x 4 board).

Q27. What does the recursion do in minimax()?
A27. Each call plays one move for the current player and then calls
     minimax() for the other player. This continues until the game
     ends. Then the scores come back up through the calls.

Q28. How can Alpha-Beta be made faster?
A28. By MOVE ORDERING: checking the most promising moves first (for
     example, centre columns first), which causes more cutoffs.

Q29. What does memset(board, '.', sizeof(board)) do?
A29. It fills every byte of the board array with the character '.',
     which makes all cells empty at the start.

Q30. What are the real-life uses of Minimax?
A30. Game-playing AI (chess, checkers, Tic-Tac-Toe, Connect-4), and
     decision-making in competitive situations. Modern game engines
     use improved versions, such as Alpha-Beta with iterative
     deepening, or Monte Carlo Tree Search.

Q31. What is the difference between Minimax and A*?
A31. A* finds the cheapest path in a single-agent problem using
     g + h. Minimax is for two-player games where an opponent acts
     against you, so it alternates between maximising and minimising.

Q32. What happens when the user enters a full column or a number
     outside 1 to 4?
A32. The program prints "Invalid move!" and asks again. The range is
     checked first, and then drop() returns -1 for a full column.
*/
