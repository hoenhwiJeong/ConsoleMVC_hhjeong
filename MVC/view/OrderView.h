#pragma once
#include <string>
#include <vector>
#include "../model/Order.h"
#include "../model/Sample.h"

class OrderView {
public:
    static int         showMenu();
    static Order       inputNewOrder(const std::vector<Sample>& samples);
    static std::string selectOrderId(const std::vector<Order>& orders);
    static void        showOrderList(const std::vector<Order>& orders);
    static void        showApprovalResult(const std::string& orderId, bool approved, const std::string& reason);
    static void        showReleaseResult(const std::string& orderId);
};
