#include <iostream>
#include <vector>
#include <chrono>

std::vector<double> make_matrix(int n){
    std::vector<double> v(n * n, 1.0);
    return v;
}

int main(int argc, char* argv[]){
    if(argc < 2){
        std::cout << "enter the dimension.\n";
        return 1;
    }
    int n = atoi(argv[1]);
    
    std::vector<double> A = make_matrix(n);
    double res1 = 0;
    double res2 = 0;
    auto start = std::chrono::steady_clock::now();
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            res1 = res1 + A[i * n + j];
        }
    }
    auto end = std::chrono::steady_clock::now();
    double seconds1 = std::chrono::duration<double>(end - start).count();

    auto first = std::chrono::steady_clock::now();
    for(int j = 0; j < n; j++){
        for(int i = 0; i < n; i++){
            res2 = res2 + A[i * n + j];
        }
    }
    auto last = std::chrono::steady_clock::now();
    double seconds2 = std::chrono::duration<double>(last - first).count();

    std::cout << "i first: \n" << "  Sum: " << res1 << "\n"
        << "  Seconds: " << seconds1 << "\n";
        std::cout << "j first: \n" << "  Sum: " << res2 << "\n"
        << "  Seconds: " << seconds2 << "\n";


    return 0;
}