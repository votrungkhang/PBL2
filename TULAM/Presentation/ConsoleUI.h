#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include "../Business/BuuKienService.h"
#include "../Business/KhachhangService.h"
#include "../Business/NhanVienService.h"
#include "../Business/TaiXeService.h"
#include "../Business/PhuongTienService.h"
#include "../Business/ChuyenXeService.h"

#include <string>

class CONSOLEUI {
private:
    BUUKIENSERVICE& buuKienService;
    KHACHHANGSERVICE& khachHangService;
    NHANVIENSERVICE& nhanVienService;
    TAIXESERVICE& taiXeService;
    PHUONGTIENSERVICE& phuongTienService;
    CHUYENXESERVICE& chuyenXeService;
    bool nguoiDungLaQuanLy;
    std::string maNhanVienDangNhap;

    void menuQuanLyBuuKien();
    void menuTimKiemVaThongKe();
    void menuQuanLyKhachHang();
    void menuQuanLyNhanVien();
    void menuTaiKhoanCuaToi();
    void menuQuanLyTaiXe();
    void menuQuanLyPhuongTien();
    void menuQuanLyChuyenXe();
    bool taoTaiKhoanNhanVienDauTien();
    bool dangNhapNhanVien();
    void menuTraCuuBuuKienCuaKhachHang(
        const std::string& maKhachHang) const;
    void timKiemBuuKienCuaKhachHang(
        const std::string& maKhachHang,
        const std::string& maBuuKien) const;
    void themBuuKien();
    void timKiemBuuKien() const;
    void capNhatBuuKien();
    void huyBuuKien();
    void xoaBuuKien();
    void hienThiDanhSach() const;
    void locTheoTrangThai() const;
    void locTheoLoai() const;
    void thongKe() const;
    void themKhachHang();
    void timKiemKhachHang() const;
    void capNhatKhachHang();
    void xoaKhachHang();
    void hienThiDanhSachKhachHang() const;
    void themNhanVien();
    void timKiemNhanVien() const;
    void capNhatNhanVien();
    void xoaNhanVien();
    void hienThiDanhSachNhanVien() const;
    void themTaiXe();
    void timKiemTaiXe() const;
    void capNhatTaiXe();
    void xoaTaiXe();
    void hienThiDanhSachTaiXe() const;
    void themPhuongTien();
    void timKiemPhuongTien() const;
    void capNhatPhuongTien();
    void xoaPhuongTien();
    void hienThiDanhSachPhuongTien() const;
    void themChuyenXe();
    void timKiemChuyenXe() const;
    void capNhatChuyenXe();
    void xoaChuyenXe();
    void hienThiDanhSachChuyenXe() const;

public:
    CONSOLEUI(
        BUUKIENSERVICE& buuKienService,
        KHACHHANGSERVICE& khachHangService,
        NHANVIENSERVICE& nhanVienService,
        TAIXESERVICE& taiXeService,
        PHUONGTIENSERVICE& phuongTienService,
        CHUYENXESERVICE& chuyenXeService);
    int run();
};

#endif
