#include "tool.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

void timeToString(time_t t, char* outStr) {
    struct tm* tmInfo = localtime(&t);
    strftime(outStr, 20, "%Y-%m-%d %H:%M:%S", tmInfo);
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}