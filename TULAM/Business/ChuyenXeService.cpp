#include "ChuyenXeService.h"

#include <memory>
#include <utility>

#include "IChuyenXeRepository.h"

namespace {
std::unique_ptr<CHUYENXE> taoChuyenXe(
    const ThongTinChuyenXe& thongTin,
    const std::string& maTaiXe,
    const std::string& maPhuongTien) {
    std::unique_ptr<CHUYENXE> chuyenXe =
        std::make_unique<CHUYENXE>(
            thongTin.ngayVanChuyen,
            thongTin.diaChiXuatPhat,
            thongTin.diaChiDen,
            maTaiXe,
            maPhuongTien,
            thongTin.trangThai,
            thongTin.maChuyen);
    chuyenXe->SetDsBuuKien(thongTin.dsBuuKien);
    return chuyenXe;
}

ThongTinChuyenXe chuyenSangThongTin(const CHUYENXE& chuyenXe) {
    ThongTinChuyenXe thongTin;
    thongTin.ngayVanChuyen = chuyenXe.GetNgayVanChuyen();
    thongTin.diaChiXuatPhat = chuyenXe.GetDiaChiXuatPhat();
    thongTin.diaChiDen = chuyenXe.GetDiaChiDen();
    thongTin.maTaiXe = chuyenXe.GetMaTaiXe();
    thongTin.maPhuongTien = chuyenXe.GetMaPhuongTien();
    thongTin.trangThai = chuyenXe.GetTrangThai();
    thongTin.maChuyen = chuyenXe.GetMaChuyen();
    thongTin.dsBuuKien = chuyenXe.GetDsBuuKien();
    return thongTin;
}
}

CHUYENXESERVICE::CHUYENXESERVICE(
    ICHUYENXEREPOSITORY& repository)
    : repository(repository) {}

KetQuaThemChuyenXe CHUYENXESERVICE::themChuyenXe(
    const ThongTinChuyenXe& thongTin) {
    if (thongTin.maChuyen.empty()) {
        return KetQuaThemChuyenXe::MA_CHUYEN_TRONG;
    }
    if (thongTin.maTaiXe.empty()) {
        return KetQuaThemChuyenXe::MA_TAI_XE_TRONG;
    }
    if (thongTin.maPhuongTien.empty()) {
        return KetQuaThemChuyenXe::MA_PHUONG_TIEN_TRONG;
    }
    if (repository.contains(thongTin.maTaiXe, thongTin.maPhuongTien)) {
        return KetQuaThemChuyenXe::DA_TON_TAI;
    }

    std::unique_ptr<CHUYENXE> chuyenXe =
        taoChuyenXe(
            thongTin,
            thongTin.maTaiXe,
            thongTin.maPhuongTien);
    return repository.add(std::move(chuyenXe))
        ? KetQuaThemChuyenXe::THANH_CONG
        : KetQuaThemChuyenXe::LOI_LUU_TRU;
}

bool CHUYENXESERVICE::timChuyenXe(
    const std::string& maTaiXe,
    const std::string& maPhuongTien,
    ThongTinChuyenXe& ketQua) const {
    if (maTaiXe.empty() || maPhuongTien.empty()) {
        return false;
    }

    const CHUYENXE* chuyenXe =
        repository.findByMaTaiXeVaMaPhuongTien(maTaiXe, maPhuongTien);
    if (chuyenXe == nullptr) {
        return false;
    }

    ketQua = chuyenSangThongTin(*chuyenXe);
    return true;
}

KetQuaCapNhatChuyenXe CHUYENXESERVICE::capNhatChuyenXe(
    const std::string& maTaiXe,
    const std::string& maPhuongTien,
    const ThongTinChuyenXe& thongTin) {
    if (repository.findByMaTaiXeVaMaPhuongTien(
            maTaiXe, maPhuongTien) == nullptr) {
        return KetQuaCapNhatChuyenXe::KHONG_TIM_THAY;
    }

    std::unique_ptr<CHUYENXE> chuyenXe =
        taoChuyenXe(thongTin, maTaiXe, maPhuongTien);
    return repository.update(
               maTaiXe, maPhuongTien, std::move(chuyenXe))
        ? KetQuaCapNhatChuyenXe::THANH_CONG
        : KetQuaCapNhatChuyenXe::LOI_LUU_TRU;
}

KetQuaXuLyChuyenXe CHUYENXESERVICE::xoaChuyenXe(
    const std::string& maTaiXe,
    const std::string& maPhuongTien) {
    if (repository.findByMaTaiXeVaMaPhuongTien(
            maTaiXe, maPhuongTien) == nullptr) {
        return KetQuaXuLyChuyenXe::KHONG_TIM_THAY;
    }

    return repository.remove(maTaiXe, maPhuongTien)
        ? KetQuaXuLyChuyenXe::THANH_CONG
        : KetQuaXuLyChuyenXe::LOI_LUU_TRU;
}

std::vector<ThongTinChuyenXe>
CHUYENXESERVICE::layDanhSachChuyenXe() const {
    const std::vector<const CHUYENXE*> chuyenXeTrongKho =
        repository.getAll();
    std::vector<ThongTinChuyenXe> danhSach;
    danhSach.reserve(chuyenXeTrongKho.size());

    for (const CHUYENXE* chuyenXe : chuyenXeTrongKho) {
        danhSach.push_back(chuyenSangThongTin(*chuyenXe));
    }
    return danhSach;
}
