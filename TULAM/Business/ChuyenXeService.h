#ifndef CHUYENXESERVICE_H
#define CHUYENXESERVICE_H

#include <string>
#include <vector>

class BUUKIEN;
class ICHUYENXEREPOSITORY;

struct ThongTinChuyenXe {
    std::string ngayVanChuyen;
    std::string diaChiXuatPhat;
    std::string diaChiDen;
    std::string maTaiXe;
    std::string maPhuongTien;
    std::string trangThai;
    std::string maChuyen;
    std::vector<const BUUKIEN*> dsBuuKien;
};

enum class KetQuaThemChuyenXe {
    THANH_CONG,
    MA_CHUYEN_TRONG,
    MA_TAI_XE_TRONG,
    MA_PHUONG_TIEN_TRONG,
    DA_TON_TAI,
    LOI_LUU_TRU
};

enum class KetQuaCapNhatChuyenXe {
    THANH_CONG,
    KHONG_TIM_THAY,
    LOI_LUU_TRU
};

enum class KetQuaXuLyChuyenXe {
    THANH_CONG,
    KHONG_TIM_THAY,
    LOI_LUU_TRU
};

class CHUYENXESERVICE {
private:
    ICHUYENXEREPOSITORY& repository;

public:
    explicit CHUYENXESERVICE(ICHUYENXEREPOSITORY& repository);

    KetQuaThemChuyenXe themChuyenXe(
        const ThongTinChuyenXe& thongTin);
    bool timChuyenXe(
        const std::string& maTaiXe,
        const std::string& maPhuongTien,
        ThongTinChuyenXe& ketQua) const;
    KetQuaCapNhatChuyenXe capNhatChuyenXe(
        const std::string& maTaiXe,
        const std::string& maPhuongTien,
        const ThongTinChuyenXe& thongTin);
    KetQuaXuLyChuyenXe xoaChuyenXe(
        const std::string& maTaiXe,
        const std::string& maPhuongTien);
    std::vector<ThongTinChuyenXe> layDanhSachChuyenXe() const;
};

#endif
