#ifndef GRAPH_H
#define GRAPH_H

#include "structs.h"

void khoiTaoDoThi(DoThi& g);
int timChiSoTheoMa(const DoThi& g, const string& maDD);
bool themDiaDiem(DoThi& g, const DiaDiem& dd);
bool xoaDiaDiem(DoThi& g, const string& maDD);
bool themTuyen(DoThi& g, const string& maA, const string& maB, float khoangCach, float thoiGian);
void hienThiDoThi(const DoThi& g);

#endif