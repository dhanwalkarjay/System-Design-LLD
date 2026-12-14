#pragma once

class IPayment {
public:
    virtual ~IPayment() = default;

    virtual bool initiatePayment(
        double amountDue,
        double cashTendered,
        double& changeDue
    ) = 0;
};
