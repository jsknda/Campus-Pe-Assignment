// buffer_test.c
// Demonstrates a buffer overflow vulnerability using strcpy().

#include <stdio.h>
#include <string.h>

int main() {
    // Create a buffer that can hold only 16 characters
    char buffer[16];

    printf("Enter some text: ");

    // Get user input (stored in a temporary storage)
    char input[100];
    scanf("%s", input);

    // Use strcpy() - this is UNSAFE because it does NOT check buffer size
    strcpy(buffer, input);

    printf("You entered: %s\n", buffer);

    return 0;
}

/*
=== ANSWERS TO QUESTIONS ===

1. What happens with long input?
   When you enter more than 16 characters, strcpy() keeps copying
   beyond the end of the buffer. This overwrites memory that belongs
   to other variables or even the return address of the function.
   The program may crash with a "Segmentation fault" error, or in
   some cases it may behave in unexpected, unpredictable ways.

2. Why is this dangerous?
   An attacker can exploit this to:
   - Crash the program (Denial of Service).
   - Overwrite the return address of the function and redirect
     program execution to their own malicious code (code injection).
   - Gain unauthorized access or escalate privileges on the system.
   This is one of the most common and serious security vulnerabilities
   in C programs, known as a "Stack Buffer Overflow."

3. How would you fix it?
   Use strncpy() instead of strcpy(). strncpy() lets you specify
   the maximum number of characters to copy, so it will not go
   beyond the buffer size.

   Safe version:
       strncpy(buffer, input, sizeof(buffer) - 1);
       buffer[sizeof(buffer) - 1] = '\0';  // Always null-terminate manually
*/
