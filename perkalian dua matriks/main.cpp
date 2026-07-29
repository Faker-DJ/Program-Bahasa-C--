#include <iostream>

using namespace std;

int main()
{
    float A[2][2] = {{3.3 ,3.4}, {1.9 ,4.1}};
    float B[2][2] = {{0.5 ,4.5}, {4.5 ,3.2}};
    float C[2][2];

     for(int i=0; i<2; i++){
        for (int j=0; j<2; j++){
                C[i][j] = 0;
        for(int k=0; k<2; k++){
                C[i][j] += A[i][k] * B[k][j];
        }
        }
    }

    for (int i=0; i<2; ++i){
        for(int j=0; j<2; ++j){
            C[i][j] += A[i][j] - B[i][j] ;
        }
    }

    cout << "Hasil A*B+A-B :" << endl;
    for (int i=0; i<2; i++){
        for (int j=0; j<2; j++){
                cout << C[i][j] << " ";
        }
    }
     cout << endl;

    return 0;
}
