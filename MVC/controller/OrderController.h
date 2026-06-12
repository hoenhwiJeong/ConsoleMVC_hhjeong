#pragma once
#include <vector>
#include <queue>
#include <string>
#include "../model/Order.h"
#include "../model/Sample.h"

class SampleController;

class OrderController {
public:
    explicit OrderController(SampleController& sampleCtrl);

    void run();
    void runApproval();
    void runRelease();
    void runMonitor();
    void runProductionLine();

private:
    SampleController&   sampleCtrl_;
    std::vector<Order>  orders_;
    std::queue<std::string> productionQueue_;
    int                 orderSeq_ = 0;

    std::string         generateOrderId() const;
    Order*              findOrder(const std::string& orderId);
    std::vector<Order>  filterByStatus(OrderStatus status) const;
    void                approve(Order& order);
    void                reject(Order& order);
    void                enqueueProduction(const std::string& orderId);
    void                showMonitorStats() const;
};
