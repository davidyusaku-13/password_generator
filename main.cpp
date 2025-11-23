 #include <iostream>
#include <string>
#include <random>
#include <ctime>
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <cstdio>
#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#endif

using namespace std;

// Clipboard copy logic as a function
bool copyToClipboard(const string &text)
{
#ifdef _WIN32
    if (OpenClipboard(nullptr))
    {
        EmptyClipboard();
        HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, text.size() + 1);
        if (hMem)
        {
            memcpy(GlobalLock(hMem), text.c_str(), text.size() + 1);
            GlobalUnlock(hMem);
            SetClipboardData(CF_TEXT, hMem);
        }
        CloseClipboard();
        return true;
    }
    return false;
#elif __APPLE__
    std::string command = "echo -n '" + text + "' | pbcopy";
    return (system(command.c_str()) == 0);
#else
    std::string command = "echo -n '" + text + "' | xclip -selection clipboard";
    return (system(command.c_str()) == 0);
#endif
}

string generatePassword(int length)
{
    // Optimize: Use static to initialize constants and RNG only once
    static const string charsets[4] = {
        "abcdefghijklmnopqrstuvwxyz",
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
        "0123456789",
        "!@#$%^&*()"};
    static const string allChars = charsets[0] + charsets[1] + charsets[2] + charsets[3];

    string password;
    password.reserve(length);

    static random_device rd;
    static mt19937 gen(rd());

    int num_each = length / 4;
    int remainder = length % 4;

    // Add num_each of each type
    for (int i = 0; i < 4; ++i)
    {
        uniform_int_distribution<> dis(0, charsets[i].size() - 1);
        for (int j = 0; j < num_each; ++j)
        {
            password += charsets[i][dis(gen)];
        }
    }
    // Add remainder randomly from allChars
    uniform_int_distribution<> disAll(0, allChars.size() - 1);
    for (int i = 0; i < remainder; ++i)
    {
        password += allChars[disAll(gen)];
    }

    shuffle(password.begin(), password.end(), gen);
    return password;
}

int main()
{
    int length = 12;
    bool running = true;
    while (running)
    {
        string password = generatePassword(length);
        cout << "Generated password: " << password << endl;

        if (copyToClipboard(password))
        {
            cout << "Password copied to clipboard." << endl;
        }
        else
        {
            cout << "Failed to copy password to clipboard. Make sure the required tool is installed." << endl;
        }

        cout << "Press R to generate another password, or any other key to exit: ";
        char choice;
#ifdef _WIN32
        choice = _getch();
        cout << choice << endl; // Echo the key
#else
        cin >> choice;
        cin.ignore();
#endif
        if (tolower(choice) != 'r')
        {
            running = false;
        }
    }
    return 0;
}
