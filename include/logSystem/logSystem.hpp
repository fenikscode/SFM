#pragma once

#include    <iostream>
#include    <syslog.h>
#include    "common/dataset.hpp"

void logSys(logLevel level, const std::string& msg);
void logSysError(int err);