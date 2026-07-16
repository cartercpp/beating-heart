#include <iostream>
#include <format>
#include <chrono>
#include <thread>
#include <stop_token>
#include <cmath>

int main()
{
    constexpr int rows = 70,
                  columns = 140;

    constexpr double minScale = 0.8,
                     maxScale = 1.2,
                     increaseCoeff = 1.01,
                     decreaseCoeff = 0.99;
    double scale = minScale;
    bool increasing = true;

    constexpr double minX = -16 * maxScale,
                     maxX = 16 * maxScale,
                     minY = -17 * maxScale,
                     maxY = 12 * maxScale;

    char grid[rows][columns];

    auto resetGrid = [&grid]()
    {
        for (int row = 0; row < rows; ++row)
            for (int column = 0; column < columns; ++column)
                grid[row][column] = ' ';
    };

    auto moveCursor = [](int row, int column)
    {
        std::cout << std::format("\033[{};{}H", row + 1, column + 1);
    };

    std::cout << "\033[2J"; // clear console
    std::cout << "\033[?25l"; // turn off console
    std::cout << "\033[31m"; // set text color to red

    std::jthread thr{[&](std::stop_token st)
    {
        while (!st.stop_requested())
        {
            resetGrid();

            for (double tValue = 0; tValue < 3.14159 * 2; tValue += 0.01)
            {
                const double xValue = scale * 16 * std::pow(std::sin(tValue), 3),
                             yValue = scale * 13 * std::cos(tValue) - 5 * std::cos(2 * tValue) - 2 * std::cos(3 * tValue)
                                      - std::cos(4 * tValue);

                const int row = rows - 1 - static_cast<int>((yValue - minY) / (maxY - minY) * (rows - 1)),
                          column = static_cast<int>((xValue - minX) / (maxX - minX) * (columns - 1));

                grid[row][column] = 'o';
            }

            moveCursor(0, 0);
            for (int row = 0; row < rows; ++row)
            {
                for (int column = 0; column < columns; ++column)
                    std::cout << grid[row][column];

                std::cout << '\n';
            }

            if (increasing)
            {
                if (scale * increaseCoeff <= maxScale)
                    scale *= increaseCoeff;
                else
                {
                    scale *= decreaseCoeff;
                    increasing = false;
                }
            }
            else
            {
                if (scale * decreaseCoeff >= minScale)
                    scale *= decreaseCoeff;
                else
                {
                    scale *= increaseCoeff;
                    increasing = true;
                }
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(12));
        }
    }};
    std::cin.get();

    std::cout << "\033[0m"; // restore color
    std::cout << "\033[?25h"; // restore cursor
}