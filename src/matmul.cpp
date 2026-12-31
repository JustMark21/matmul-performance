#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <chrono>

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

void matmul_ikj(const std::vector<double>& A, const std::vector<double>& B, std::vector<double>& C, int n){
    for(int i = 0; i < n; i++){
        for(int k = 0; k < n; k++){
            for(int j = 0; j < n; j++){
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }
}

void matmul_jik(const std::vector<double>& A, const std::vector<double>& B, std::vector<double>& C, int n){
    for(int j = 0; j < n; j++){
        for(int i = 0; i < n; i++){
            for(int k = 0; k < n; k++){
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }
}

void matmul_jki(const std::vector<double>& A, const std::vector<double>& B, std::vector<double>& C, int n){
    for(int j = 0; j < n; j++){
        for(int k = 0; k < n; k++){
            for(int i = 0; i < n; i++){
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }
}

void matmul_kij(const std::vector<double>& A, const std::vector<double>& B, std::vector<double>& C, int n){
    for(int k = 0; k < n; k++){
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }
}

void matmul_kji(const std::vector<double>& A, const std::vector<double>& B, std::vector<double>& C, int n){
    for(int k = 0; k < n; k++){
        for(int j = 0; j < n; j++){
            for(int i = 0; i < n; i++){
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
    std::cout << "Identity difference ijk: " << max_abs_diff(R, D) << "\n";

    std::vector<double> E(n * n, 0.0);
    matmul_ikj(R, I, E, n);
    std::cout << "Identity difference ikj: " << max_abs_diff(R, E) << "\n";

}

int main(int argc, char* argv[]){
    if(argc < 2){
        run_tests();
        return 0;
    }
    std::string version = (std::string)argv[1];
    double n = std::atoi(argv[2]);
    std::vector<double> A = make_random_matrix(n, 42);
    std::vector<double> B = make_random_matrix(n, 43);

    double best_time = 1e9;
    for(int i = 0; i < 3; i++){
        std::vector<double> C(n * n, 0.0);
        auto start = std::chrono::steady_clock::now();
        if(version == "ijk"){
            matmul_ijk(A, B, C, n);
        }
        if(version == "ikj"){
            matmul_ikj(A, B, C, n);
        }
        if(version == "jik"){
            matmul_jik(A, B, C, n);
        }
        if(version == "jki"){
            matmul_jki(A, B, C, n);
        }
        if(version == "kij"){
            matmul_kij(A, B, C, n);
        }
        if(version == "kji"){
            matmul_kji(A, B, C, n);
        }
        auto end = std::chrono::steady_clock::now();
        double seconds = std::chrono::duration<double>(end - start).count();
        if(seconds < best_time){
            best_time = seconds;
        }
    }
    double GFLOP_sec = (2*n*n*n) / (best_time * 1e9);

    std::cout << version << ", " << n << ", " << best_time << ", " << GFLOP_sec << "\n";
    
    return 0;
}