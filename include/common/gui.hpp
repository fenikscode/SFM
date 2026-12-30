#pragma once

#include    "common/common.hpp"
#include    "common/dataset.hpp"

#define     GUI_WIDTH           75
#define     SPACING_WIDTH       5

const std::string line(GUI_WIDTH, '=');
const std::string cas("\033[2J\033[H");   //clearAndSet

void clearAndSet();
void drawBoundry();
void drawText(const std::string& msg);
void drawFiller(size_t n);