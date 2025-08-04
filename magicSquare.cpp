#include <iostream>
#include <conio.h>
using namespace std;

const int MAX = 50;
int square[MAX][MAX];

void generateOdd(int n);
void generateDoublyEven(int n);
void generateSinglyEven(int n);
void displaySquare(int n);
void verifyMagicSquare(int n);

void generateOdd(int n) {
    int num = 1;
    int i = 0, j = n / 2;

    while (num <= n * n) {
        square[i][j] = num;
        num++;
        i--;
        j++;

        if (num % n == 1) {
            i += 2;
            j--;
        }

        if (i < 0)
            i = n - 1;
        if (j == n)
            j = 0;
    }
}

void generateDoublyEven(int n) {
    int num = 1, i, j;

    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            square[i][j] = num++;

    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if ((i % 4 == j % 4) || ((i + j) % 4 == 3))
                square[i][j] = n * n + 1 - square[i][j];
}

void generateSinglyEven(int n) {
    int half = n / 2;
    int temp[MAX][MAX];
    int k = (n - 2) / 4;
    int m = half * half;
    int i, j;

    generateOdd(half);

    for (i = 0; i < half; i++)
        for (j = 0; j < half; j++)
            temp[i][j] = square[i][j];

    for (i = 0; i < half; i++) {
        for (j = 0; j < half; j++) {
            square[i][j] = temp[i][j];
            square[i + half][j + half] = temp[i][j] + m;
            square[i][j + half] = temp[i][j] + 2 * m;
            square[i + half][j] = temp[i][j] + 3 * m;
        }
    }

    for (i = 0; i < half; i++) {
        for (j = 0; j < k; j++) {
            int t = square[i][j];
            square[i][j] = square[i + half][j];
            square[i + half][j] = t;
        }
    }

    for (i = 0; i < half; i++) {
        for (j = n - k + 1; j < n; j++) {
            int t = square[i][j];
            square[i][j] = square[i + half][j];
            square[i + half][j] = t;
        }
    }

    int t = square[k][k];
    square[k][k] = square[k + half][k];
    square[k + half][k] = t;
}

void displaySquare(int n) {
    int i, j;
    cout << "\nMagic Square of order " << n << ":\n";
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++)
            cout << square[i][j] << "\t";
        cout << "\n";
    }
}

void verifyMagicSquare(int n) {
    int i, j, sum = 0;
    for (j = 0; j < n; j++)
        sum += square[0][j];

    for (i = 0; i < n; i++) {
        int rowSum = 0;
        for (j = 0; j < n; j++)
            rowSum += square[i][j];
        if (rowSum != sum) {
            cout << "Row " << i + 1 << " doesn't match sum\n";
            return;
        }
    }

    for (j = 0; j < n; j++) {
        int colSum = 0;
        for (i = 0; i < n; i++)
            colSum += square[i][j];
        if (colSum != sum) {
            cout << "Column " << j + 1 << " doesn't match sum\n";
            return;
        }
    }

    int d1 = 0, d2 = 0;
    for (i = 0; i < n; i++) {
        d1 += square[i][i];
        d2 += square[i][n - i - 1];
    }

    if (d1 != sum || d2 != sum) {
        cout << "Diagonals do not match sum\n";
        return;
    }

    cout << "\nMagic Square verified! Sum = " << sum << "\n";
}

int main() {
    int n;
    // clrscr();

    cout << "Enter order of magic square (n >= 3): ";
    cin >> n;

    if (n < 3) {
        cout << "Not possible for n < 3.\n";
    } else if (n % 2 == 1) {
        generateOdd(n);
    } else if (n % 4 == 0) {
        generateDoublyEven(n);
    } else {
        generateSinglyEven(n);
    }

    displaySquare(n);
    verifyMagicSquare(n);

    getch();
    return 0;
}