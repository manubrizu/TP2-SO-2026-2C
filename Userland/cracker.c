#include <cracker.h>

static uint64_t hash(const unsigned char * str);
static uint64_t readRdtsc(void);
static void initializeAttempt(char * attempt, uint32_t length);
static int incrementAttempt(char * attempt, uint32_t length);

static uint64_t hash(const unsigned char * str) {
    uint64_t value = 5381;
    int c;

    while ((c = *str++)) {
        value = ((value << 5) + value) + (uint64_t)c;
    }

    return value;
}

static uint64_t readRdtsc(void) {
    uint32_t low;
    uint32_t high;

    __asm__ volatile (
        "rdtsc"
        : "=a"(low), "=d"(high)
    );

    return ((uint64_t)high << 32) | low;
}

static uint64_t calibrateCyclesPerSecond(void) {
    RTC time;
    uint8_t currentSecond;

    sys_get_time(&time);
    currentSecond = time.seconds;

    while (time.seconds == currentSecond) {
        sys_get_time(&time);
    }

    currentSecond = time.seconds;
    uint64_t startCycles = readRdtsc();

    while (time.seconds == currentSecond) {
        sys_get_time(&time);
    }

    return readRdtsc() - startCycles;
}

static void printElapsedSeconds(uint64_t elapsedCycles, uint64_t cyclesPerSecond) {
    char secondsStr[32];
    char hundredthsStr[32];

    if (cyclesPerSecond == 0) {
        printf("[TIME] Unable to calculate elapsed time.\n");
        return;
    }

    uint64_t seconds = elapsedCycles / cyclesPerSecond;
    uint64_t remainingCycles = elapsedCycles % cyclesPerSecond;
    uint64_t hundredths = (remainingCycles * 100) / cyclesPerSecond;

    intToStr(seconds, secondsStr);
    intToStr(hundredths, hundredthsStr);

    printf("[TIME] Elapsed time: ");
    printf(secondsStr);
    putChar('.');

    if (hundredths < 10) {
        putChar('0');
    }

    printf(hundredthsStr);
    printf(" seconds\n");
}

static void initializeAttempt(char * attempt, uint32_t length) {
    for (uint32_t i = 0; i < length; i++) {
        attempt[i] = 'a';
    }

    attempt[length] = '\0';
}

static int incrementAttempt(char * attempt, uint32_t length) {
    int position = (int)length - 1;

    while (position >= 0) {
        if (attempt[position] < 'z') {
            attempt[position]++;
            return 1;
        }

        attempt[position] = 'a';
        position--;
    }

    return 0;
}

void runCracker(void) {
    char attempt[MAX_SUPPORTED_KEY_LENGTH + 1];
    uint64_t cyclesPerSecond = calibrateCyclesPerSecond();

    printf("Starting brute force using continuous kernel hash reads...\n");

    uint64_t startCycles = readRdtsc();

    for (uint32_t length = 1; length <= MAX_SUPPORTED_KEY_LENGTH; length++) {
        initializeAttempt(attempt, length);

        while (1) {
            uint64_t targetHash = sys_get_target_hash();

            if (hash((const unsigned char *)attempt) == targetHash) {
                uint64_t elapsedCycles = readRdtsc() - startCycles;

                printf("\n[SUCCESS] Key found: ");
                printf(attempt);
                putChar('\n');

                printElapsedSeconds(elapsedCycles, cyclesPerSecond);

                printf("Press any key to return to menu.\n");
                getChar();
                return;
            }

            if (!incrementAttempt(attempt, length)) {
                break;
            }
        }
    }

    uint64_t elapsedCycles = readRdtsc() - startCycles;

    printf("\nSearch limit reached. Key not found up to supported length.\n");
    printElapsedSeconds(elapsedCycles, cyclesPerSecond);
    printf("Press any key to return to menu.\n");
    getChar();
}

void crackerMenu(void) {
    char option;
    char hexBuffer[32];
    int hasHash = 0;

    while (1) {
        clearScreen();

        printf("\n===================================\n");
        printf("       KERNEL CRACKER MENU         \n");
        printf("===================================\n");
        printf(" 1. Set Target Hash\n");
        printf(" 2. Run Cracker (Fuerza Bruta)\n");
        printf(" 3. Exit\n");
        printf("-----------------------------------\n");
        printf("Choose an option: ");

        option = getChar();
        putChar(option);
        printf("\n\n");

        switch (option) {
            case '1':
                printf("Enter target hash in hex (e.g., 0x31104980CD): ");
                readLine(hexBuffer, 32); 
                
                uint64_t target = hexToUint64(hexBuffer);
                if (target == 0) {
                    printf("\nError: Invalid hex hash.\n");
                    printf("Press any key to return to menu.\n");
                    getChar();
                    hasHash = 0;
                } else {
                    sys_set_target_hash(target);
                    printf("\n[OK] Target hash stored securely in Kernel.\n");
                    printf("Press any key to return to menu.\n");
                    getChar();
                    hasHash = 1;
                }
                break;

            case '2':
                if (!hasHash) {
                    printf("Error: Please set a target hash first (Option 1).\n");
                    printf("Press any key to return to menu.\n");
                    getChar();
                    break;
                }

                runCracker();
                break;

            case '3':
                printf("Exit\n");
                printf("Press q to return to shell.\n");
                char exitKey = 0;
                while (exitKey != 'q') {
                    exitKey = getChar();
                }
                clearScreen();
                return;

            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }
}