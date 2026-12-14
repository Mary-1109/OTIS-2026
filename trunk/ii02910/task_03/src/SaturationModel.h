#pragma once
#include "AbstractPlant.h"

/**
 * @brief Model 2.2: actuator saturation non-linearity.
 * y(k+1) = a*y(k) + b*sat(u(k)); sat(u) clips u to [uMin, uMax].
 */
class SaturationModel final : public AbstractPlant {
public:
    struct Parameters { double a{0.9}, b{1.0}, uMin{-1.0}, uMax{1.0}; };
    SaturationModel();
    explicit SaturationModel(Parameters parameters);
    double step(double control) override;
    void reset() override;
    double currentOutput() const noexcept override;
    std::string description() const override;
private:
    Parameters p_;
    double yCurrent_{0.0};
    double saturate(double value) const;
};
