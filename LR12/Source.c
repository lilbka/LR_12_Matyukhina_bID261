#define _CRT_SECURE_NO_WARNINGS
#include <locale.h>
#include <stdio.h>
#include <stddef.h>

unsigned long long get_pointer_size(int type);

// задание 3
size_t step_int(int* p);
size_t step_double(double* p);
size_t step_char(char* p);
size_t step_ld(long double* p);
size_t step_su(short unsigned int* p);
size_t step_bool(_Bool* p);

// задание 4
float* inc_ptr(float* p); // ptr_a++
float* plus4_ptr(float* p); // ptr_a + 4
float* minus2_ptr(float* p); // ptr_a - 2
int collect_step2(float* arr, int n, float* out);   // проход с шагом 2
int collect_reverse(float* arr, int n, float* out); // обратный проход

// задание 5
int get_bytes(const void* ptr, size_t size, unsigned char* out);

int main()
{
    setlocale(LC_ALL, "RUS");

    int choice;
    unsigned long long size;

    printf("1 - указатель на char\n");
    printf("2 - указатель на int\n");
    printf("3 - указатель на double\n");
    printf("выберите тип: ");
    scanf("%d", &choice);

    size = get_pointer_size(choice);

    if (choice == 1)
    {
        printf("размер указателя на char: %llu байт\n\n\n", size);
    }
    else if (choice == 2)
    {
        printf("размер указателя на int: %llu байт\n\n\n", size);
    }
    else if (choice == 3)
    {
        printf("размер указателя на double: %llu байт\n\n\n", size);
    }
    else
    {
        printf("неверный выбор.\n\n\n");
    }

    // задание 2

    float PI = 3.14159, * p1, * p2; // объявлены два указателя с типом float 

    p1 = p2 = &PI; // сначала p2 получает адрес PI, потом p1. в результате они оба указывают на одну и ту же переменную

    printf("По адресу p1=%p хранится *p1=%g\n\n\n", p1, *p1);

    printf("По адресу p2=%p хранится *p2=%g\n\n\n", p2, *p2);

    // значения p1 и p2 будут одинаковы

    // задание 3

    int x;
    printf("введите начальное значение x: ");
    scanf("%d", &x);

    int* pa = &x;
    printf("до: адрес %p, значение *pa = %d\n", (void*)pa, *pa);
    size_t shift_int_val = step_int(pa);
    printf("сдвиг указателя типа int при ++: %zu байт\n", shift_int_val);
    printf("после ++: %p\n", (void*)(pa + 1));
    printf("после --: %p, *pa = %d\n\n", (void*)pa, *pa);

    // double
    double d = 3.14;
    double* pd = &d;
    size_t shift_d = step_double(pd);
    printf("адрес до: %p, значение *pd = %.2lf\n", (void*)pd, *pd);
    printf("сдвиг при ++: %zu байт\n\n", shift_d);

    // char
    char c = 'A';
    char* pc = &c;
    size_t shift_c = step_char(pc);
    printf("адрес до: %p, значение *pc = %c\n", (void*)pc, *pc);
    printf("сдвиг при ++: %zu байт\n\n", shift_c);

    // long double
    long double ld = 1.5L;
    long double* pld = &ld;
    size_t shift_ld_val = step_ld(pld);
    printf("адрес до: %p, значение *pld = %.2Lf\n", (void*)pld, *pld);
    printf("сдвиг при ++: %zu байт\n\n", shift_ld_val);

    // short unsigned int
    short unsigned int su = 10;
    short unsigned int* psu = &su;
    size_t shift_su_val = step_su(psu);
    printf("адрес до: %p, значение *psu = %hu\n", (void*)psu, *psu);
    printf("сдвиг при ++: %zu байт\n\n", shift_su_val);

    // _Bool
    _Bool b = 1;
    _Bool* pb = &b;
    size_t shift_b = step_bool(pb);
    printf("адрес до: %p, значение *pb = %d\n", (void*)pb, (int)*pb);
    printf("сдвиг при ++: %zu байт\n\n\n", shift_b);

    // задание 4
    // 4.1
    float array[10] = { 1.1, 2.2, 3.3, 4.4, 5.5, 6.6, 7.7, 8.8, 9.9, 10.1 };
    float* ptr_a;

    printf("array = %p\n", (void*)array);
    printf("&array[0] = %p\n", (void*)&array[0]);
    printf("&array = %p\n", (void*)&array);

    // 4.2
    ptr_a = array; // установили на начало
    printf("ptr_a = %p, *ptr_a = %.1f\n", (void*)ptr_a, *ptr_a);

    ptr_a = inc_ptr(ptr_a); // ptr_a++
    printf("после ptr_a++: ptr_a = %p, *ptr_a = %.1f\n", (void*)ptr_a, *ptr_a);

    float* q = plus4_ptr(ptr_a); // ptr_a + 4 (не меняет ptr_a)
    printf("ptr_a + 4 = %p, *(ptr_a + 4) = %.1f\n", (void*)q, *q);

    q = minus2_ptr(ptr_a); // ptr_a - 2
    printf("ptr_a - 2 = %p", (void*)q);
    if (q >= array && q < array + 10)
    {
        printf(", *(ptr_a - 2) = %.1f\n\n", *q);
    }

    else
    {
        printf(" — вне границ массива, разыменование недопустимо\n\n");
    }

    // 4.3
    float out2[10];
    int cnt2 = collect_step2(array, 10, out2);
    printf("элементы с шагом 2: ");
    for (int i = 0; i < cnt2; i++)
    {
        printf("%.1f ", out2[i]);
    }

    printf("\n\n");

    // 4.4
    float out_rev[10];
    int cnt_rev = collect_reverse(array, 10, out_rev);
    printf(" элементы в обратном порядке: ");
    for (int i = 0; i < cnt_rev; i++)
    {
        printf("%.1f ", out_rev[i]);
    }

    printf("\n");

    // задание 5
    int x5 = 0x12345678;
    unsigned char bytes[16];

    int n = get_bytes(&x5, sizeof(x5), bytes);

    printf("x = 0x%08x, размер %d байт\n", x5, n);
    printf("порядок байтов по адресам (от младшего к старшему):\n");
    for (int i = 0; i < n; i++)
    {
        printf("a+%d: %.2x\n", i, bytes[i]);
    }

    printf("\nвывод как в исходной программе (a+3, a+2, a+1, a):\n");
    for (int i = n - 1; i >= 0; i--)
    {
        printf("%.2x\n", bytes[i]);
    }

    if (bytes[0] == 0x78)
    {
        printf("\nсистема: Little-Endian (младший байт по младшему адресу)\n\n");
    }
    else
    {
        printf("\nсистема: Big-Endian (старший байт по младшему адресу)\n\n");
    }

    int vi = 12345;
    float vf = 12345.0f;
    double vd = 12345.0;

    int ni = get_bytes(&vi, sizeof(vi), bytes);
    printf("int 12345 (%d байт):", ni);
    for (int i = 0; i < ni; i++)
    {
        printf("%02X ", bytes[i]);
    }
    printf("\n");

    int nf = get_bytes(&vf, sizeof(vf), bytes);
    printf("float 12345.0 (%d байт):", nf);
    for (int i = 0; i < nf; i++)
    {
        printf("%02X ", bytes[i]);
    }
    printf("\n");

    int nd = get_bytes(&vd, sizeof(vd), bytes);
    printf("double 12345.0 (%d байт):", nd);
    for (int i = 0; i < nd; i++)
    {
        printf("%02X ", bytes[i]);
    }
    printf("\n");


    return 0;
}

