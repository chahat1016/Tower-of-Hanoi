#include <iostream>
#include <vector>
#include <chrono>
#include <stack>
#include <cmath>

using namespace std;
using namespace std::chrono;

// ------------------------------
// Recursive Tower of Hanoi
// ------------------------------
void recursiveHanoi(int n, char source, char auxiliary, char destination, vector<string>& moves) {
    if (n == 1) {
        moves.push_back(string("Move disk 1 from ") + source + " to " + destination);
        return;
    }
    recursiveHanoi(n - 1, source, destination, auxiliary, moves);
    moves.push_back("Move disk " + to_string(n) + " from " + source + " to " + destination);
    recursiveHanoi(n - 1, auxiliary, source, destination, moves);
}

// ------------------------------
// Iterative Tower of Hanoi using Stacks
// ------------------------------
struct Move {
    char from;
    char to;
};

void moveDisk(stack<int>& fromPeg, stack<int>& toPeg, char from, char to, vector<string>& moves) {
    if (fromPeg.empty()) {
        fromPeg.push(toPeg.top());
        moves.push_back(string("Move disk ") + to_string(fromPeg.top()) + " from " + to + " to " + from);
        toPeg.pop();
    } else if (toPeg.empty()) {
        toPeg.push(fromPeg.top());
        moves.push_back(string("Move disk ") + to_string(toPeg.top()) + " from " + from + " to " + to);
        fromPeg.pop();
    } else if (fromPeg.top() > toPeg.top()) {
        fromPeg.push(toPeg.top());
        moves.push_back(string("Move disk ") + to_string(fromPeg.top()) + " from " + to + " to " + from);
        toPeg.pop();
    } else {
        toPeg.push(fromPeg.top());
        moves.push_back(string("Move disk ") + to_string(toPeg.top()) + " from " + from + " to " + to);
        fromPeg.pop();
    }
}

void iterativeHanoi(int n, char source, char auxiliary, char destination, vector<string>& moves) {
    stack<int> A, B, C;
    for (int i = n; i >= 1; i--) A.push(i);

    // Swap auxiliary and destination if n is even
    if (n % 2 == 0) swap(auxiliary, destination);

    int totalMoves = pow(2, n) - 1;
    for (int i = 1; i <= totalMoves; i++) {
        if (i % 3 == 1)
            moveDisk(A, C, source, destination, moves);
        else if (i % 3 == 2)
            moveDisk(A, B, source, auxiliary, moves);
        else
            moveDisk(B, C, auxiliary, destination, moves);
    }
}

// ------------------------------
// Main Interactive Program
// ------------------------------
int main() {
    int n;
    int choice;
    cout << "===== Tower of Hanoi Interactive =====\n";
    cout << "Enter the number of disks: ";
    cin >> n;

    cout << "Choose Algorithm:\n1. Recursive\n2. Iterative\nEnter choice: ";
    cin >> choice;

    vector<string> moves;
    auto start = high_resolution_clock::now();

    if (choice == 1) {
        recursiveHanoi(n, 'A', 'B', 'C', moves);
    } else if (choice == 2) {
        iterativeHanoi(n, 'A', 'B', 'C', moves);
    } else {
        cout << "Invalid choice!\n";
        return 0;
    }

    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);

    // Print all moves
    for (const auto& move : moves) {
        cout << move << endl;
    }

    cout << "\nTotal moves: " << moves.size() << endl;
    cout << "Execution time: " << duration.count() / 1000000.0 << " seconds" << endl;

    return 0;
}
