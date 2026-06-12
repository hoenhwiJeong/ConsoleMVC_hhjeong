#include "OrderController.h"
#include "SampleController.h"
#include "../view/OrderView.h"
#include "../view/MainView.h"
#include <iostream>
#include <cmath>
#include <chrono>
#include <iomanip>
#include <sstream>

OrderController::OrderController(SampleController& sampleCtrl)
    : sampleCtrl_(sampleCtrl) {}

// ── 주문 접수 ───────────────────────────────────────────────────

void OrderController::run() {
    auto samples = sampleCtrl_.getAllSamples();
    Order o = OrderView::inputNewOrder(samples);

    if (!sampleCtrl_.findById(o.sampleId)) {
        MainView::showError("존재하지 않는 시료 ID입니다.");
        return;
    }
    o.orderId = generateOrderId();
    orders_.push_back(o);
    std::cout << "[접수] 주문번호: " << o.orderId << " 상태: RESERVED\n";
}

// ── 주문 승인/거절 ──────────────────────────────────────────────

void OrderController::runApproval() {
    auto reserved = filterByStatus(OrderStatus::RESERVED);
    if (reserved.empty()) {
        std::cout << "승인 대기 중인 주문이 없습니다.\n";
        return;
    }
    OrderView::showOrderList(reserved);
    std::cout << "주문 ID 입력 (승인:A/거절:R 앞에 붙이기, 예: A ORD-...): ";

    char action;
    std::string oid;
    std::cin >> action >> oid;
    std::cin.ignore(1000, '\n');

    Order* order = findOrder(oid);
    if (!order) { MainView::showError("주문을 찾을 수 없습니다."); return; }

    if (action == 'A' || action == 'a') {
        approve(*order);
    } else {
        reject(*order);
        OrderView::showApprovalResult(oid, false, "");
    }
}

// ── 출고 처리 ───────────────────────────────────────────────────

void OrderController::runRelease() {
    auto confirmed = filterByStatus(OrderStatus::CONFIRMED);
    if (confirmed.empty()) {
        std::cout << "출고 가능한 주문이 없습니다.\n";
        return;
    }
    std::string oid = OrderView::selectOrderId(confirmed);
    Order* order = findOrder(oid);
    if (!order || order->status != OrderStatus::CONFIRMED) {
        MainView::showError("출고 불가 주문입니다.");
        return;
    }
    order->status = OrderStatus::RELEASED;
    sampleCtrl_.updateStock(order->sampleId, -order->quantity);
    OrderView::showReleaseResult(oid);
}

// ── 모니터링 ────────────────────────────────────────────────────

void OrderController::runMonitor() {
    showMonitorStats();
}

// ── 생산라인 현황 ────────────────────────────────────────────────

void OrderController::runProductionLine() {
    std::cout << "\n--- 생산라인 현황 ---\n";

    auto producing = filterByStatus(OrderStatus::PRODUCING);
    if (producing.empty()) {
        std::cout << "현재 생산 중인 주문이 없습니다.\n";
    } else {
        std::cout << "[생산 중]\n";
        OrderView::showOrderList(producing);
    }

    std::cout << "\n[생산 대기 큐 (FIFO)]\n";
    if (productionQueue_.empty()) {
        std::cout << "대기 주문 없음\n";
    } else {
        auto q = productionQueue_;
        int seq = 1;
        while (!q.empty()) {
            std::cout << "  " << seq++ << ". " << q.front() << "\n";
            q.pop();
        }
    }
}

// ── private 헬퍼 ─────────────────────────────────────────────────

std::string OrderController::generateOrderId() const {
    auto now = std::chrono::system_clock::now();
    auto tt  = std::chrono::system_clock::to_time_t(now);
    std::tm tm_info;
#ifdef _WIN32
    localtime_s(&tm_info, &tt);
#else
    localtime_r(&tt, &tm_info);
#endif
    std::ostringstream oss;
    oss << "ORD-"
        << std::put_time(&tm_info, "%Y%m%d")
        << "-" << std::setw(4) << std::setfill('0') << (orderSeq_ + 1);
    const_cast<OrderController*>(this)->orderSeq_++;
    return oss.str();
}

Order* OrderController::findOrder(const std::string& orderId) {
    for (auto& o : orders_)
        if (o.orderId == orderId) return &o;
    return nullptr;
}

std::vector<Order> OrderController::filterByStatus(OrderStatus status) const {
    std::vector<Order> result;
    for (const auto& o : orders_)
        if (o.status == status) result.push_back(o);
    return result;
}

void OrderController::approve(Order& order) {
    const Sample* sample = sampleCtrl_.findById(order.sampleId);
    if (!sample) { MainView::showError("시료 정보 없음"); return; }

    int shortage = order.quantity - sample->stock;
    if (shortage <= 0) {
        order.status = OrderStatus::CONFIRMED;
        OrderView::showApprovalResult(order.orderId, true, "재고 충분 -> CONFIRMED");
    } else {
        order.status = OrderStatus::PRODUCING;
        enqueueProduction(order.orderId);

        int actualProduction = static_cast<int>(
            std::ceil(shortage / (sample->yieldRate * 0.9)));
        double totalTime = sample->avgProductionTime * actualProduction;

        std::cout << "[생산등록] 부족분: " << shortage
                  << "ea, 실생산량: " << actualProduction
                  << "ea, 예상시간: " << totalTime << "min\n";
        OrderView::showApprovalResult(order.orderId, true, "재고 부족 -> PRODUCING");
    }
}

void OrderController::reject(Order& order) {
    order.status = OrderStatus::REJECTED;
}

void OrderController::enqueueProduction(const std::string& orderId) {
    productionQueue_.push(orderId);
}

void OrderController::showMonitorStats() const {
    std::cout << "\n========== 모니터링 현황 ==========\n";

    int reserved = 0, producing = 0, confirmed = 0, released = 0;
    for (const auto& o : orders_) {
        switch (o.status) {
        case OrderStatus::RESERVED:  reserved++;  break;
        case OrderStatus::PRODUCING: producing++; break;
        case OrderStatus::CONFIRMED: confirmed++; break;
        case OrderStatus::RELEASED:  released++;  break;
        default: break;
        }
    }
    std::cout << "  RESERVED  : " << reserved  << "건\n";
    std::cout << "  PRODUCING : " << producing << "건\n";
    std::cout << "  CONFIRMED : " << confirmed << "건\n";
    std::cout << "  RELEASED  : " << released  << "건\n";

    std::cout << "\n--- 시료별 재고 상태 ---\n";
    for (const auto& s : sampleCtrl_.getAllSamples()) {
        int confirmedQty = 0;
        for (const auto& o : orders_)
            if (o.sampleId == s.id && o.status == OrderStatus::CONFIRMED)
                confirmedQty += o.quantity;

        std::string stockStatus;
        if (s.stock == 0)                    stockStatus = "고갈";
        else if (s.stock < confirmedQty)     stockStatus = "부족";
        else                                 stockStatus = "여유";

        std::cout << "  " << s.id << " " << s.name
                  << " | 재고: " << s.stock << "ea"
                  << " [" << stockStatus << "]\n";
    }
    std::cout << "===================================\n";
}
