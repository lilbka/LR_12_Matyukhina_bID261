#define _CRT_SECURE_NO_WARNINGS
#include <locale.h>
#include <stdio.h>
#include <stddef.h>

size_t get_type_size(int type);
const char* get_type_name(int type);

int main(void)
{
    setlocale(LC_ALL, "RUS");

    int choice;

    printf("введите 0 Ч вывести все типы, 1..11 Ч один тип: ");
    scanf("%d", &choice);

    if (choice == 0)
    {
        for (int i = 1; i <= 11; i++)
        {
            size_t s = get_type_size(i);
            const char* name = get_type_name(i);

            printf("%-20s : %zu байт\n", name, s);
        }
    }
    else
    {
        size_t s = get_type_size(choice);
        const char* name = get_type_name(choice);

        if (s > 0)
        {
            printf("%s : %zu байт\n", name, s);
        }

        else
        {
            printf("неверный номер типа.\n");
        }
    }

    return 0;
}

size_t get_type_size(int type)
{
    if (type == 1)
    {
        char v;
        return (size_t)((char*)(&v + 1) - (char*)&v);
    }

    if (type == 2)
    {
        short int v;
        return (size_t)((char*)(&v + 1) - (char*)&v);
    }

    if (type == 3)
    {
        unsigned short int v;
        return (size_t)((char*)(&v + 1) - (char*)&v);
    }

    if (type == 4)
    {
        int v;
        return (size_t)((char*)(&v + 1) - (char*)&v);
    }

    if (type == 5)
    {
        unsigned char v;
        return (size_t)((char*)(&v + 1) - (char*)&v);
    }

    if (type == 6)
    {
        wchar_t v;
        return (size_t)((char*)(&v + 1) - (char*)&v);
    }

    if (type == 7)
    {
        long long int v;
        return (size_t)((char*)(&v + 1) - (char*)&v);
    }

    if (type == 8)
    {
        size_t v;
        return (size_t)((char*)(&v + 1) - (char*)&v);
    }

    if (type == 9)
    {
        float v;
        return (size_t)((char*)(&v + 1) - (char*)&v);
    }

    if (type == 10)
    {
        double v;
        return (size_t)((char*)(&v + 1) - (char*)&v);
    }

    if (type == 11)
    {
        signed int v;
        return (size_t)((char*)(&v + 1) - (char*)&v);
    }

    return 0;
}

const char* get_type_name(int type)
{
    if (type == 1)
    {
        return "char";
    }

    if (type == 2)
    {
        return "short int";
    }

    if (type == 3)
    {
        return "unsigned short int";
    }

    if (type == 4)
    {
        return "int";
    }

    if (type == 5)
    {
        return "unsigned char";
    }

    if (type == 6)
    {
        return "wchar_t";
    }

    if (type == 7)
    {
        return "long long int";
    }

    if (type == 8)
    {
        return "size_t";
    }

    if (type == 9)
    {
        return "float";
    }

    if (type == 10)
    {
        return "double";
    }

    if (type == 11)
    {
        return "signed int";
    }

    return "неизвестный тип";
}