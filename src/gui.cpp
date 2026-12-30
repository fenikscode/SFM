#include    "common/gui.hpp"

void clearAndSet()
{
    std::cout << cas;
}

void drawBoundry()
{
    std::cout << line << std::endl;
}

void drawText(const std::string& msg)
{
    std::cout << std::left << std::setw(SPACING_WIDTH) << "||" <<
    std::setw(GUI_WIDTH-SPACING_WIDTH-SPACING_WIDTH) << msg <<
    std::right << std::setw(SPACING_WIDTH) << "||" << std::endl;
}

void drawFiller(size_t n)
{
    for(size_t i = 0; i <= n; ++i)
    {
        std::cout << std::left << std::setw(SPACING_WIDTH) << "||" <<
        std::setw(GUI_WIDTH-SPACING_WIDTH-SPACING_WIDTH) << "" <<
        std::right << std::setw(SPACING_WIDTH) << "||" << std::endl;
    }
}