#pragma once

#include "../Interfaces/Payment.cpp"

#include <cmath>

class CashPayment : public IPayment {
public:
    bool initiatePayment(
        double amountDue,
        double cashTendered,
        double& changeDue
    ) override {
        changeDue = 0.0;
        if (!std::isfinite(amountDue) ||
            !std::isfinite(cashTendered) ||
            amountDue <= 0.0 ||
            cashTendered < amountDue) {
            return false;
        }

        changeDue = cashTendered - amountDue;
        return true;
    }
};