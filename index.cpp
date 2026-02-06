#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <cctype>   // for toupper

using namespace std;

const int MAXLENGTH = 100;   // Increased to handle longer names
const int MAX_TRIES = 5;

int letterFill(char, char[], char[]);
void initUnknown(char[], char[]);

int main()
{
    char unknown[MAXLENGTH];
    char letter;
    int num_of_wrong_guesses = 0;
    char word[MAXLENGTH];

    const char words[][MAXLENGTH] = {
        "Afghanistan", "Albania", "Algeria", "America", "Andorra",
        "Angola", "Argentina", "Australia", "Austria", "Bangladesh",
        "Belgium", "Brazil", "Canada", "Chile", "China",
        "Colombia", "Denmark", "Egypt", "England", "Finland",
        "France", "Germany", "Greece", "Hungary", "Iceland",
        "India", "Indonesia", "Iran", "Iraq", "Ireland",
        "Israel", "Italy", "Japan", "Jordan", "Kenya",
        "Kuwait", "Malaysia", "Mexico", "Nepal", "Netherlands",
        "New Zealand", "Nigeria", "Norway", "Pakistan", "Philippines",
        "Poland", "Portugal", "Qatar", "Romania", "Russia",
        "Saudi Arabia", "Scotland", "Singapore", "South Africa", "Spain",
        "Sri Lanka", "Sweden", "Switzerland", "Syria", "Thailand",
        "Turkey", "Ukraine", "United Kingdom", "United States", "Vietnam",
        "Yemen", "Zambia", "Zimbabwe"
    };

    // choose and copy a word randomly
    srand(time(0));
    int n = rand() % (sizeof(words) / sizeof(words[0]));
    strcpy(word, words[n]);

    // Initialize the secret word with '*'
    initUnknown(word, unknown);

    // welcome message
    cout << "\n\nWelcome to hangman... Guess a country name";
    cout << "\n\nEach letter is represented by a star.";
    cout << "\n\nYou have to type only one letter in one try.";
    cout << "\n\nYou have " << MAX_TRIES << " tries to guess the word.";
    cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~";

    // Loop until guesses are used up
    while (num_of_wrong_guesses < MAX_TRIES)
    {
        cout << "\n\n" << unknown;
        cout << "\n\nGuess a letter: ";
        cin >> letter;

        // normalize to uppercase for comparison
        letter = toupper(letter);

        if (letterFill(letter, word, unknown) == 0)
        {
            cout << "\nWhoops! That letter isn't in there!\n";
            num_of_wrong_guesses++;
        }
        else
        {
            cout << "\nYou found a letter! Isn't that exciting!\n";
        }

        cout << "You have " << (MAX_TRIES - num_of_wrong_guesses) << " guesses left.\n";

        if (strcmp(word, unknown) == 0)
        {
            cout << "\n" << word << endl;
            cout << "Yeah! You got it!\n";
            break;
        }
    }

    if (num_of_wrong_guesses == MAX_TRIES)
    {
        cout << "\nSorry, you lose... you've been hanged.\n";
        cout << "The word was: " << word << endl;
    }

    cin.ignore();
    cin.get(); // wait for Enter before closing
    return 0;
}

// Fill in guessed letters
int letterFill(char guess, char secretword[], char guessword[])
{
    int matches = 0;
    for (int i = 0; secretword[i] != '\0'; i++)
    {
        if (toupper(secretword[i]) == guess && guessword[i] == '*')
        {
            guessword[i] = secretword[i]; // reveal the letter
            matches++;
        }
    }
    return matches; // return total matches found
}

// Initialize the unknown word with '*'
void initUnknown(char word[], char unknown[])
{
    int length = strlen(word);
    for (int i = 0; i < length; i++)
        unknown[i] = '*';
    unknown[length] = '\0';
}