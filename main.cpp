// Лабораторна робота №2. Шифрування/розшифрування машиною Енігма
#include <iostream>
#include <string>

using namespace std;

int main()
{
    string operation; // ENCODE або DECODE
    int shift;        // початковий зсув
    string rotor[3];  // три ротори
    string message;   // повідомлення

    // Зчитуємо вхідні дані
    cout << "Operation E - Encode, D - Decode" << endl;
    cin >> operation;
    cout << "Enter shift number" << endl;
    cin >> shift;
    cout << "Enter 3 rotor row" << endl;
    for (int r = 0; r < 3; r++)
    {
        cin >> rotor[r];
    }
    cout << "Enter message" << endl;
    cin >> message;

    string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string result = message;

    if (operation == "E")
    {
        // зсув Цезаря, для кожної наступної літери зсув більший на 1
        for (int i = 0; i < (int)result.length(); i++)
        {
            int pos = result[i] - 'A';
            pos = (pos + shift + i) % 26;
            result[i] = alphabet[pos];
        }

        // проходимо через ротори 0, 1, 2
        for (int r = 0; r < 3; r++)
        {
            for (int i = 0; i < (int)result.length(); i++)
            {
                int pos = result[i] - 'A';   // номер літери в алфавіті
                result[i] = rotor[r][pos];   // літера ротора на цьому місці
            }
        }
    }
    else if(operation == "D")
    {   
        // проходимо через ротори у зворотному порядку 2, 1, 0
        for (int r = 2; r >= 0; r--)
        {
            for (int i = 0; i < (int)result.length(); i++)
            {
                // шукаємо, на якому місці в роторі стоїть літера
                int pos = 0;
                for (int k = 0; k < 26; k++)
                {
                    if (rotor[r][k] == result[i])
                    {
                        pos = k;
                    }
                }
                result[i] = alphabet[pos];
            }
        }

        // зсув Цезаря назад
        for (int i = 0; i < (int)result.length(); i++)
        {
            int pos = result[i] - 'A';
            pos = (pos - shift - i) % 26;
            if (pos < 0)
            {
                pos = pos + 26; 
            }
            result[i] = alphabet[pos];
        }
    }
    else cout << "Wrong operation" << endl;
    cout << result << endl;
    return 0;
}
