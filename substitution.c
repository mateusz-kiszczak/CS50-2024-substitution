#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int is_alphabetical(string arr);
int is_arr_unique(string arr);
int validate_key(string arr);
string convert_str_to_upper(string str);
void encipher(string text, string key);

char alphas[26] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
                   'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};

int main(int argc, string argv[])
{
    // If user placed more than 1 in-line argument
    if (argc > 2)
    {
        return 1;
    }

    // Get plain text
    string user_text = "";

    // Validate key
    if (validate_key(argv[1]) == 0)
    {
        user_text = get_string("plaintext:  ");
    }
    else
    {
        return 1;
    }

    // Convert key to upper cases
    string key = convert_str_to_upper(argv[1]);

    // Print ciphertext
    printf("ciphertext: ");
    encipher(user_text, key);
    printf("\n");
}

// Check if string contains all alphabetic characters
// Return 0 if has all alphabetic characters and 1 if has any not alphabetical
int is_alphabetical(string str)
{
    for (int i = 0, str_length = strlen(str); i < str_length; i++)
    {
        // If character is not aphabetical return 1 and break the function
        if (isalpha(str[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}

// Check if all items in ar array are unique
int is_arr_unique(string str)
{
    int str_length = strlen(str);

    // Check for same characters in an array one by one
    for (int i = 0; i < str_length; i++)
    {
        // j plus i prevents from checking same values again
        for (int j = 0 + (i + 1); j < str_length; j++)
        {
            // If duplicate found, break function and return 1
            if (str[i] == str[j])
            {
                return 1;
            }
        }
    }

    // If array has all unique items, return 0
    return 0;
}

// Validate user key input
int validate_key(string str)
{
    // Check if key was provided, if the key has any charachters
    if (str == 0)
    {
        printf("Usage: ./sunstitution KEY\n");
        return 1;
    }

    // Check if key has valid number of characters 26
    if (str > 0 && strlen(str) != 26)
    {
        printf("Key must contain 26 characters.\n");
        return 1;
    }

    // Check if key contains only alphabetic characters
    if (is_alphabetical(str) != 0)
    {
        printf("Key must only contain alphabetic characters.\n");
        return 1;
    }

    // Check if all characters in a key are unique
    if (is_arr_unique(str) != 0)
    {
        printf("Key must not contain repeated characters.\n");
        return 1;
    }

    return 0;
}

string convert_str_to_upper(string str)
{
    string upper_cases = str;

    for (int i = 0, str_length = strlen(upper_cases); i < str_length; i++)
    {
        upper_cases[i] = toupper(upper_cases[i]);
    }

    return upper_cases;
}

// Encipher user's input based on the key
void encipher(string text, string key)
{
    // Get user text length
    int user_text_length = strlen(text);
    // Ciphered text
    char ciphered_text[user_text_length] = {};

    // Loop through the user text
    for (int i = 0, text_length = strlen(text); i < text_length; i++)
    {
        for (int j = 0, key_length = strlen(key); j < key_length; j++)
        {
            // If character is alphabetical
            if (isalpha(text[i]))
            {
                // If character is upper case, match the key exactly
                if (text[i] == alphas[j])
                {
                    ciphered_text[i] = key[j];
                }
                // else if lower case
                else if (text[i] == tolower(alphas[j]))
                {
                    ciphered_text[i] = tolower(key[j]);
                }
            }
            // Else is not alphabetical, copy the same character
            else
            {
                ciphered_text[i] = text[i];
            }
        }
    }

    // Print ciphered text
    for (int k = 0; k < user_text_length; k++)
    {
        printf("%c", ciphered_text[k]);
    }
}
