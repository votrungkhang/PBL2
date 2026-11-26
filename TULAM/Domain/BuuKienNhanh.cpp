#include "BuuKienNhanh.h"

#include <algorithm>
#include <cmath>

BUUKIENNHANH::BUUKIENNHANH(){
    SetLoaiBuuKien("NHANH");
}

void BUUKIENNHANH::tinhTongTienBuuKien(){
    const double trongLuong = std::max(0.0, GetTrongLuong());
    const double soKgPhatSinh =
        std::max(0.0, std::ceil(trongLuong) - 1.0);
    const double phiVanChuyen = 25000.0 + soKgPhatSinh * 6000.0;
    const double phiUuTien = phiVanChuyen * 0.15;
    const double phiDichVu = std::max(0.0, GetPhiDichVu());

    SetTongPhi(phiVanChuyen + phiUuTien + phiDichVu);
}

