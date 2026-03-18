#include <iostream>
#include <iomanip>
#include <string>
#include <chrono>
#include <cstdlib>
#include <gmpxx.h>

using namespace std;

// 用于二分分裂法 (Binary Splitting) 计算的返回结构
struct PQR {
    mpz_class P; // 乘积因式
    mpz_class Q; // 除数因式
    mpz_class R; // 求和结果部分
};

// 使用二分分裂法优化级数求和
// Chudnovsky 算法公式参数预先拆分
PQR binary_split(int a, int b) {
    if (b - a == 1) {
        PQR res;
        if (a == 0) {
            res.P = 1;
        } else {
            // P_a = (6a - 5)(2a - 1)(6a - 1)
            mpz_class t1 = 6 * a - 5;
            mpz_class t2 = 2 * a - 1;
            mpz_class t3 = 6 * a - 1;
            res.P = t1 * t2 * t3;
        }
        
        mpz_class Q_a;
        if (a == 0) {
            Q_a = 1;
        } else {
            // C^3 / 24 = 640320^3 / 24 = 10939058860032000
            Q_a = mpz_class("10939058860032000");
            Q_a *= a;
            Q_a *= a;
            Q_a *= a;
        }
        
        mpz_class term = 545140134;
        term *= a;
        term += 13591409;
        
        res.R = res.P * term;
        res.Q = Q_a;
        if (a % 2 == 1) {
            res.R = -res.R;
        }
        return res;
    }
    
    int m = (a + b) / 2;
    PQR left = binary_split(a, m);
    PQR right = binary_split(m, b);
    
    PQR res;
    res.P = left.P * right.P;
    res.Q = left.Q * right.Q;
    res.R = left.R * right.Q + left.P * right.R;
    return res;
}

// 计算指定位数的圆周率
mpf_class calculate_pi(int digits) {
    // Chudnovsky 每项可提供大约 14 位十进制精度
    int n_terms = digits / 14 + 1;
    
    // 设置 GMP 全局浮点精度（单位为比特），3.32 位约为 1 位十进制
    int precision_bits = digits * 3.321928094887362 + 50; 
    mpf_set_default_prec(precision_bits);
    
    PQR bs = binary_split(0, n_terms);
    
    mpf_class P(bs.P);
    mpf_class Q(bs.Q);
    mpf_class R(bs.R);
    
    // Pi = (426880 * sqrt(10005)) * Q / R
    mpf_class C = 426880;
    mpf_class sqrtC = sqrt(mpf_class(10005));
    
    mpf_class pi = (C * sqrtC * Q) / R;
    
    return pi;
}

int main(int argc, char* argv[]) {
    int digits = 1000; // default
    if (argc > 1) {
        digits = std::atoi(argv[1]);
        if (digits <= 0) {
            cerr << "Error: The number of digits must be a positive integer." << endl;
            return 1;
        }
    }
    
    cout << "Calculating Pi to " << digits << " decimal places using Chudnovsky algorithm..." << endl;
    
    // 开始计时
    auto start_time = chrono::high_resolution_clock::now();
    
    mpf_class pi = calculate_pi(digits);
    
    // 结束计时
    auto end_time = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end_time - start_time;
    
    mp_exp_t exp;
    string pi_str = pi.get_str(exp, 10, digits + 1);
    
    cout << "\nResult:" << endl;
    cout << pi_str.substr(0, 1) << "." << pi_str.substr(1) << endl;
    cout << "\nTime taken: " << elapsed.count() << " seconds." << endl;
    
    return 0;
}
