#ifndef LINKEDLISTCHUYENXEREPOSITORY_H
#define LINKEDLISTCHUYENXEREPOSITORY_H

#include "../Business/IChuyenXeRepository.h"

class LINKEDLISTCHUYENXEREPOSITORY : public ICHUYENXEREPOSITORY {
private:
    struct Node {
        std::unique_ptr<CHUYENXE> data;
        Node* next;

        explicit Node(std::unique_ptr<CHUYENXE> chuyenXe);
    };

    Node* head;
    Node* tail;

public:
    LINKEDLISTCHUYENXEREPOSITORY();
    ~LINKEDLISTCHUYENXEREPOSITORY() override;
    LINKEDLISTCHUYENXEREPOSITORY(
        const LINKEDLISTCHUYENXEREPOSITORY&) = delete;
    LINKEDLISTCHUYENXEREPOSITORY& operator=(
        const LINKEDLISTCHUYENXEREPOSITORY&) = delete;

    bool add(std::unique_ptr<CHUYENXE> chuyenXe) override;
    bool contains(
        const std::string& maTaiXe,
        const std::string& maPhuongTien) const override;
    const CHUYENXE* findByMaTaiXeVaMaPhuongTien(
        const std::string& maTaiXe,
        const std::string& maPhuongTien) const override;
    bool update(
        const std::string& maTaiXe,
        const std::string& maPhuongTien,
        std::unique_ptr<CHUYENXE> chuyenXe) override;
    bool remove(
        const std::string& maTaiXe,
        const std::string& maPhuongTien) override;
    std::vector<const CHUYENXE*> getAll() const override;
};

#endif
