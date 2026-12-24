#pragma once

#include    <iostream>
#include    "common/dataset.hpp"

void logSys(logLevel level, const std::string& msg);
void logSysError(int err);
std::string runCommand(const std::string& command);