#include "LinkedListChuyenXeRepository.h"

#include <utility>

LINKEDLISTCHUYENXEREPOSITORY::Node::Node(
    std::unique_ptr<CHUYENXE> chuyenXe)
    : data(std::move(chuyenXe)), next(nullptr) {}

LINKEDLISTCHUYENXEREPOSITORY::LINKEDLISTCHUYENXEREPOSITORY()
    : head(nullptr), tail(nullptr) {}

LINKEDLISTCHUYENXEREPOSITORY::~LINKEDLISTCHUYENXEREPOSITORY() {
    while (head != nullptr) {
        Node* node = head;
        head = head->next;
        delete node;
    }
}

bool LINKEDLISTCHUYENXEREPOSITORY::add(
    std::unique_ptr<CHUYENXE> chuyenXe) {
    if (!chuyenXe) {
        return false;
    }

    Node* nodeMoi = new Node(std::move(chuyenXe));
    if (head == nullptr) {
        head = nodeMoi;
        tail = nodeMoi;
    } else {
        tail->next = nodeMoi;
        tail = nodeMoi;
    }

    return true;
}

bool LINKEDLISTCHUYENXEREPOSITORY::contains(
    const std::string& maTaiXe,
    const std::string& maPhuongTien) const {
    return findByMaTaiXeVaMaPhuongTien(maTaiXe, maPhuongTien) != nullptr;
}

const CHUYENXE*
LINKEDLISTCHUYENXEREPOSITORY::findByMaTaiXeVaMaPhuongTien(
    const std::string& maTaiXe,
    const std::string& maPhuongTien) const {
    for (const Node* current = head;
         current != nullptr;
         current = current->next) {
        if (current->data->GetMaTaiXe() == maTaiXe
            && current->data->GetMaPhuongTien() == maPhuongTien) {
            return current->data.get();
        }
    }
    return nullptr;
}

bool LINKEDLISTCHUYENXEREPOSITORY::update(
    const std::string& maTaiXe,
    const std::string& maPhuongTien,
    std::unique_ptr<CHUYENXE> chuyenXe) {
    if (!chuyenXe
        || chuyenXe->GetMaTaiXe() != maTaiXe
        || chuyenXe->GetMaPhuongTien() != maPhuongTien) {
        return false;
    }

    for (Node* current = head;
         current != nullptr;
         current = current->next) {
        if (current->data->GetMaTaiXe() == maTaiXe
            && current->data->GetMaPhuongTien() == maPhuongTien) {
            current->data = std::move(chuyenXe);
            return true;
        }
    }
    return false;
}

bool LINKEDLISTCHUYENXEREPOSITORY::remove(
    const std::string& maTaiXe,
    const std::string& maPhuongTien) {
    Node* previous = nullptr;
    Node* current = head;

    while (current != nullptr) {
        if (current->data->GetMaTaiXe() == maTaiXe
            && current->data->GetMaPhuongTien() == maPhuongTien) {
            if (previous == nullptr) {
                head = current->next;
            } else {
                previous->next = current->next;
            }

            if (tail == current) {
                tail = previous;
            }

            delete current;
            return true;
        }

        previous = current;
        current = current->next;
    }
    return false;
}

std::vector<const CHUYENXE*>
LINKEDLISTCHUYENXEREPOSITORY::getAll() const {
    std::vector<const CHUYENXE*> result;
    for (const Node* current = head;
         current != nullptr;
         current = current->next) {
        result.push_back(current->data.get());
    }
    return result;
}

