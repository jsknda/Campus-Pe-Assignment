// pointer_basics.c
// Demonstrates basic pointer usage in C.

#include <stdio.h>

int main() {
    // Create an integer variable called port with value 80
    int port = 80;

    // Create a pointer that stores the address of port
    int *ptr = &port;

    // Print port value using the variable directly
    printf("Port value using variable : %d\n", port);

    // Print port value using the pointer (dereference with *)
    printf("Port value using pointer  : %d\n", *ptr);

    // Change port to 443 using the pointer
    *ptr = 443;

    // Print the new value
    printf("New port value            : %d\n", port);

    return 0;
}
