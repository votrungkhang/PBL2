#ifndef FILECHUYENXE_H
#define FILECHUYENXE_H

#include "IFileChuyenXe.h"

class FILECHUYENXE : public IFILECHUYENXE {
public:
    explicit FILECHUYENXE(const std::string& nameFile);
    bool save(ICHUYENXEREPOSITORY& chuyenXeRepository) override;
    bool read(
        ICHUYENXEREPOSITORY& chuyenXeRepository,
        IBUUKIENREPOSITORY& buuKienRepository) override;
};

#endif
