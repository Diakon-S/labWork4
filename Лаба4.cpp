#include <iostream>
#include <windows.h>
#include <fstream>
using namespace std;

unsigned lenStr(char* str) {
    unsigned L = 0;
    while (str[L])
        ++L;
    return L;
}

void keyboardInput(char* text, int N) {
    cin.getline(text, N, '.');
    int length = lenStr(text);
    for (int j = 0; j < length; j++) {
        text[j] = text[j + 1];
    }
    --length;
    cin.sync();
}

void printStr(char* text, int N) {
    for (int i = 0; i < N; ++i)
        cout << text[i];
    cout << endl;
}

void deleteSpace(char* text, int N) {
    for (int i = 0; i < N; ++i) {
        if (text[i] == ' ' and text[i + 1] == ' ') {
            while (text[i + 1] == ' ') {
                for (int j = i + 1; j < N; j++) {
                    text[j] = text[j + 1];
                }
                --N;
            }

        }
    }
}

void deletePunctuation(char* text, int N) {
    for (int i = 0; i < N; ++i) {
        if (ispunct(text[i]) and ispunct(text[i + 1])) {
            if (text[i] == '.' and text[i + 1] == '.' and text[i + 2] == '.' and not ispunct(text[i + 3])) {
                i += 3;
            }
            else {
                while (ispunct(text[i + 1])) {
                    for (int j = i + 1; j < N; j++) {
                        text[j] = text[j + 1];
                    }
                    --N;
                }
            }
        }
    }

}

void letterCase(char* text, int N) {
    for (int i = 0; i < N; i++) {
        if (isalpha(text[i]) && (i == 0 || text[i - 1] == '?' || text[i - 1] == '!' || text[i - 1] == '.')) {
            text[i] = toupper(text[i]);
        }
        else {
            text[i] = tolower(text[i]);
        }
    }
}

void numCharacters(char* text) {
    int counter = 0;
    for (int i = 0; text[i] != '\0'; ++i) {
        if (text[i] != ' ' && !ispunct(text[i])) {
            cout << text[i];
            ++counter;
        }
        else if (counter > 0) {
            cout << " - " << counter << " символов" << endl;
            counter = 0;

            while (text[i] == ' ' || ispunct(text[i])) {
                ++i;
            }
            --i; 
        }
    }
}

int linearSearch(char* text, char pattern[], int N) {
    int patternLen = lenStr(pattern);
    for (int i = 0; i <= N - patternLen; ++i) {
        int j;
        for (j = 0; j <= patternLen; ++j) {
            if (text[i + j] != pattern[j]) {
                break;
            }
        }
        if (j == patternLen) {
            return i;
        }
    }
    return -1;
}

void KMPSearch(char* text, char pattern[], int N) {
    int patternLen = lenStr(pattern);

    if (patternLen == 0 || N == 0) {
        cout << "Пустая строка или шаблон." << endl;
        return;
    }

    int* lps = new int[patternLen];
    int len = 0;
    int i = 1;

    lps[0] = 0;

    while (i < patternLen) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        }
        else {
            if (len != 0) {
                len = lps[len - 1];
            }
            else {
                lps[i] = 0;
                i++;
            }
        }
    }

    cout << "Результаты поиска Кнута-Морриса-Пратта:" << endl;
    bool found = false;

    int j = 0;
    i = 0;

    while (i < N) {
        if (pattern[j] == text[i]) {
            j++;
            i++;
        }

        if (j == patternLen) {
            cout << "Найдено в позиции: " << i - j << endl;
            found = true;
            j = lps[j - 1];
        }
        else if (i < N && pattern[j] != text[i]) {
            if (j != 0) {
                j = lps[j - 1];
            }
            else {
                i++;
            }
        }
    }

    if (!found) {
        cout << "Подстрока не найдена." << endl;
    }

    delete[] lps;
}

