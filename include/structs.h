#ifndef STRUCTS_H
#define STRUCTS_H

#include <string>
using namespace std;

const int MAX_DIEM = 100;

struct DiaDiem {
    string maDD;
    string ten;
    string loai;
    float diemDanhGia;
};

struct NodeKe {
    int chiSoKe;        // Chỉ số của đỉnh kề trong mảng dsDiem
    float khoangCach;
    float thoiGian;
    NodeKe* next;
};

struct DoThi {
    DiaDiem dsDiem[MAX_DIEM];
    NodeKe* dsKe[MAX_DIEM];
    int soDiem;
};

#endif