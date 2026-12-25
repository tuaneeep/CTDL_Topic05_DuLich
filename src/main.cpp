#include "graph.h"

int main() {
    DoThi g;
    khoiTaoDoThi(g);

    themDiaDiem(g, {"DD01", "Ho Guom", "Di tich", 4.8f});
    themDiaDiem(g, {"DD02", "Van Mieu", "Di tich", 4.7f});
    themDiaDiem(g, {"DD03", "Lang Bac", "Di tich", 4.9f});
    themDiaDiem(g, {"DD04", "Ba Vi", "Sinh thai", 4.5f}); // Diem co lap

    themTuyen(g, "DD01", "DD02", 2.5f, 10.0f);
    themTuyen(g, "DD02", "DD03", 1.8f, 8.0f);
    themTuyen(g, "DD01", "DD02", 2.5f, 10.0f); // Test trung canh

    hienThiDoThi(g);

    xoaDiaDiem(g, "DD02");
    hienThiDoThi(g);
    return 0;
}