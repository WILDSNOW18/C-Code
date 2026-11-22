#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

//variables
char options[] = "abcdefgh";
int length;
int numChar;
int guesses = 0;
char code[9];
char guess[9];
int tries;

//method calls
bool checker(char *guess, char *code);
int numGuesses(int length, int numChar);
char* genCode(int length, int numChar);

//main method, runs the game
int main(void)
{
    srand((unsigned int)time(NULL));
    printf("Welcome to Code Breaker!\n");
    printf("Please enter the length of the code you would like to guess (1-8): ");
    scanf("%d", &length);
    printf("Please enter the number of characters you would like to use (1-8): ");
    scanf("%d", &numChar);
    //I read that this keeps the terminal from skipping the next input 
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
    tries = numGuesses(length, numChar);
    printf("You have %d tries to guess the code!\n", tries);
    genCode(length, numChar);
    //testing purposes
    //printf("The code is %s\n", code);
    char guess[9];
    //this loop runs the game
    while (guesses < tries)
    {
        fgets(guess, sizeof(guess), stdin);
        if (checker(guess, code))
        {
            printf("You guessed the code! You win!\n");
            break;
        }
        else
        {
            guesses++;
            printf("\n\nYou have %d tries left.\n", tries - guesses);
        }
    }
    if (guesses == tries)
    {
        printf("You ran out of tries! The code was: %s\n", code);
    }
    return 0;
}


//determines the number of guesses the user gets based on the equation given to me
int numGuesses (int length, int numChar)
{
    float start = length*(log(numChar)/log(2));
    return 1 + (int) ceil(start);
}

//generates the code based on the length and number of characters given by the user, max 8
char* genCode(int length, int numChar)
{
    for (int i =0; i < length; i++)
    {
        int theInt;
        theInt = (rand() % numChar);
        code[i] = options[theInt];
        code[length] = '\0';
    }
   
    return code;
}

//checks the guess against the code and determines if there are any character matches, or if the guess is correct
bool checker(char *guess, char *code)
{
    int correctChar = 0;
    int correctPos = 0;
    char codeArray[8];
    char guessArray[8];
    for (int i = 0; i < length; i++)
    {
        codeArray[i] = code[i];
        guessArray[i] = guess[i];
    }
    if (strcmp(guess, code) == 0)
    {
        printf("You guessed the code! You win!\n");
        return true;
    }

    for (int i = 0; i < length; i++)
    {
        if (codeArray[i] == guessArray[i])
        {
            correctPos++;
            codeArray[i] = '1';
            guessArray[i] = '2';
        }
    }
    for (int i = 0; i < length; i++)
    {
        for (int j = 0; j < length; j++)
        {
            if (codeArray[i] == guessArray[j])
            {
                correctChar++;
                codeArray[i] = '1';
                guessArray[j] = '2';
                break;
            }
        }
    }

    //if statements for the output
    if (correctChar < 0)
    {
        correctChar = 0;
    }
    if (correctPos == 0 && correctChar ==0)
    {
        printf("No correct characters");
    }
    else if (correctPos == length)
    {
        printf("You guessed the code! You win!\n");
        return true;
    }
    else if (correctPos > 0 && correctChar > 0)
    {
        printf("%d characters in the correct position, %d characters in the incorrect position", correctPos, correctChar);
    }
    else if (correctPos == 0 && correctChar == 0)
    {
        printf("No correct characters");
    }
    else if (correctPos > 0 && correctChar == 0)
    {
        printf("%d characters in the correct position", correctPos);
    }
    else if (correctPos == 0 && correctChar > 0)
    {
        printf("%d characters in the incorrect position", correctChar);
    }
    else if (correctPos == 0 && correctChar > 0)
    {
        printf("%d characters in the correct spot", correctChar);
    }
    else if (correctPos > 0 && correctChar == 0)
    {
        printf("%d characters in the correct position", correctPos);
    }
    else
    {
        //printf("%d correct characters, %d of which are in the correct position", correctChar, correctPos);
        printf("%d correct characters, %d characters in the incorrect position", correctPos, correctChar);
    }

    return false;
}



    