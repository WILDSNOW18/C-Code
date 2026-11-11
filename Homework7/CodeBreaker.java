import java.util.Scanner;
public class CodeBreaker {
    public static Scanner scan = new Scanner(System.in);
    //public static char[] options = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};
    public static char[] options = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    public static int length;
    public static int numChar;
    public static int guesses = 0;
    public static String code = "";
    public static String guess = "";
    public static int tries = 0;

    public static void main(String[] args) 
    {
        String tempcode = "";
        System.out.println("Welcome to Code Breaker!");
        System.out.println("How many characters do you want in your code? (1-8)");
        length = scan.nextInt();
        System.out.println("How many different characters do you want to use? (1-8)");
        numChar = scan.nextInt();
        guesses = numGuesses(numChar, length);
        tempcode = genCode(length, numChar);
        code = tempcode.toUpperCase();
        System.out.println("The code is: " + code);
        System.out.println("You have " + guesses + " guesses to break the code.");
        scan.nextLine();
        for(int i = 0; i < guesses; i++)
        {
            tries++;
            System.out.println("Guess " + tries + ":");
            guess = scan.nextLine();
            if (checker(guess, code))
            {
                break;
            }
            else if (tries == guesses)
            {
                System.out.println("You have run out of guesses. The code was: " + code);
            }
            else
            {
                System.out.println("Incorrect guess. Try again.\n\n");
            }
        }
        


    }

    public static String genCode(int length, int numChar)
    {
        for (int i = 0; i < length; i++)
        {
            int rand = (int) (Math.random() * numChar);
            code += options[rand];
        }
        return code;
    }

    public static int numGuesses(int numChar, int length)
    {
        double start = length*(Math.log(numChar)/Math.log(2));
        return 1 +(int) Math.ceil(start);
    }

    public static boolean checker(String guess, String code)
    {
        char[] guessArray = guess.toCharArray();
        char[] codeArray = code.toCharArray();
        int correctSpot = 0;
        int correctChar = 0;
        if (guess.equalsIgnoreCase(code))
        {
            System.out.println("You guessed the code!");
            return true;
        }
        for (int i = 0; i < length; i++)
        {
            if (guessArray[i] == codeArray[i])
            {
                codeArray[i] = '1';
                guessArray[i] = '2';
                correctSpot++;
            }
        }

        //SOMETHING IS WRONG RIGHT HERE, SPEND SOME TIME DEBUGGING
        //PROBLEM LIES IN THE FOR LOOP NOT CHECKING CHARACTERS CORRECTLY, IT IS CHECKING EVERYTHING BUT THE RIGHT CHARACTER
        
        /*for (int i = 0; i < length; i++)
        {
            System.out.println("\nArray postion " + i + " is: " + codeArray[i]);
        }
            */
        for (int i = 0; i < length; i++)
        {
            for (int j = 0; j < length; j++)
            {
               //System.out.println("Code array position " + i + " is: " + codeArray[i]);
                //System.out.println("Guess array position " + j + " is: " + guessArray[j]);
                if (codeArray[i] == guessArray[j])
                {
                    correctChar++;
                    //System.out.println("breaking: " + codeArray[j]);
                    //System.out.println("Breaking");
                    codeArray[i] = '1';
                    guessArray[j] = '2';
                    break;

                }
            }
            
        }

       // System.out.println("The code is: " + code);
        System.out.println("\n\n");
       // correctChar -= correctSpot;
        if (correctChar < 0)
        {
            correctChar = 0;
        }
        if(correctSpot == 0 && correctChar ==0)
        {
            System.out.println("No correct characters");
        }
        else if (correctSpot == 0 && correctChar > 0)
        {
            System.out.println(correctChar + " out of place");
        }
        else if (correctSpot > 0 && correctChar == 0)
        {
            System.out.println(correctSpot + " in correct position");
        }
        else
        {
            System.out.println(correctSpot + " in the right place and " + correctChar + " out of place");
        }

        return false;
    }
}
