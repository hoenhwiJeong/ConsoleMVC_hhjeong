#include "OrderView.h"
#include <iostream>
#include <iomanip>
#include <limits>

int OrderView::showMenu() {
    std::cout << "\n--- 주문 관리 ---\n";
    std::cout << "  1. 주문 목록 조회\n";
    std::cout << "  0. 뒤로\n";
    std::cout << "선택: ";
    int choice = 0;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return choice;
}

Order OrderView::inputNewOrder(const std::vector<Sample>& samples) {
    Order o;
    std::cout << "\n[새 주문 접수]\n";
    std::cout << "시료 ID: ";
    std::getline(std::cin, o.sampleId);
    std::cout << "고객명: ";
    std::getline(std::cin, o.customerName);
    std::cout << "주문 수량: ";
    std::cin >> o.quantity;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    o.status = OrderStatus::RESERVED;
    return o;
}

std::string OrderView::selectOrderId(const std::vector<Order>& orders) {
    showOrderList(orders);
    std::cout << "처리할 주문 ID: ";
    std::string id;
    std::getline(std::cin, id);
    return id;
}

void OrderView::showOrderList(const std::vector<Order>& orders) {
    if (orders.empty()) {
        std::cout << "주문이 없습니다.\n";
        return;
    }
    std::cout << "\n" << std::string(80, '-') << "\n";
    std::cout << std::left
              << std::setw(22) << "주문번호"
              << std::setw(10) << "시료ID"
              << std::setw(16) << "고객명"
              << std::setw(8)  << "수량"
              << std::setw(12) << "상태"
              << "\n";
    std::cout << std::string(80, '-') << "\n";
    for (const auto& o : orders) {
        std::cout << std::left
                  << std::setw(22) << o.orderId
                  << std::setw(10) << o.sampleId
                  << std::setw(16) << o.customerName
                  << std::setw(8)  << o.quantity
                  << std::setw(12) << statusToString(o.status)
                  << "\n";
    }
    std::cout << std::string(80, '-') << "\n";
    std::cout << "총 " << orders.size() << "건\n";
}

void OrderView::showApprovalResult(const std::string& orderId, bool approved, const std::string& reason) {
    if (approved)
        std::cout << "[승인] 주문 " << orderId << " 승인 완료 (" << reason << ")\n";
    else
        std::cout << "[거절] 주문 " << orderId << " 거절 완료\n";
}

void OrderView::showReleaseResult(const std::string& orderId) {
    std::cout << "[출고] 주문 " << orderId << " 출고 완료\n";
}
