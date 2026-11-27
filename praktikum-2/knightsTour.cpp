#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cmath>
using namespace std;

class KnightsTour {
private:
    static constexpr int N = 8;
    vector<vector<int>> board;

    const int dx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
    const int dy[8] = {1, 2, 2, 1, -1, -2, -2, -1};

    int startX, startY;
    int endX, endY;
    bool closed;

    long long calls;
    long long limit;

    struct Candidate {
        int x, y;
        int degree;
        int secondDegree;
    };

    bool inside(int x, int y) const {
        return x >= 0 && x < N && y >= 0 && y < N;
    }

    bool knightMove(int x1, int y1, int x2, int y2) const {
        int a = abs(x1 - x2);
        int b = abs(y1 - y2);
        return (a == 2 && b == 1) || (a == 1 && b == 2);
    }

    int getDegree(int x, int y) const {
        int degree = 0;

        for (int i = 0; i < 8; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (!inside(nx, ny)) continue;
            if (board[nx][ny] != -1) continue;
            if (closed && nx == endX && ny == endY) continue;

            degree++;
        }

        return degree;
    }

    int getSecondDegree(int x, int y) const {
        int total = 0;

        for (int i = 0; i < 8; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (!inside(nx, ny)) continue;
            if (board[nx][ny] != -1) continue;
            if (closed && nx == endX && ny == endY) continue;

            total += getDegree(nx, ny);
        }
        return total;
    }

    bool dfs(int x, int y, int step) {
        calls++;

        if (calls > limit) return false;

        if (step == N * N) {
            if (!closed) return true;

            return knightMove(x, y, startX, startY);
        }

        vector<Candidate> candidates;

        for (int i = 0; i < 8; i++) { int nx = x + dx[i]; int ny = y + dy[i];

            if (!inside(nx, ny)) continue;

            if (board[nx][ny] != -1) continue;

            if (closed) {
                if (step < N * N - 1 && nx == endX && ny == endY) continue;
                if (step == N * N - 1 && (nx != endX || ny != endY)) continue;
            }

            candidates.push_back({ 
                nx, ny, getDegree(nx, ny), getSecondDegree(nx, ny)
            });
        }

        sort(
            candidates.begin(),
            candidates.end(),
            [](const Candidate& a,
               const Candidate& b) {

                if (a.degree != b.degree) return a.degree < b.degree;

                if (a.secondDegree != b.secondDegree) return a.secondDegree < b.secondDegree;

                if (a.x != b.x) return a.x < b.x;

                return a.y < b.y;
            }
        );

        for (const Candidate& next : candidates) {
            board[next.x][next.y] = step;

            if (dfs(next.x, next.y, step + 1))
                return true;

            board[next.x][next.y] = -1;
        }

        return false;
    }

    bool solveFrom(int x, int y, bool closedMode) {

        board.assign(N, vector<int>(N, -1));

        closed = closedMode;
        startX = x;
        startY = y;
        endX = -1;
        endY = -1;
        calls = 0;
        limit = closed ? 30000 : 2000000;

        board[x][y] = 0;

        if (!closed) return dfs(x, y, 1);

        for (int i = 0; i < 8; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (!inside(nx, ny)) continue;

            endX = nx;
            endY = ny;

            if (dfs(x, y, 1)) return true;

            if (calls > limit) return false;
        }

        return false;
    }

public:
    bool solve(int mode, int x, int y) {
        if (mode == 1) {
            return solveFrom(x, y, false);
        }

        if (solveFrom(x, y, true))
            return true;

        if (!solveFrom(0, 0, true))
            return false;

        int shift = board[x][y];

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                board[i][j] =
                    (board[i][j] - shift + N * N)
                    % (N * N);
            }
        }
        return true;
    }

    void printBoard() const {
        cout << "\nKnight's Tour Result:\n\n";

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                cout << setw(3) << board[i][j];
            }

            cout << '\n';
        }

        cout << "\nNumbers 0 to 63 represent " << "the order of visited squares.\n";
    }
};

int main() {
    cout << "================================\n";
    cout << "         KNIGHT'S TOUR\n";
    cout << "================================\n";

    cout << "1. Open Tour\n";
    cout << "2. Closed Tour\n";

    int mode;

    cout << "Choose mode (1/2): ";

    if (!(cin >> mode) ||
        (mode != 1 && mode != 2)) {
        cout << "Error: Invalid mode!\n";
        return 1;
    }

    int x, y;

    cout << "Enter start row (0-7): ";

    if (!(cin >> x)) {
        cout << "Error: Invalid row input!\n";
        return 1;
    }

    cout << "Enter start column (0-7): ";

    if (!(cin >> y)) {
        cout << "Error: Invalid column input!\n";
        return 1;
    }

    if (x < 0 || x >= 8 || y < 0 || y >= 8) {
        cout << "Error: Coordinates must be " << "between 0 and 7!\n";
        return 1;
    }

    KnightsTour solver;

    if (solver.solve(mode, x, y)) {
        cout << "\nTour found successfully!\n";
        solver.printBoard();
    } else {
        cout << "\nNo tour found within "
             << "the search limit.\n";
    }
    return 0;
}