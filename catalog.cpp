#include <bits/stdc++.h>
#include <boost/multiprecision/cpp_int.hpp>
using namespace std;
using boost::multiprecision::cpp_int;

struct PointXY {
    long long x;
    cpp_int   y;
};

int digit(char c){
    if('0'<=c && c<='9') return c - '0';
    if('A'<=c && c<='Z') return 10 + (c - 'A');
    if('a'<=c && c<='z') return 10 + (c - 'a');
    return -1;
}

cpp_int decodeBase(const string& s, int base){
    if(base < 2 || base > 36) throw runtime_error("unsupported base");
    cpp_int val = 0;
    for(char c: s){
        if(c=='_' || c==',' || isspace((unsigned char)c)) continue;
        int d = digit(c);
        if(d < 0 || d >= base) throw runtime_error("digit invalid for base");
        val = val * base + d;
    }
    return val;
}

cpp_int gcdBig(cpp_int a, cpp_int b){
    if(a < 0) a = -a;
    if(b < 0) b = -b;
    while(b != 0){
        cpp_int r = a % b;
        a = b; b = r;
    }
    return a;
}

cpp_int constantFromLagrange(const vector<PointXY>& pts){
    const int k = (int)pts.size();
    cpp_int totalNum = 0;
    cpp_int totalDen = 1;
    for(int i = 0; i < k; i++){
        cpp_int num = pts[i].y;
        cpp_int den = 1;
        for(int j = 0; j < k; j++){
            if(i == j) continue;
            cpp_int nfac = -cpp_int(pts[j].x);
            cpp_int dfac =  cpp_int(pts[i].x) - cpp_int(pts[j].x);
            cpp_int g1 = gcdBig(nfac, den);
            if(g1 != 0){ nfac /= g1; den /= g1; }
            cpp_int g2 = gcdBig(dfac, num);
            if(g2 != 0){ dfac /= g2; num /= g2; }
            num *= nfac;
            den *= dfac;
        }
        cpp_int gA  = gcdBig(totalDen, den);
        cpp_int lcm = (totalDen / gA) * den;
        cpp_int mulA = lcm / totalDen;
        cpp_int mulB = lcm / den;
        totalNum = totalNum * mulA + num * mulB;
        totalDen = lcm;
        cpp_int gT = gcdBig(totalNum, totalDen);
        if(gT != 0){ totalNum /= gT; totalDen /= gT; }
    }
    if(totalDen != 1){
        if(totalNum % totalDen != 0) throw runtime_error("constant not integer");
        return totalNum / totalDen;
    }
    return totalNum;
}

cpp_int solveCase(vector<PointXY> pts, int kNeed){
    sort(pts.begin(), pts.end(), [](const PointXY& a, const PointXY& b){
        return a.x < b.x;
    });
    if((int)pts.size() < kNeed) throw runtime_error("not enough point_
