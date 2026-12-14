#pragma once

/**
 * @brief Discrete incremental PID controller with actuator limits and anti-windup.
 *
 * du(k)=Kp*(e(k)-e(k-1))+Ki*e(k)*dt+
 *       Kd/dt*(e(k)-2e(k-1)+e(k-2)); u(k)=clamp(u(k-1)+du(k)).
 */
class PIDController {
public:
    struct Parameters {
        double kp{0.8}, ki{0.2}, kd{0.01}, dt{0.1};
        double outputMin{-10.0}, outputMax{10.0};
    };
    PIDController();
    explicit PIDController(Parameters parameters);
    double update(double setpoint, double measuredValue);
    void reset();
    double output() const noexcept;
    const Parameters& parameters() const noexcept;
private:
    Parameters p_;
    double previousError_{0.0}, secondPreviousError_{0.0}, output_{0.0};
};
