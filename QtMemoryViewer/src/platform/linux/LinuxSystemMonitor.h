#pragma once

#include "platform/ISystemMonitor.h"

namespace mv::platform {

class LinuxSystemMonitor final : public ISystemMonitor {
public:
    mv::core::SystemSnapshot capture() override;
};

}  // namespace mv::platform