void sameLetters(char* text, int N) {
    char words[50][11];
    int wordCount = 0;
    int wordIndex = 0;

    for (int i = 0; i < 50; i++) {
        words[i][0] = '\0';
    }

    for (int i = 0; i < N; i++) {
        if (text[i] != ' ' && !ispunct(text[i])) {
            if (wordIndex < 10) {
                words[wordCount][wordIndex++] = text[i];
            }
        }
        else if (wordIndex > 0) {
            words[wordCount][wordIndex] = '\0';
            wordCount++;
            wordIndex = 0;
        }
    }

    bool found = false;

    for (int i = 0; i < wordCount; i++) {
        bool hasSameLetters = false;
        bool letters[256] = { false }; 

        for (int j = 0; words[i][j] != '\0'; j++) {
            if (isalpha((unsigned char)words[i][j])) {
                char lowerChar = tolower((unsigned char)words[i][j]);
                if (letters[lowerChar]) {
                    hasSameLetters = true;
                    break;
                }
                letters[lowerChar] = true;
            }
        }

        if (hasSameLetters) {
            cout << words[i] << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Таких слов нет." << endl;
    }
}

int main()
{
    setlocale(LC_ALL, "");
    int choice, inputChoice, index;
    const int N = 600;
    char text[N] = { ' ' }, pattern[30], patternKMP[30];
    while (true) {

        cout << "1. Источник текста." << endl;
        cout << "2. Редактирование текста." << endl;
        cout << "3. Cлова последовательности, в которых встречаются одинаковые буквы." << endl;
        cout << "4. Вывод на экран количества символов в каждом слове исходного текста." << endl;
        cout << "5. Поиск введённой подстроки в имеющейся строке." << endl;
        cout << "6. Алгоритм Кнута-Мориса-Пратта." << endl;

        cout << "Введите номер задания: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            cout << "\n1. С клавиатуры." << endl;
            cout << "2. Из файла." << endl;
            cout << "Выберите ввод: ";
            cin >> inputChoice;
            cout << endl;
            switch (inputChoice) {
            case 1: {
                keyboardInput(text, N);
                cin.ignore();
                text[lenStr(text)] = ' ';
                text[lenStr(text) + 1] = '\0';
                break;
            }
            case 2: {
                const char* filePath = "C:/test.txt";
                ifstream file(filePath, ios::in);
                if (!file.is_open()) {
                    cout << "Файл не открывается.\n";
                    return -1;
                }
                file.read((char*)text, sizeof(text));
                file.close();
                break;
            }
            }
            printStr(text, lenStr(text));
            break;
        }
        case 2: {
            cout << "\nИсправленный текст:" << endl;
            deleteSpace(text, lenStr(text));
            deletePunctuation(text, lenStr(text));
            letterCase(text, lenStr(text));
            printStr(text, lenStr(text));
            break;
        }
        case 3: {
            cout << "\nСлова с одинаковыми буквами:" << endl;
            sameLetters(text, lenStr(text));
            break;
        }
        case 4: {
            cout << "Вывести на экран количество символов в каждом слове исходной последовательности." << endl;
            numCharacters(text);
            break;
        }
        case 5: {
            system("cls");
            cout << "Введите слово для линейного поиска:" << endl;
            cin.clear();
            cin.sync();
            cin.getline(pattern, lenStr(pattern));
            cin.ignore();
            index = linearSearch(text, pattern, lenStr(text));
            if (index == -1) {
                cout << "Слов не найдено" << endl;
            }
            else {
                cout << "Есть такая подстрока, начиная с индекса " << index << endl;
            }
            break;
        }
        case 6: {
            system("cls");
            cout << "Введите слово для поиска" << endl;
            cin.clear();
            cin.sync();
            keyboardInput(patternKMP, lenStr(patternKMP));
            if (lenStr(patternKMP) == 0) {
                cout << "Пустая подстрока." << endl;
                break;
            }
            KMPSearch(text, patternKMP, lenStr(text));
            break;
        }
        case 7: {
            cout << "Выход из программы." << endl;
            return 0;
        }

        default: {
            cout << "Некорректный номер задания." << endl;
            break;
        }
        }
        cin.ignore();
        cin.get();
    }
    return 0;
}