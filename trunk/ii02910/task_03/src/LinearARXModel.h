#pragma once
#include "AbstractPlant.h"

/**
 * @brief Model 1.8: Generalized Autoregressive Linear Model (ARX).
 * y(k+1) = a1*y(k) + a2*y(k-1) + b1*u(k) + b2*u(k-1).
 */
class LinearARXModel final : public AbstractPlant {
public:
    struct Parameters { double a1{0.5}, a2{0.3}, b1{1.0}, b2{0.5}; };
    LinearARXModel();
    explicit LinearARXModel(Parameters parameters);
    double step(double control) override;
    void reset() override;
    double currentOutput() const noexcept override;
    std::string description() const override;
private:
    Parameters p_;
    double yCurrent_{0.0}, yPrevious_{0.0}, uPrevious_{0.0};
};
