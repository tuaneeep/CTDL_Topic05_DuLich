#include "search_sort.h"
#include "graph.h"
#include <iostream>
#include <algorithm>
using namespace std;

int timDiaDiem(const DoThi& g, const string& maDD) { return timChiSoTheoMa(g, maDD); }

void timTheoTen(const DoThi& g, const string& tuKhoa) {
    bool found = false;
    for (int i = 0; i < g.soDiem; ++i) {
        if (g.dsDiem[i].ten.find(tuKhoa) != string::npos) {
            cout << g.dsDiem[i].maDD << " - " << g.dsDiem[i].ten
                 << " (" << g.dsDiem[i].diemDanhGia << ")\n";
            found = true;
        }
    }
    if (!found) cout << "Khong tim thay dia diem.\n";
}

void sapXepTheoDanhGia(DiaDiem arr[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int best = i;
        for (int j = i + 1; j < n; ++j)
            if (arr[j].diemDanhGia > arr[best].diemDanhGia) best = j;
        if (best != i) swap(arr[i], arr[best]);
    }
}

void timDiaDiemNoiBat(const DoThi& g, int k) {
    if (k < 1) return;
    k = min(k, g.soDiem);
    DiaDiem arr[MAX_DIEM];
    for (int i = 0; i < g.soDiem; ++i) arr[i] = g.dsDiem[i];
    sapXepTheoDanhGia(arr, g.soDiem);
    for (int i = 0; i < k; ++i)
        cout << i + 1 << ". " << arr[i].maDD << " - " << arr[i].ten
             << ", danh gia: " << arr[i].diemDanhGia << '\n';
}
