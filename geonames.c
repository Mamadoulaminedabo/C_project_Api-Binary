#include <stdio.h>
#include <stdlib.h>
#define ERROR_MESSAGE "Nombre d'arguments invalide\n\
Usage: %s <NUMBER OF CITIES>\n\n\
Display a table of the n most populous cities on stdout.\n\
The number of cities must not exceed 5000.\n\n\
If no argument is provided, the program prints this help and exits.\n\n\
Program parameters :\n\n\
  NUMBER OF CITIES        Number of cities to print (1..5000)\n"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, ERROR_MESSAGE, argv[0]);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
