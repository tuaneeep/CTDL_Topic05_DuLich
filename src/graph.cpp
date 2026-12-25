// File: src/graph.cpp
// Phu trach: Do Huu Tuan - 20232600
// Chuc nang: Cai dat do thi vo huong co trong so bang danh sach ke

#include "graph.h"
#include <iostream>

using namespace std;

void khoiTaoDoThi(DoThi& g) {
    g.soDiem = 0;
    for (int i = 0; i < MAX_DIEM; i++) {
        g.dsKe[i] = nullptr;
    }
}

int timChiSoTheoMa(const DoThi& g, const string& maDD) {
    for (int i = 0; i < g.soDiem; i++) {
        if (g.dsDiem[i].maDD == maDD) {
            return i;
        }
    }
    return -1;
}

bool themDiaDiem(DoThi& g, const DiaDiem& dd) {
    if (g.soDiem >= MAX_DIEM) {
        cout << "Loi: Do thi da dat so luong dia diem toi da (" << MAX_DIEM << ").\n";
        return false;
    }
    if (dd.maDD.empty()) {
        cout << "Loi: Ma dia diem khong duoc de trong.\n";
        return false;
    }
    if (timChiSoTheoMa(g, dd.maDD) != -1) {
        cout << "Loi: Ma dia diem '" << dd.maDD << "' da ton tai.\n";
        return false;
    }

    g.dsDiem[g.soDiem] = dd;
    g.dsKe[g.soDiem] = nullptr;
    g.soDiem++;
    return true;
}

// Ham noi bo: kiem tra xem dinh u da co canh noi den v chua
static bool daCoTuyen(const DoThi& g, int u, int v) {
    NodeKe* p = g.dsKe[u];
    while (p != nullptr) {
        if (p->chiSoKe == v) {
            return true;
        }
        p = p->next;
    }
    return false;
}

// Ham noi bo: them mot node vao dau danh sach ke cua dinh u
static void themNodeKe(DoThi& g, int u, int v, float khoangCach, float thoiGian) {
    NodeKe* newNode = new NodeKe;
    newNode->chiSoKe = v;
    newNode->khoangCach = khoangCach;
    newNode->thoiGian = thoiGian;
    newNode->next = g.dsKe[u];
    g.dsKe[u] = newNode;
}

bool themTuyen(DoThi& g, const string& maA, const string& maB, float khoangCach, float thoiGian) {
    if (khoangCach < 0 || thoiGian < 0) {
        cout << "Loi: Khoang cach va thoi gian phai >= 0.\n";
        return false;
    }
    if (maA == maB) {
        cout << "Loi: Khong the tao tuyen noi mot dia diem voi chinh no.\n";
        return false;
    }

    int u = timChiSoTheoMa(g, maA);
    int v = timChiSoTheoMa(g, maB);
    if (u == -1 || v == -1) {
        cout << "Loi: Mot hoac ca hai dia diem khong ton tai.\n";
        return false;
    }
    if (daCoTuyen(g, u, v)) {
        cout << "Loi: Tuyen giua '" << maA << "' va '" << maB << "' da ton tai.\n";
        return false;
    }

    // Do thi vo huong -> them canh 2 chieu
    themNodeKe(g, u, v, khoangCach, thoiGian);
    themNodeKe(g, v, u, khoangCach, thoiGian);
    return true;
}

static bool xoaNodeKe(DoThi& g, int u, int v) {
    NodeKe* p = g.dsKe[u];
    NodeKe* truoc = nullptr;
    while (p) {
        if (p->chiSoKe == v) {
            if (truoc) truoc->next = p->next;
            else g.dsKe[u] = p->next;
            delete p;
            return true;
        }
        truoc = p;
        p = p->next;
    }
    return false;
}

bool xoaTuyen(DoThi& g, const string& maA, const string& maB) {
    int u = timChiSoTheoMa(g, maA), v = timChiSoTheoMa(g, maB);
    if (u < 0 || v < 0) return false;
    bool a = xoaNodeKe(g, u, v);
    bool b = xoaNodeKe(g, v, u);
    return a && b;
}

bool xoaDiaDiem(DoThi& g, const string& maDD) {
    int idx = timChiSoTheoMa(g, maDD);
    if (idx == -1) {
        cout << "Loi: Khong tim thay dia diem '" << maDD << "' de xoa.\n";
        return false;
    }

    // 1. Giai phong danh sach ke cua chinh dinh idx
    NodeKe* curr = g.dsKe[idx];
    while (curr != nullptr) {
        NodeKe* tmp = curr;
        curr = curr->next;
        delete tmp;
    }
    g.dsKe[idx] = nullptr;

    // 2. Xoa moi canh tro den idx trong cac dinh khac, dong thoi cap nhat chiSoKe > idx
    for (int i = 0; i < g.soDiem; i++) {
        if (i == idx) continue;

        NodeKe* p = g.dsKe[i];
        NodeKe* prev = nullptr;

        while (p != nullptr) {
            if (p->chiSoKe == idx) {
                NodeKe* toDelete = p;
                if (prev == nullptr) {
                    g.dsKe[i] = p->next;
                    p = g.dsKe[i];
                } else {
                    prev->next = p->next;
                    p = prev->next;
                }
                delete toDelete;
            } else {
                if (p->chiSoKe > idx) {
                    p->chiSoKe--;
                }
                prev = p;
                p = p->next;
            }
        }
    }

    // 3. Don mang dsDiem va dsKe sang trai
    for (int i = idx; i < g.soDiem - 1; i++) {
        g.dsDiem[i] = g.dsDiem[i + 1];
        g.dsKe[i] = g.dsKe[i + 1];
    }
    g.dsKe[g.soDiem - 1] = nullptr;
    g.soDiem--;

    return true;
}

void hienThiDoThi(const DoThi& g) {
    if (g.soDiem == 0) {
        cout << "Do thi hien dang rong.\n";
        return;
    }

    cout << "\n=== DANH SACH DIA DIEM & TUYEN KET NOI ===\n";
    for (int i = 0; i < g.soDiem; i++) {
        cout << "[" << g.dsDiem[i].maDD << "] " << g.dsDiem[i].ten
             << " (" << g.dsDiem[i].loai << ", Danh gia: " << g.dsDiem[i].diemDanhGia << ")\n";
        cout << "   -> Ke voi: ";
        NodeKe* p = g.dsKe[i];
        if (p == nullptr) {
            cout << "(Khong co tuyen - diem co lap)";
        } else {
            while (p != nullptr) {
                cout << g.dsDiem[p->chiSoKe].maDD
                     << " (" << p->khoangCach << " km, " << p->thoiGian << " phut)";
                if (p->next != nullptr) cout << " | ";
                p = p->next;
            }
        }
        cout << "\n";
    }
}

void giaiPhongDoThi(DoThi& g) {
    for (int i = 0; i < g.soDiem; ++i) {
        NodeKe* p = g.dsKe[i];
        while (p) { NodeKe* next = p->next; delete p; p = next; }
        g.dsKe[i] = nullptr;
    }
    g.soDiem = 0;
}
