#pragma once

#include "core/models/SystemSnapshot.h"

namespace mv::platform {

class ISystemMonitor {
public:
    virtual ~ISystemMonitor() = default;
    virtual mv::core::SystemSnapshot capture() = 0;
};

}  // namespace mv::platform
