#include <stdio.h>
#include <vector>

#include "matrix.h"

int main(){
    std::vector<std::vector<double>> A, Q, R;

    int var = -1;
    do{
        puts("выбирете спомоб заполнения матрицы\n 0 - по заданию\n 1 - самостоятельно\n 2 - рандомно");
        scanf("%d", &var);
        if (var == 0 || var == 1 || var == 2)
            break;
    }while(1);
    int n = 0;
    
    puts("заполнение матрицы A:");
    switch (var){
    case 0:
        task_fill(A);
        break;
    case 1: 
        person_fill(A);
        break;
    case 2:
        rand_fill(A);
        break;
    }
    printm(A);

    n = A.size();

    Q.resize(n); R.resize(n);
    for (int i = 0; i < n; i++){
        Q[i].resize(n);
        R[i].resize(n);
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            Q[i][j] = A[i][j];

    // for (int j = 0; j < n; j++){
    //     double SQsum = 0;
    //     for (int m = 0; m < n; m++)
    //         SQsum = SQsum + pow(Q[m][j], 2);
    //     R[j][j] = pow(SQsum,0.5);
    //     for (int i = 0; i < n; i++)
    //         Q[i][j] = Q[i][j] / R[j][j];
        
    //     for (int k = j + 1; k < n; k++){
    //         for (int m = 0; m < n; m++)
    //             R[j][k] = R[j][k] + Q[m][j] * Q[m][k];
    //         for (int i = 0; i < n; i++)
    //             Q[i][k] = Q[i][k] - Q[i][j] * R[j][k];
    //     }
    // }
    for (int t = 0; t < 100; t++){
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++){
                Q[i][j] = A[i][j];
                R[i][j] = 0;
            }
        for (int j = 0; j < n; j++){
            double SQsum = 0;
            for (int m = 0; m < n; m++)
                SQsum = SQsum + pow(Q[m][j],2);
            R[j][j] = pow(SQsum,0.5);
            for (int i = 0; i < n; i++)
                Q[i][j] = Q[i][j] / R[j][j];
            for (int k = j + 1; k < n; k++){
                for (int m = 0; m < n; m++)
                    R[j][k] = R[j][k] + Q[m][j] * Q[m][k];
                for (int i = 0; i < n; i++)
                    Q[i][k] = Q[i][k] - Q[i][j] * R[j][k];
                }
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++){
                    A[i][j] = 0;
                    for (int k = 0; k < n; k++)
                        A[i][j] = A[i][j] + R[i][k] * Q[k][j];
                }
            puts("A:");
            printm(A);
            puts("Q:");
            printm(Q);
            puts("R:");
            printm(R);
        }
    }
    
    for (int i = 0; i < n; i++)
        printf("λ%d = %f\n", i, A[i][i]);
        
}