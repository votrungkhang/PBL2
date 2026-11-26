#include "BuuKienBinhThuong.h"

#include <algorithm>
#include <cmath>

BUUKIENBINHTHUONG::BUUKIENBINHTHUONG(){
    SetLoaiBuuKien("BINH THUONG");
}

void BUUKIENBINHTHUONG::tinhTongTienBuuKien(){
    const double trongLuong = std::max(0.0, GetTrongLuong());
    const double soKgPhatSinh =
        std::max(0.0, std::ceil(trongLuong) - 1.0);
    const double phiVanChuyen = 15000.0 + soKgPhatSinh * 4000.0;
    const double phiDichVu = std::max(0.0, GetPhiDichVu());

    SetTongPhi(phiVanChuyen + phiDichVu);
}