unsigned long long get_pointer_size(int type)
{
    if (type == 1)
    {
        return sizeof(char*);
    }

    if (type == 2)
    {
        return sizeof(int*);
    }

    if (type == 3)
    {
        return sizeof(double*);
    }

    return 0;
}

size_t step_int(int* p)
{
    int* before = p;
    p++;
    return (size_t)((char*)p - (char*)before);
}

size_t step_double(double* p)
{
    double* before = p;
    p++;
    return (size_t)((char*)p - (char*)before);
}

size_t step_char(char* p)
{
    char* before = p;
    p++;
    return (size_t)(p - before);
}

size_t step_ld(long double* p)
{
    long double* before = p;
    p++;
    return (size_t)((char*)p - (char*)before);
}

size_t step_su(short unsigned int* p)
{
    short unsigned int* before = p;
    p++;
    return (size_t)((char*)p - (char*)before);
}

size_t step_bool(_Bool* p)
{
    _Bool* before = p;
    p++;
    return (size_t)((char*)p - (char*)before);
}

float* inc_ptr(float* p)
{
    p++;
    return p;
}

float* plus4_ptr(float* p)
{
    return p + 4;
}

float* minus2_ptr(float* p)
{
    return p - 2;
}

int collect_step2(float* arr, int n, float* out)
{
    int count = 0;
    for (float* p = arr; p < arr + n; p += 2)
    {
        out[count++] = *p;
    }
    return count;
}

int collect_reverse(float* arr, int n, float* out)
{
    int count = 0;
    float* p = arr + n; // указатель на элемент после последнего
    while (p > arr)
    {
        p--; // декремент
        out[count++] = *p;
    }
    return count;
}

int get_bytes(const void* ptr, size_t size, unsigned char* out)
{
    const unsigned char* p = (const unsigned char*)ptr;
    for (size_t i = 0; i < size; i++)
    {
        out[i] = p[i];
    }
    return (int)size;
}