#include <iostream>
#include "traversal.h"
#include "graph.h"      // dung timChiSoTheoMa
#include <iomanip>
#include <limits>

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

void dijkstra(const DoThi& g, const string& maBatDau, const string& maDich, bool theoThoiGian) {
    int s = timChiSoTheoMa(g, maBatDau), t = timChiSoTheoMa(g, maDich);
    if (s < 0 || t < 0) { cout << "Ma dia diem khong ton tai.\n"; return; }

    const float INF = numeric_limits<float>::infinity();
    float dist[MAX_DIEM];
    int truoc[MAX_DIEM];
    bool daChon[MAX_DIEM] = {false};
    for (int i = 0; i < g.soDiem; ++i) { dist[i] = INF; truoc[i] = -1; }
    dist[s] = 0;

    // Moi vong lap chon dinh chua xu ly co dist nho nhat.
    for (int lan = 0; lan < g.soDiem; ++lan) {
        int u = -1;
        for (int i = 0; i < g.soDiem; ++i)
            if (!daChon[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1 || dist[u] == INF) break;
        daChon[u] = true;
        for (NodeKe* p = g.dsKe[u]; p; p = p->next) {
            float trongSo = theoThoiGian ? p->thoiGian : p->khoangCach;
            if (dist[u] + trongSo < dist[p->chiSoKe]) {
                dist[p->chiSoKe] = dist[u] + trongSo;
                truoc[p->chiSoKe] = u;
            }
        }
    }

    if (dist[t] == INF) { cout << "Khong co duong di giua hai dia diem.\n"; return; }
    int loTrinh[MAX_DIEM], n = 0;
    for (int v = t; v != -1; v = truoc[v]) loTrinh[n++] = v;
    cout << fixed << setprecision(2) << "Tong " << (theoThoiGian ? "thoi gian" : "khoang cach")
         << ": " << dist[t] << (theoThoiGian ? " phut\n" : " km\n") << "Lo trinh: ";
    for (int i = n - 1; i >= 0; --i) {
        cout << g.dsDiem[loTrinh[i]].maDD;
        if (i > 0) cout << " -> ";
    }
    cout << '\n';
}
