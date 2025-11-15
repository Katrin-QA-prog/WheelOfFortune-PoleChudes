#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <windows.h>
using namespace std;

int main()
{
    // windows 1251 - кодировка консоли в UTF-8
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "RUS");

    const char* words[] = { "ЗЕБРА", "СЛОН", "КОТ", "ГРУША", "ЯБЛОКО", "СЛИВА", "ТИГР", "ЛИСА", "ВОЛК", "МЕДВЕДЬ" };
    const char* themes[] = { "Животные", "Животные", "Животные", "Фрукты", "Фрукты", "Фрукты", "Животные", "Животные", "Животные", "Животные" };
    int MAX_WORDS = 10;

    srand(time(NULL));
    int index = rand() % MAX_WORDS;
    const char* word = words[index];
    const char* theme = themes[index];
    int wordlen = strlen(word);

    char* hidden = new char[wordlen + 1];
    for (int i = 0; i < wordlen; i++)
    {
        hidden[i] = '_';
    }
    hidden[wordlen] = '\0';

    int points = 15;
    int guessed = 0;

    cout << "Тема: " << theme << endl;
    cout << "Слово состоит из букв." << endl;

    while (points > 0 && guessed < wordlen)
    {
        cout << "\nСлово: ";
        for (int i = 0; i < wordlen; i++)
        {
            cout << hidden[i] << " ";
        }
        cout << endl;
        cout << "Очки: " << points << endl;
        cout << "Введите букву: ";

        char input[10];
        cin >> input;

        if ((unsigned char)input[0] >= 224 && (unsigned char)input[0] <= 255)
            input[0] = input[0] - 32;

        int found = 0;
        for (int i = 0; i < wordlen; i++)
        {
            if (word[i] == input[0] && hidden[i] == '_')
            {
                hidden[i] = input[0];
                guessed++;
                found = 1;
            }
        }

        if (found)
        {
            cout << "Есть такая буква!" << endl;
        }
        else
        {
            cout << "Нет такой буквы. Минус одно очко." << endl;
            points--;
        }

        cout << endl;

        if (guessed == wordlen)
        {
            cout << "Поздравляем! Вы угадали слово: " << word << endl;
            cout << "Осталось очков: " << points << endl;
        }
        else if (points <= 0)
        {
            cout << "Очки закончились! Загаданное слово было: " << word << endl;
        }
    }

    delete[] hidden;
    return 0;
}
