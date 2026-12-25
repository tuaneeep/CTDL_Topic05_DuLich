#include "graph.h"
#include "traversal.h"
#include "search_sort.h"
#include "file_io.h"
#include <iostream>
#include <limits>
using namespace std;

static void duLieuMau(DoThi& g) {
    themDiaDiem(g, {"DD01", "Ho Guom", "Di tich", 4.8f});
    themDiaDiem(g, {"DD02", "Van Mieu", "Di tich", 4.7f});
    themDiaDiem(g, {"DD03", "Lang Bac", "Di tich", 4.9f});
    themDiaDiem(g, {"DD04", "Ba Vi", "Sinh thai", 4.5f});
    themTuyen(g, "DD01", "DD02", 2.5f, 10.0f);
    themTuyen(g, "DD02", "DD03", 1.8f, 8.0f);
}

static int nhapInt(const string& msg) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Vui long nhap so nguyen.\n";
    }
}

static float nhapFloat(const string& msg) {
    float x;
    while (true) {
        cout << msg;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Vui long nhap so.\n";
    }
}

static string nhapChuoiKhongRong(const string& msg) {
    string s;
    do {
        cout << msg;
        getline(cin, s);
        if (s.empty()) cout << "Khong duoc de trong.\n";
    } while (s.empty());
    return s;
}

int main() {
    DoThi g; khoiTaoDoThi(g);
    int chon;
    do {
        cout << "\n===== QUAN LY DU LICH =====\n"
             << "1. Them dia diem\n2. Xoa dia diem\n3. Them tuyen\n4. Xoa tuyen\n"
             << "5. Hien thi do thi\n6. Tim theo ten\n7. Top dia diem\n8. BFS\n9. DFS\n"
             << "10. Kiem tra co the den\n11. Thanh phan lien thong\n12. Dijkstra\n13. Luu du lieu\n14. Doc du lieu\n15. Nap du lieu mau\n0. Thoat\n";
        chon = nhapInt("Chon: ");
        if (chon == 1) {
            DiaDiem d;
            d.maDD = nhapChuoiKhongRong("Ma: ");
            d.ten = nhapChuoiKhongRong("Ten: ");
            d.loai = nhapChuoiKhongRong("Loai: ");
            d.diemDanhGia = nhapFloat("Danh gia (0-5): ");
            if (d.diemDanhGia < 0 || d.diemDanhGia > 5) cout << "Diem khong hop le.\n";
            else if (themDiaDiem(g, d)) cout << "Da them.\n";
        } else if (chon == 2) { string ma = nhapChuoiKhongRong("Ma can xoa: "); cout << (xoaDiaDiem(g, ma) ? "Da xoa.\n" : "Khong xoa duoc.\n");
        } else if (chon == 3 || chon == 4) { string a,b; cout << "Ma A: "; getline(cin,a); cout << "Ma B: "; getline(cin,b); if (chon==3) cout << (themTuyen(g,a,b,nhapFloat("Khoang cach: "),nhapFloat("Thoi gian: ")) ? "Da them tuyen.\n" : "Them that bai.\n"); else cout << (xoaTuyen(g,a,b) ? "Da xoa tuyen.\n" : "Khong tim thay tuyen.\n");
        } else if (chon == 5) hienThiDoThi(g);
        else if (chon == 6) { string s; cout << "Tu khoa: "; getline(cin,s); timTheoTen(g,s); }
        else if (chon == 7) timDiaDiemNoiBat(g, nhapInt("So luong: "));
        else if (chon == 8) { string s; cout << "Ma bat dau: "; getline(cin,s); duyetBFS(g,s); }
        else if (chon == 9) { string s; cout << "Ma bat dau: "; getline(cin,s); duyetDFS(g,s); }
        else if (chon == 10) { string a,b; cout << "Ma A: "; getline(cin,a); cout << "Ma B: "; getline(cin,b); cout << (kiemTraCoTheDen(g,a,b) ? "Co the den.\n" : "Khong the den.\n"); }
        else if (chon == 11) lietKeThanhPhanLienThong(g);
        else if (chon == 12) { string a,b; cout << "Ma bat dau: "; getline(cin,a); cout << "Ma dich: "; getline(cin,b); int t = nhapInt("Toi uu 1=thoi gian, 0=khoang cach: "); dijkstra(g,a,b,t == 1); }
        else if (chon == 13) cout << (luuDoThi(g, "du_lieu_du_lich.txt") ? "Da luu vao du_lieu_du_lich.txt.\n" : "Luu that bai.\n");
        else if (chon == 14) cout << (docDoThi(g, "du_lieu_du_lich.txt") ? "Da doc du lieu.\n" : "Doc that bai.\n");
        else if (chon == 15) { giaiPhongDoThi(g); duLieuMau(g); cout << "Da nap du lieu mau.\n"; }
    } while (chon != 0);
    giaiPhongDoThi(g);
    return 0;
}

