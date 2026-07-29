#include <iostream>

using namespace std;

int main()
{
    int A[2][2] = {{1,2}, {3,4}};
    int B[2][2] = {{5,6}, {7,8}};
    int C[2][2] = {{1,2}, {3,4}};
    int D[2][2];

    // 1. A+B-C
    for(int i=0; i<2; i++){
        for (int j=0; j<2; j++){
                D[i][j] = A[i][j] + B[i][j] - C[i][j];
        }
    }

    cout << "Hasil A+B-C:" << endl;
    for (int i=0; i<2; i++){
        for (int j=0; j<2; j++){
                cout << D[i][j] << " ";
        }
    }
     cout << endl;


    // 2. B*C+A
    for(int i=0; i<2; i++){
        for (int j=0; j<2; j++){
                D[i][j] = 0;
        for(int k=0; k<2; k++){
                D[i][j] += B[i][k] * C[k][j];
        }
        }
    }



    cout << "Hasil B*C+A :" << endl;
    for (int i=0; i<2; i++){
        for (int j=0; j<2; j++){
                cout << D[i][j] << " ";
        }
    }
     cout << endl;


    // 3. C-A*B
    for(int i=0; i<2; i++){
        for (int j=0; j<2; j++){
                D[i][j] = 0;
        for(int k=0; k<2; k++){
                D[i][j] += A[i][k] * B[k][j];
        }
        }
    }
    for (int i=0; i<2; i++){
        for (int j=0; j<2; j++){
            D[i][j] -= C[i][j];
            D[i][j] *= -1;
              }
    }

    cout << "Hasil:" << endl;
    for (int i=0; i<2; i++){
        for (int j=0; j<2; j++){
                cout << D[i][j] << " ";
        }
    }
     cout << endl;



    return 0;
}
