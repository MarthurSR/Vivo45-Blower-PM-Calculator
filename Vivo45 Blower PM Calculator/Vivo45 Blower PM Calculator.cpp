// Vivo45 Blower PM Calculator.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cstdlib>
#include <algorithm>
#include <string>
#include <locale>
using namespace std;

//Function forward declarations
bool    blowerWasReplacedPrompt();
bool    cpuWasReplacedPrompt();
bool    blowerWasReplacedPrevPrompt();
int     blowerHoursPrevPrompt();
int     blowerHoursBeforePrompt();
int     blowerHoursAfterPrompt();
float   convertToInt(float userInput);
string  convertToUpperCase(string userInput);
string  convertBoolToString(bool booleanValue);
void    clearScreen();
void    pauseScreen();

//Blower replacement schedule; default is 20,000 hours
int blowerSchedule = 20000;

int main()
{
    //User Prompts
    bool blowerWasReplaced = blowerWasReplacedPrompt();
    if (blowerWasReplaced == false)
    {
        bool blowerWasReplacedPrev = blowerWasReplacedPrevPrompt();
        if (blowerWasReplacedPrev == true)
        {
            blowerSchedule = blowerHoursPrevPrompt();
        }
    }
    bool    cpuWasReplaced          = cpuWasReplacedPrompt();
    int     blowerHoursBefore       = blowerHoursBeforePrompt();
    int     blowerHoursAfter        = blowerHoursAfterPrompt();
    bool    errorCheckHours         = false;
    bool    errorLogic              = false;
    bool    errorNegativeOutput     = false;
    int     nextBlowerDue           = 0;
    string  blowerWasReplacedOutput = "";
    string  cpuWasReplacedOutput    = "";

    //Logic
    //Blower was replaced, but CPU board was not
    if (blowerWasReplaced == true && cpuWasReplaced == false)
    {
        if (blowerHoursAfter != blowerHoursBefore)
        {
            errorCheckHours == true;
        }
        nextBlowerDue = (blowerHoursBefore + blowerSchedule);
    }
    //CPU Board was replaced, but Blower was not
    else if (blowerWasReplaced == false && cpuWasReplaced == true)
    {
        nextBlowerDue = (blowerSchedule - (blowerHoursAfter + blowerHoursBefore));
    }
    //Blower was replaced, and CPU Board was replaced
    else if (blowerWasReplaced == true && cpuWasReplaced == true)
    {
        nextBlowerDue = (blowerSchedule - blowerHoursAfter);
    }
    //Neither the Blower, nor the CPU Board was replaced
    else if (blowerWasReplaced == false && cpuWasReplaced == false)
    {
        nextBlowerDue = blowerHoursAfter;
    }
    //Error handling if none of the previous conditions are met (should never happen)
    else
    {
        errorLogic = true;
    }

    if (nextBlowerDue < 0)
    {
        errorNegativeOutput = true;
    }

    //Bool to string conversion
    blowerWasReplacedOutput = convertBoolToString(blowerWasReplaced);
    cpuWasReplacedOutput = convertBoolToString(cpuWasReplaced);

    clearScreen();
    cout << endl << "SUMMARY" << endl;
    cout << "Blower Was Replaced:           " << blowerWasReplacedOutput << endl;
    cout << "CPU Board Was Replaced:        " << cpuWasReplacedOutput << endl;
    cout.imbue(locale("en_US.UTF-8"));
    cout << "Blower Hours Before Repair:    " << blowerHoursBefore << " Hours" << endl;
    cout << "Blower Hours After Repair:     " << blowerHoursAfter << " Hours" << endl;
    cout << endl << "NEXT DUE HOURS FOR BLOWER:     " << nextBlowerDue << " Hours" << endl;

    //Error handling
    if (errorCheckHours == true)
    {
        cout << endl << "Before and After repair hours unexptectedly don't match; verify your inputs!" << endl << endl;
    }
    else if (errorLogic == true)
    {
        cout << endl << "A logical error was dectected; please notify the developer" << endl << endl;
    }
    else if (errorNegativeOutput == true)
    {
        cout << endl << "Next due hours for blower is negative; verify your inputs!" << endl << endl;
    }
    else
    {
        cout << endl << endl << endl;
    }

    //End program
    pauseScreen();
    return 0;
}

