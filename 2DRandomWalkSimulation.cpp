#include <iostream> 
#include <vector>
#include <random>
#include <iomanip>

struct Stats {
    int N = 0, E = 0, S = 0, W = 0;
    long long int movementCount= 0;
    int failedMovementCount = 0;
    int success = 0;

};

int cupCoordinate(std::vector<std::vector<int>>& grid, int arraySize, std::mt19937& rng, std::uniform_int_distribution<int>& cupRNG);
void ballMovement(std::vector<std::vector<int>>& grid, int arraySize, std::mt19937& rng, std::uniform_int_distribution<int>& movementRNG, int& ballLocation, Stats& stats);
void statLog(Stats& stats, int menu, int loops);

int main() {
    Stats stats;

    // basic list of essential tracking
    int cupLocation; // where cup spawns
    int ballLocation; // ball spawn + movement pattern
    int arraySize; // array^2

    int menu; // 1 until complete, 2 set number of times 
    bool rolling = true; // #1
    int loops = 0;
    int maxSteps;

    // create a grid out of a VLA
    std::cout << "\nWhat is the size of the array? (x^2)\n";
    std::cin >> arraySize;
    std::vector<std::vector<int>> grid(arraySize, std::vector<int>(arraySize, 0));

    std::cout << "Roll until complete or set number of times? (1 or 2)\n";
    std::cin >> menu;
    
    if (menu == 2) {
        std::cout << "How many loops?\n";
        std::cin >> loops;
        std::cout << "How many steps per run?\n";
        std::cin >> maxSteps;
    }

    // Ball always spawns in the dead center of grid
    ballLocation = (arraySize/2)*arraySize + arraySize/2;

    // generate RNG variables, random cup spawn, random directional movement
    std::mt19937 rng(time(0));
    std::uniform_int_distribution<int> cupRNG(0, std::pow(arraySize, 2)-1);
    std::uniform_int_distribution<int> movementRNG(0, 3); // 0N, 1E, 2S, 3W

    cupLocation = cupCoordinate(grid, arraySize, rng, cupRNG);

    if (menu == 1) {
        while(rolling) {
            ballMovement(grid, arraySize, rng, movementRNG, ballLocation, stats);

            if (ballLocation == cupLocation) {
                stats.success++;
                rolling = false;
            }
        }
    }

    else if (menu == 2) {
        for (int i = 0; i < loops; i++) {
            ballLocation = (arraySize/2)*arraySize + arraySize/2;

            for (int steps = 0; steps < maxSteps; steps++) {
                ballMovement(grid, arraySize, rng, movementRNG, ballLocation, stats);

                if (ballLocation == cupLocation) {
                    stats.success++;
                    break;
                }
            }
        }
    }

    statLog(stats, menu, loops);

}

int cupCoordinate(std::vector<std::vector<int>>& grid, int arraySize, std::mt19937& rng, std::uniform_int_distribution<int>& cupRNG) {
    // index the cup location in the array but return the number within the grid itself ie: 54 = row 7 column 6
    int cupLocation = cupRNG(rng);
    int XCoordinate = cupLocation/arraySize;
    int YCoordinate = cupLocation%arraySize;

    // cup CANNOT spawn on ball, chance of 1/arraySize^2;
    while (grid[XCoordinate][YCoordinate] == ((arraySize/2)*arraySize + arraySize/2)) {
        cupLocation = cupRNG(rng);

        XCoordinate = cupLocation/arraySize;
        YCoordinate = cupLocation%arraySize;
    }
    
    // mark array
    grid[XCoordinate][YCoordinate] = 1;

    std::cout << "The cup is in spot number " << cupLocation << "\nR: " << XCoordinate << " C: " << YCoordinate << "\n";

    return cupLocation;

}

void ballMovement(std::vector<std::vector<int>>& grid, int arraySize, std::mt19937& rng, std::uniform_int_distribution<int>& movementRNG, int& ballLocation, Stats& stats) {
    int direction = movementRNG(rng);
    int XCoordinate = ballLocation/arraySize;
    int YCoordinate = ballLocation%arraySize;

    if (direction == 0 && XCoordinate - 1 >= 0) {
        XCoordinate--;
        ballLocation = (XCoordinate*arraySize)+YCoordinate;
        stats.N++;
    }
    else if (direction == 1 && YCoordinate + 1 < arraySize) {
        YCoordinate++;
        ballLocation = (XCoordinate*arraySize)+YCoordinate;
        stats.E++;
    }
    else if (direction == 2 && XCoordinate + 1 < arraySize) {
        XCoordinate++;
        ballLocation = (XCoordinate*arraySize)+YCoordinate;
        stats.S++;
    }
    else if (direction == 3 && YCoordinate - 1 >= 0) {
        YCoordinate--;
        ballLocation = (XCoordinate*arraySize)+YCoordinate;
        stats.W++;
    }
    else {
        stats.failedMovementCount++;
    }

}

void statLog(Stats& stats, int menu, int loops) {

    
    std::cout << "\nTOTAL RUN-TIME STATS: \n";
    std::cout << "N: " << stats.N << "\n";
    std::cout << "E: " << stats.E << "\n";
    std::cout << "S: " << stats.S << "\n";
    std::cout << "W: " << stats.W << "\n";
    
    stats.movementCount = stats.N + stats.E + stats.S + stats.W;
    long double successRate = (double)stats.success/loops;
    long long int netMovementCount = stats.movementCount - stats.failedMovementCount;

    std::cout << "\nTotal movements: " << stats.movementCount << "\n";
    std::cout << "Failed movements: " << stats.failedMovementCount << "\n";
    std::cout << "Successful movements: " << stats.success << "\n";

    if (menu == 2) {
        std::cout << "\nSuccess rate of " << successRate << "%" << " or " << stats.success << "/" << loops << "\n";
    }
    std::cout << "Non-Wasted movements " << netMovementCount << "\n";

}