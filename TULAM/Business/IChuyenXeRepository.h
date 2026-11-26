#ifndef ICHUYENXEREPOSITORY_H
#define ICHUYENXEREPOSITORY_H

#include <memory>
#include <string>
#include <vector>

#include "../Domain/ChuyenXe.h"

class ICHUYENXEREPOSITORY {
public:
    virtual ~ICHUYENXEREPOSITORY() = default;
    virtual bool add(std::unique_ptr<CHUYENXE> chuyenXe) = 0;
    virtual bool contains(
        const std::string& maTaiXe,
        const std::string& maPhuongTien) const = 0;
    virtual const CHUYENXE* findByMaTaiXeVaMaPhuongTien(
        const std::string& maTaiXe,
        const std::string& maPhuongTien) const = 0;
    virtual bool update(
        const std::string& maTaiXe,
        const std::string& maPhuongTien,
        std::unique_ptr<CHUYENXE> chuyenXe) = 0;
    virtual bool remove(
        const std::string& maTaiXe,
        const std::string& maPhuongTien) = 0;
    virtual std::vector<const CHUYENXE*> getAll() const = 0;
};

#endif