//ScriptDoc - Asks user if Blower was replaced during service
bool blowerWasReplacedPrompt()
{
    bool inputAccept = false;
    string wasReplacedInput = "";
    clearScreen();
    while (inputAccept == false)
    {
        cout << endl << "Was the Blower replaced on this device?" << endl << "Type 'Yes' or 'No' - ";
        cin >> wasReplacedInput;
        wasReplacedInput = convertToUpperCase(wasReplacedInput);
        if (wasReplacedInput == "YES")
        {
            return true;
        }
        else if (wasReplacedInput == "NO")
        {
            return false;
        }
        clearScreen();
        cout << "Please enter a valid input!";
    }
}

//ScriptDoc - Asks user if the blower was replaced during a previous service
bool blowerWasReplacedPrevPrompt()
{
    bool inputAccept = false;
    string wasReplacedInput = "";
    clearScreen();
    while (inputAccept == false)
    {
        cout << endl << "Was the Blower replaced in a previous service on this device?" << endl << "Type 'Yes' or 'No' - ";
        cin >> wasReplacedInput;
        wasReplacedInput = convertToUpperCase(wasReplacedInput);
        if (wasReplacedInput == "YES")
        {
            return true;
        }
        else if (wasReplacedInput == "NO")
        {
            return false;
        }
        clearScreen();
        cout << "Please enter a valid input!";
    }
}

//ScriptDoc - Asks user if CPU Board was replaced during service
bool cpuWasReplacedPrompt()
{
    bool inputAccept = false;
    string wasReplacedInput = "";
    clearScreen();
    while (inputAccept == false)
    {
        cout << endl << "Was the CPU Board replaced on this device?" << endl << "Type 'Yes' or 'No' - ";
        cin >> wasReplacedInput;
        wasReplacedInput = convertToUpperCase(wasReplacedInput);
        if (wasReplacedInput == "YES")
        {
            return true;
        }
        else if (wasReplacedInput == "NO")
        {
            return false;
        }
        clearScreen();
        cout << "Please enter a valid input!";
    }
}

//ScriptDoc - Asks user for the blower hours before the repair
int blowerHoursBeforePrompt()
{
    bool inputAccept = false;
    float hoursInput = 0.0;
    clearScreen();
    while (inputAccept == false)
    {
        cout << endl << "What were the use hours on the device prior to the repair?" << endl << "Type any integer - ";
        cin >> hoursInput;
        hoursInput = convertToInt(hoursInput);
        if (hoursInput >= 0)
        {
            return hoursInput;
        }
        clearScreen();
        cout << "Please enter a valid input!";
    }
}

//ScriptDoc - Asks user for the next due blower hours before the current service
int blowerHoursPrevPrompt()
{
    bool inputAccept = false;
    float hoursInput = 0.0;
    clearScreen();
    while (inputAccept == false)
    {
        cout << endl << "What were the next due blower hours before this service?" << endl << "Type any integer - ";
        cin >> hoursInput;
        hoursInput = convertToInt(hoursInput);
        if (hoursInput >= 0)
        {
            return hoursInput;
        }
        clearScreen();
        cout << "Please enter a valid input!";
    }
}

//ScriptDoc - Asks user for the use hours on the device after the repair
int blowerHoursAfterPrompt()
{
    bool inputAccept = false;
    float hoursInput = 0.0;
    clearScreen();
    while (inputAccept == false)
    {
        cout << endl << "What are the use hours on the device after to the repair?" << endl << "Type any integer - ";
        cin >> hoursInput;
        hoursInput = convertToInt(hoursInput);
        if (hoursInput >= 0)
        {
            return hoursInput;
        }
        clearScreen();
        cout << "Please enter a valid input!";
    }
}

//ScriptDoc - Converts floating point number to an integer (removes decimal)
float convertToInt(float userInput)
{
    int intUserInput = static_cast<int>(std::round(userInput));
    return intUserInput;
}

//ScriptDoc - Converts string to all caps
string convertToUpperCase(string userInput)
{
    transform(userInput.begin(), userInput.end(), userInput.begin(), ::toupper);
    return userInput;
}

//ScriptDoc - Converts boolean values to strings for cout calls
//Ex. True would be converted from '1' to 'True'
string convertBoolToString(bool booleanValue)
{
    if (booleanValue == true)
    {
        return "True";
    }
    else if (booleanValue == false)
    {
        return "False";
    }
    else 
    {
        return "Error!";
    }
}

//ScriptDoc - Clears screen by calling Windows command "cls"
void clearScreen()
{
    system("cls");
}

//ScriptDoc - Pauses screen by calling Windows command "pause"
void pauseScreen()
{
    system("pause");
}
