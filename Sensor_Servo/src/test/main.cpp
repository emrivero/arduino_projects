// #include <iostream>
// #include <string.h>

// void func(const char *value)
// {
//     char firstLine[16];
//     char secondLine[16];

//     int len = strlen(value);
//     int endI = 0;

//     // Copiar hasta encontrar '\n'
//     for (int i = 0; value[i] != '\n' && value[i] != '\0' && i < 15; i++)
//     {
//         firstLine[i] = value[i];
//         endI = i;
//     }
//     firstLine[endI + 1] = '\0'; // <- terminador

//     // Copiar después del '\n'
//     int j = 0;
//     for (int i = endI + 2; i < len && j < 15; i++) // +2 porque '\n' está en endI+1
//     {
//         secondLine[j++] = value[i];
//     }
//     secondLine[j] = '\0';

//     std::cout << "Primera linea: " << firstLine << std::endl;
//     std::cout << "Segunda linea: " << secondLine << std::endl;
// }

// int main()
// {
//     func("Hola\nMundo");
//     return 0;
// }
