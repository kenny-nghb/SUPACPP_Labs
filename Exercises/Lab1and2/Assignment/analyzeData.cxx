#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "customFunctions.h"

namespace {

void printMenu() {
    std::cout << "\nChoose an option:" << std::endl;
    std::cout << "  1) Print N lines of data" << std::endl;
    std::cout << "  2) Print the magnitude of every data point" << std::endl;
    std::cout << "  3) Fit a straight line (least squares) and compute chi^2/NDOF" << std::endl;
    std::cout << "  4) Print x^round(y) for each data point (recursion)" << std::endl;
    std::cout << "Choice (1/2/3/4): ";
}

// Prompt until the user picks a valid option. Returns 0 if input ends.
int readMenuChoice() {
    while (true) {
        printMenu();
        int choice;
        if (!(std::cin >> choice)) {
            return 0;
        }
        if (choice >= 1 && choice <= 4) {
            return choice;
        }
        std::cerr << "Error: Unknown option " << choice << std::endl;
    }
}

// Ask a yes/no question until the user answers y or n. Returns false if input ends.
bool askYesNo(const std::string& question) {
    while (true) {
        std::cout << question << " (y/n): ";
        std::string answer;
        if (!(std::cin >> answer)) {
            return false;
        }
        if (answer == "y" || answer == "Y") {
            return true;
        }
        if (answer == "n" || answer == "N") {
            return false;
        }
        std::cout << "Please answer y or n." << std::endl;
    }
}

// Run the chosen action, show its output in the terminal, and save it to its own file.
void performAction(int choice, const std::vector<DataPoint>& data, const std::string& inputfile) {
    std::ostringstream output;
    std::string filename;
    int status = 0;

    switch (choice) {
        case 1: {
            int n;
            std::cout << "N: ";
            if (!(std::cin >> n)) {
                std::cerr << "Error: Invalid input" << std::endl;
                return;
            }
            status = printNDataPoints(output, data, n);
            filename = "first_" + std::to_string(n) + "_data_points.txt";
            break;
        }
        case 2:
            status = printMagnitudes(output, data);
            filename = "magnitudes.txt";
            break;
        case 3:
            status = fitStraightLine(output, inputfile, "../error2D_float.txt");
            filename = "straight_line_fit.txt";
            break;
        case 4:
            status = printPowers(output, data);
            filename = "x_to_round_y_powers.txt";
            break;
    }

    if (status != 0) {
        return; // the step has already reported its error
    }

    std::cout << output.str();
    if (saveOutput(output, filename)) {
        print(std::cout, "Saved to", filename);
    }
}

}

int main() {
    std::string inputfile = "../input2D_float.txt";
    std::vector<DataPoint> data = readDataPoints(inputfile);
    if (data.empty()) {
        std::cerr << "No data loaded from " << inputfile << std::endl;
        return -1;
    }

    std::cout << "Data analysis program initialized :^)" << std::endl;

    bool running = true;
    while (running) {
        int choice = readMenuChoice();
        if (choice == 0) {
            break; // input ended
        }

        performAction(choice, data, inputfile);
        running = askYesNo("\nPerform another action?");
    }

    std::cout << "Laters!" << std::endl;
    return 0;
}
