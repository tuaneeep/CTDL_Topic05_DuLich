#include "file_io.h"
#include "graph.h"
#include <fstream>
#include <sstream>

using namespace std;

bool luuDoThi(const DoThi& g, const string& tenFile) {
    ofstream out(tenFile);
    if (!out) return false;

    out << g.soDiem << '\n';
    for (int i = 0; i < g.soDiem; ++i) {
        const DiaDiem& d = g.dsDiem[i];
        out << d.maDD << '\t' << d.ten << '\t' << d.loai << '\t'
            << d.diemDanhGia << '\n';
    }

    int soCanh = 0;
    for (int u = 0; u < g.soDiem; ++u)
        for (NodeKe* p = g.dsKe[u]; p; p = p->next)
            if (u < p->chiSoKe) ++soCanh;
    out << soCanh << '\n';

    for (int u = 0; u < g.soDiem; ++u)
        for (NodeKe* p = g.dsKe[u]; p; p = p->next)
            if (u < p->chiSoKe)
                out << u << ' ' << p->chiSoKe << ' '
                    << p->khoangCach << ' ' << p->thoiGian << '\n';
    return true;
}

bool docDoThi(DoThi& g, const string& tenFile) {
    ifstream in(tenFile);
    if (!in) return false;

    int n;
    if (!(in >> n) || n < 0 || n > MAX_DIEM) return false;
    giaiPhongDoThi(g);
    string line, ma, ten, loai;
    float danhGia;
    getline(in, line); // bo dau xuong dong sau so luong
    for (int i = 0; i < n; ++i) {
        if (!getline(in, line)) { giaiPhongDoThi(g); return false; }
        stringstream ss(line);
        if (!getline(ss, ma, '\t') || !getline(ss, ten, '\t') ||
            !getline(ss, loai, '\t') || !(ss >> danhGia) ||
            !themDiaDiem(g, {ma, ten, loai, danhGia})) {
            giaiPhongDoThi(g);
            return false;
        }
    }

    int m;
    if (!(in >> m) || m < 0) { giaiPhongDoThi(g); return false; }
    for (int i = 0; i < m; ++i) {
        int u, v; float kc, tg;
        if (!(in >> u >> v >> kc >> tg) || u < 0 || v < 0 || u >= n || v >= n) {
            giaiPhongDoThi(g); return false;
        }
        if (!themTuyen(g, g.dsDiem[u].maDD, g.dsDiem[v].maDD, kc, tg)) {
            giaiPhongDoThi(g); return false;
        }
    }
    return true;
}
