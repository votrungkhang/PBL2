#ifndef NHANVIENSERVICE_H
#define NHANVIENSERVICE_H

#include <cstddef>
#include <string>
#include <vector>

class INHANVIENREPOSITORY;

struct ThongTinNhanVien {
    std::string maNhanVien;
    std::string hoTen;
    std::string chucVu;
    std::string sdt;
    std::string email;
};

enum class KetQuaThemNhanVien {
    THANH_CONG,
    MA_TRONG,
    EMAIL_KHONG_HOP_LE,
    EMAIL_DA_TON_TAI,
    LOI_LUU_TRU
};

enum class KetQuaCapNhatNhanVien {
    THANH_CONG,
    KHONG_TIM_THAY,
    EMAIL_KHONG_HOP_LE,
    EMAIL_DA_TON_TAI,
    MAT_KHAU_MOI_KHONG_HOP_LE,
    LOI_LUU_TRU
};

enum class KetQuaCapNhatTaiKhoanNhanVien {
    THANH_CONG,
    NHAN_VIEN_KHONG_TIM_THAY,
    MAT_KHAU_HIEN_TAI_KHONG_DUNG,
    KHONG_CO_THAY_DOI,
    EMAIL_KHONG_HOP_LE,
    EMAIL_DA_TON_TAI,
    MAT_KHAU_MOI_KHONG_HOP_LE,
    LOI_LUU_TRU
};

enum class KetQuaXuLyNhanVien {
    THANH_CONG,
    KHONG_TIM_THAY,
    LOI_LUU_TRU
};

class NHANVIENSERVICE {
private:
    INHANVIENREPOSITORY& repository;
    std::size_t soThuTuNhanVienDaTao;

public:
    explicit NHANVIENSERVICE(INHANVIENREPOSITORY& repository);

    KetQuaThemNhanVien themNhanVien(ThongTinNhanVien& thongTin);
    bool xacThucNhanVien(
        const std::string& email,
        const std::string& matKhau) const;
    bool xacThucNhanVien(
        const std::string& email,
        const std::string& matKhau,
        ThongTinNhanVien& nhanVienDaXacThuc) const;
    bool timNhanVienTheoMa(
        const std::string& maNhanVien,
        ThongTinNhanVien& ketQua) const;
    KetQuaCapNhatNhanVien capNhatNhanVien(
        const std::string& maNhanVien,
        const ThongTinNhanVien& thongTin,
        const std::string& matKhauMoi = "");
    KetQuaCapNhatTaiKhoanNhanVien capNhatTaiKhoanNhanVien(
        const std::string& maNhanVien,
        const std::string& matKhauHienTai,
        const std::string& emailMoi,
        const std::string& matKhauMoi);
    KetQuaXuLyNhanVien xoaNhanVien(const std::string& maNhanVien);
    std::vector<ThongTinNhanVien> layDanhSachNhanVien() const;
};

#endif
