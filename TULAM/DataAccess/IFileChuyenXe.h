#ifndef IFILECHUYENXE_H
#define IFILECHUYENXE_H

#include "../Business/IBuuKienRepository.h"
#include "../Business/IChuyenXeRepository.h"

class IFILECHUYENXE {
protected:
    std::string nameFile;

public:
    explicit IFILECHUYENXE(const std::string& nameFile)
        : nameFile(nameFile) {}
    virtual ~IFILECHUYENXE() = default;
    virtual bool save(ICHUYENXEREPOSITORY& chuyenXeRepository) = 0;
    virtual bool read(
        ICHUYENXEREPOSITORY& chuyenXeRepository,
        IBUUKIENREPOSITORY& buuKienRepository) = 0;
};

#endif
