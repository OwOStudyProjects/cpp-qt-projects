#pragma once

#include <QtCore/QString>

namespace mv::platform {

struct OptimizationResult {
    bool success = false;
    QString message;
};

class IMemoryOptimizer {
public:
    virtual ~IMemoryOptimizer() = default;
    virtual OptimizationResult optimize() = 0;
};

}  // namespace mv::platform
