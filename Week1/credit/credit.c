// I dare you to understand what is written... only god knows now
#include <cs50.h>
#include <math.h> // to use the power of ten
#include <stdio.h>
// to make variables that will be used later
int every_other_digit(long card_no);
int multiplyAndSum(int last_digit);
int number_of_digits(long card_no);
bool isValidAmex(long card_no, int numDigits);
bool isValidVisa(long card_no, int numDigits);
bool isValidMaster(long card_no, int numDigits);
int main(void)// to ask and return
{
    long card_no = get_long("Card Number: ");
    int sum_every_other_digit = every_other_digit(card_no);
    int numDigits = number_of_digits(card_no);
    bool amex = isValidAmex(card_no, numDigits);
    bool master = isValidMaster(card_no, numDigits);
    bool visa = isValidVisa(card_no, numDigits);
    if (sum_every_other_digit % 10 != 0)
    {
        printf("INVALID\n");
        return 0;
    }
    else if (amex == true)
    {
        printf("AMEX\n");
    }
    else if (master == true)
    {
        printf("MASTERCARD\n");
    }
    else if (visa == true)
    {
        printf("VISA\n");
    }
    else
    {
        printf("INVALID\n");
        return 0;
    }
}
// Amex is american express
bool isValidAmex(long card_no, int numDigits)
{
    int first_two_digits = card_no / pow(10, 13);
    if ((numDigits == 15) && (first_two_digits == 34 || first_two_digits == 37))
    {
        return true;
    }
    else
    {
        return false;
    }
}
// now the funktion for master
bool isValidMaster(long card_no, int numDigits)
{
    int first_two_digits = card_no / pow(10, 14);
    if ((numDigits == 16) && (first_two_digits > 50 && first_two_digits < 56))
    {
        return true;
    }

    return false;
}
// funktion of visa
bool isValidVisa(long card_no, int numDigits)
{

    if (numDigits == 13)
    {
        int first_digit = card_no / pow(10, 12);
        if (first_digit == 4)
        {
            return true;
        }
    }
    else if (numDigits == 16)
    {
        int first_digit = card_no / pow(10, 15);
        if (first_digit == 4)
        {
            return true;
        }
    }

    return false;
}
// the lines to count the number of digits
int number_of_digits(long card_no)
{
    int count = 0;
    while (card_no > 0)
    {
        count = count + 1;
        card_no = card_no / 10;
    }
    return count;
}
// to find every other digit and the other not every other digits(and sum them) , i dont understand this well
int every_other_digit(long card_no)
{
    int sum = 0;
    bool isAlternateDigit = false;

    while (card_no > 0)
    {
        if (isAlternateDigit == true)
        {
            int last_digit = card_no % 10;
            int product = multiplyAndSum(last_digit);
            sum = sum + product;
        }
        else
        {
            int last_digit = card_no % 10;
            sum = sum + last_digit;
        }
        isAlternateDigit = !isAlternateDigit;
        card_no = card_no / 10;
    }
    return sum;
}
// to multiply every other digit by 2 and check if their sum is divisible by ten
int multiplyAndSum(int last_digit)
{
    int multiply = last_digit * 2;
    int sum = 0;
    while (multiply > 0)
    {
        int last_digit_multiply = multiply % 10;
        sum = sum + last_digit_multiply;
        multiply = multiply / 10;
    }
    return sum;
}
