#include "BuuKienHoaToc.h"

#include <algorithm>
#include <cmath>

BUUKIENHOATOC::BUUKIENHOATOC(){
    SetLoaiBuuKien("HOA TOC");
}

void BUUKIENHOATOC::tinhTongTienBuuKien(){
    const double trongLuong = std::max(0.0, GetTrongLuong());
    const double soKgPhatSinh =
        std::max(0.0, std::ceil(trongLuong) - 1.0);
    const double phiVanChuyen = 35000.0 + soKgPhatSinh * 8000.0;
    const double phiUuTien = phiVanChuyen * 0.30;
    const double phiDichVu = std::max(0.0, GetPhiDichVu());

    SetTongPhi(phiVanChuyen + phiUuTien + phiDichVu);
}

