#include "Simulator.h"
#include <cmath>
#include <stdexcept>

SimulationResult Simulator::run(AbstractPlant& plant, PIDController& pid,
                                double setpoint, const SimulationConfig& cfg) {
    if (!std::isfinite(setpoint)) throw std::invalid_argument("Setpoint must be finite.");
    if (cfg.mode == SimulationMode::FixedSteps && cfg.steps == 0)
        throw std::invalid_argument("Number of steps must be positive.");
    if (cfg.mode == SimulationMode::UntilTolerance &&
        (!std::isfinite(cfg.tolerance) || cfg.tolerance <= 0.0 ||
         cfg.consecutiveSteps == 0 || cfg.maxSteps == 0))
        throw std::invalid_argument("Invalid tolerance mode settings.");

    plant.reset();
    pid.reset();
    SimulationResult result;
    const std::size_t limit = cfg.mode == SimulationMode::FixedSteps
        ? cfg.steps : cfg.maxSteps;
    std::size_t inTolerance = 0;
    result.rows.reserve(limit);

    for (std::size_t k = 1; k <= limit; ++k) {
        const double control = pid.update(setpoint, plant.currentOutput());
        const double y = plant.step(control);
        const double error = setpoint - y;
        result.rows.push_back({k, setpoint, control, y, error});

        if (cfg.mode == SimulationMode::UntilTolerance) {
            if (std::abs(error) <= cfg.tolerance) {
                ++inTolerance;
                if (inTolerance >= cfg.consecutiveSteps) {
                    result.reachedTolerance = true;
                    break;
                }
            } else {
                inTolerance = 0;
            }
        }
    }
    return result;
}
