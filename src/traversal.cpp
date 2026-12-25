#include <iostream>
#include "traversal.h"
#include "graph.h"      // dung timChiSoTheoMa

// ===== HANG DOI (vao truoc, ra truoc) =====
// Moi dinh chi vao hang doi 1 lan nen MAX_DIEM phan tu la du
struct HangDoi {
    int a[MAX_DIEM];
    int dau = 0, cuoi = 0;
    bool rong() const { return dau == cuoi; }
    void them(int x)  { a[cuoi++] = x; }
    int  lay()        { return a[dau++]; }
};

// ===== NGAN XEP (vao sau, ra truoc) =====
struct NganXep {
    int a[MAX_DIEM];
    int n = 0;
    bool rong() const { return n == 0; }
    void them(int x)  { a[n++] = x; }
    void bo()         { n--; }
    int  dinh() const { return a[n - 1]; }
};

static void inDiaDiem(const DoThi& g, int i) {
    cout << "  " << g.dsDiem[i].maDD << " - " << g.dsDiem[i].ten << '\n';
}

// BFS tu dinh s, ghi thu tu tham vao kq, tra ve so dinh tham duoc
static int bfs(const DoThi& g, int s, bool daTham[], int kq[]) {
    HangDoi q;
    int dem = 0;
    daTham[s] = true;
    q.them(s);
    while (!q.rong()) {
        int u = q.lay();
        kq[dem++] = u;
        for (NodeKe* p = g.dsKe[u]; p != nullptr; p = p->next) {
            int v = p->chiSoKe;
            if (!daTham[v]) {
                daTham[v] = true;
                q.them(v);
            }
        }
    }
    return dem;
}

void duyetBFS(const DoThi& g, const string& maBatDau) {
    int s = timChiSoTheoMa(g, maBatDau);
    if (s < 0) { cout << "Dia diem bat dau khong ton tai.\n"; return; }

    bool daTham[MAX_DIEM] = {false};
    int kq[MAX_DIEM];
    int dem = bfs(g, s, daTham, kq);

    cout << "Thu tu duyet BFS:\n";
    for (int i = 0; i < dem; i++) inDiaDiem(g, kq[i]);
}

void duyetDFS(const DoThi& g, const string& maBatDau) {
    int s = timChiSoTheoMa(g, maBatDau);
    if (s < 0) { cout << "Dia diem bat dau khong ton tai.\n"; return; }

    bool daTham[MAX_DIEM] = {false};
    NodeKe* keTiep[MAX_DIEM];      // canh tiep theo can xet cua moi dinh
    NganXep st;

    cout << "Thu tu duyet DFS:\n";
    daTham[s] = true;
    inDiaDiem(g, s);
    keTiep[s] = g.dsKe[s];
    st.them(s);
    while (!st.rong()) {
        int u = st.dinh();
        NodeKe* p = keTiep[u];
        if (p == nullptr) { st.bo(); continue; }   // het duong: quay lui
        keTiep[u] = p->next;
        int v = p->chiSoKe;
        if (!daTham[v]) {
            daTham[v] = true;
            inDiaDiem(g, v);
            keTiep[v] = g.dsKe[v];
            st.them(v);                            // di sau tiep
        }
    }
}

bool kiemTraCoTheDen(const DoThi& g, const string& maA, const string& maB) {
    int u = timChiSoTheoMa(g, maA);
    int v = timChiSoTheoMa(g, maB);
    if (u < 0 || v < 0) return false;

    bool daTham[MAX_DIEM] = {false};
    int kq[MAX_DIEM];
    bfs(g, u, daTham, kq);
    return daTham[v];
}

void lietKeThanhPhanLienThong(const DoThi& g) {
    bool daTham[MAX_DIEM] = {false};
    int kq[MAX_DIEM];
    int soTP = 0;
    for (int i = 0; i < g.soDiem; i++) {
        if (daTham[i]) continue;
        int dem = bfs(g, i, daTham, kq);
        cout << "Thanh phan " << ++soTP << ":\n";
        for (int j = 0; j < dem; j++) inDiaDiem(g, kq[j]);
    }
    cout << "Tong so thanh phan lien thong: " << soTP << '\n';
}
