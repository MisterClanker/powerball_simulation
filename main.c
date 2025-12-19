#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int getIntInput(const char *PROMPT) {
    char line[100];
    char *endPtr;

    printf("%s", PROMPT);
    if (fgets(line, sizeof(line), stdin) == NULL)
        printf("Error reading from stdin\n");

    const long VALUE = strtol(line, &endPtr, 10);

    if (endPtr == line)
        printf("Error reading from stdin (no digits found)\n");
    else if (*endPtr != '\0' && *endPtr != '\n')
        printf("Error reading from stdin (invalid characters)\n");
    else
        return (int)VALUE;
    return EXIT_SUCCESS;
}

int checkEquality(const int *RANDOM_NUMBERS, const int *CHOSEN_NUMBERS, const int CHOSEN_NUMBERS_LENGTH) {
    int counter = 0;

    for (int i = 0; i < CHOSEN_NUMBERS_LENGTH; i++) {
        for (int j = 0; j < CHOSEN_NUMBERS_LENGTH; j++) {
            if (CHOSEN_NUMBERS[i] == RANDOM_NUMBERS[j]) {
                ++counter;
                break;
            }
        }
    }

    return counter;
}

bool checkSameNumber(const int *RANDOM_NUMBERS, const int RANDOM_NUMBERS_LENGTH) {
    for (int i = 0; i < RANDOM_NUMBERS_LENGTH; i++) {
        for (int j = i + 1; j < RANDOM_NUMBERS_LENGTH; j++) {
            if (RANDOM_NUMBERS[i] == RANDOM_NUMBERS[j]) {
                return false;
            }
        }
    }

    return true;
}

void getRandomNumbers(const int WHITE_BALL_NUMBERS, const int MAX_WHITE_BALL_NUMBER, int *randomNumbers) {
    for (int i = 0; i < WHITE_BALL_NUMBERS; i++) {
        const int NUMBER = (rand() % MAX_WHITE_BALL_NUMBER) + 1;
        randomNumbers[i] = NUMBER;
    }
}

void getChoiceNumbers(const int WHITE_BALL_NUMBERS, int *chosenNumbers) {
    for (int i = 0; i < WHITE_BALL_NUMBERS; i++) {
        const int NUMBER = getIntInput("Enter a white ball number (You will enter 5 numbers): ");
        chosenNumbers[i] = NUMBER;
    }
}

void displayNumbers(const int *RANDOM_NUMBERS, const int *CHOSEN_NUMBERS, const int CHOSEN_NUMBERS_LENGTH) {
    printf("\n\n\nRandom numbers: ");
    for (int i = 0; i < CHOSEN_NUMBERS_LENGTH; i++) {
        printf("%d, ", RANDOM_NUMBERS[i]);
    }

    printf("\nChosen numbers: ");
    for (int i = 0; i < CHOSEN_NUMBERS_LENGTH; i++) {
        printf("%d, ", CHOSEN_NUMBERS[i]);
    }
}

int main(void) {
    srand(time(nullptr));

    constexpr int WHITE_BALL_NUMBERS = 5;
    constexpr int MINIMUM_CORRECT_NUMBERS = 4; // How many you need to get correct for simulation end

    int randomNumbers[WHITE_BALL_NUMBERS];
    constexpr int RANDOM_NUMBERS_LENGTH = sizeof(randomNumbers) / sizeof(randomNumbers[0]);

    int chosenNumbers[WHITE_BALL_NUMBERS];
    const int CHOSEN_POWERBALL_NUMBER = getIntInput("Enter a powerball number: ");
    constexpr int CHOSEN_NUMBERS_LENGTH = sizeof(chosenNumbers) / sizeof(chosenNumbers[0]);
    getChoiceNumbers(WHITE_BALL_NUMBERS, chosenNumbers);

    int timesRan = 0;
    int numberOfCorrectNumbers = 0;
    while (numberOfCorrectNumbers < MINIMUM_CORRECT_NUMBERS) {
        constexpr int MAX_WHITE_BALL_NUMBER = 69;
        constexpr int MAX_POWERBALL_NUMBER = 25;

        int randomPowerBallNumber = (rand() % MAX_POWERBALL_NUMBER) + 1;
        getRandomNumbers(WHITE_BALL_NUMBERS, MAX_WHITE_BALL_NUMBER, randomNumbers);

        if (!checkSameNumber(randomNumbers, RANDOM_NUMBERS_LENGTH)) {
            continue;
        }

        numberOfCorrectNumbers = checkEquality(randomNumbers, chosenNumbers, CHOSEN_NUMBERS_LENGTH);
        ++timesRan;

        displayNumbers(randomNumbers, chosenNumbers, CHOSEN_NUMBERS_LENGTH);
        printf("\nTimes ran: %d\n", timesRan);

        if (CHOSEN_POWERBALL_NUMBER == randomPowerBallNumber)
            printf("YOU GOT THE POWERBAAAAAALL!!");

        printf("Correct numbers: %d", numberOfCorrectNumbers);
    }

    return EXIT_SUCCESS;
}