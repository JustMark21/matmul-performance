#include <iostream>
#include <vector>
#include <random>
#include <cmath>
std::vector<double> make_random_matrix(int n,int seed){
    std::vector<double> v(n * n, 0.0);
    std::mt19937 gen(seed);
    std::uniform_real_distribution<double> dist(0.0, 1);
    for(int i = 0; i < n * n; i++){
        v[i] = dist(gen);
    }
    return v;
}

void matmul_ijk(const std::vector<double>& A, const std::vector<double>& B, std::vector<double>& C, int n){
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            for(int k = 0; k < n; k++){
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }
}

void printMatrix(const std::vector<double>& M, int n){
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            std::cout <<M[i * n + j] << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

double max_abs_diff(const std::vector<double>& X,const std::vector<double>& Y){
    double biggest = 0.0;
    for(int i = 0; i < (int)X.size(); i++){
        double d = std::abs(X[i] - Y[i]);
        if(d > biggest){
            biggest = d;
        }
    }
    return biggest;
}

void run_tests(){
    std::vector<double> A = {1, 2, 3, 4};
    std::vector<double> B = {5, 6, 7, 8};
    std::vector<double> C(4,0.0);
    matmul_ijk(A, B, C, 2);
    std::cout << C[0] << " " << C[1] << " " << C[2] << " " << C[3] << "\n";

    int n = 256;
    std::vector<double> R = make_random_matrix(n, 1);
    std::vector<double> I (n * n, 0.0);
    for(int i = 0; i < n; i++){
        I[i * n + i] = 1.0;
    }
    std::vector<double> D(n * n, 0.0);
    matmul_ijk(R, I, D, n);
    std::cout << "Identity difference: " << max_abs_diff(R, D) << "\n";
}

int main(){
    run_tests();
    return 0;
}