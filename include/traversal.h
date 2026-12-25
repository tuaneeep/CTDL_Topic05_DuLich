#ifndef TRAVERSAL_H
#define TRAVERSAL_H

#include "structs.h"

void duyetBFS(const DoThi& g, const string& maBatDau);
void duyetDFS(const DoThi& g, const string& maBatDau);
bool kiemTraCoTheDen(const DoThi& g, const string& maA, const string& maB);
void lietKeThanhPhanLienThong(const DoThi& g);
void dijkstra(const DoThi& g, const string& maBatDau, const string& maDich, bool theoThoiGian);

#endif
