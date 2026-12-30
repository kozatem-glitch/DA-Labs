#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

typedef unsigned long long ull;

typedef struct KeyVal
{
    int key;
    ull val;
}KeyVal;

typedef struct Vector
{
    KeyVal* data;
    size_t capacity;
    size_t size;
}Vector;

Vector *VectorCreate(size_t initial_capacity);
bool VectorIsEmpty(Vector *vec);
size_t VectorSize(Vector *vec);
KeyVal VectorGet(Vector *vec, size_t index);
void VectorSet(Vector *vec, size_t index, KeyVal value);
bool VectorPushBack(Vector *vec, KeyVal value);
void VectorResize(Vector *vec, size_t size);
bool VectorIsEqual(Vector *vec1, Vector *vec2);
void VectorDestroy(Vector **vec);

Vector *VectorCreate(size_t initial_capacity)
{
    if (initial_capacity < 10) 
    {
        initial_capacity = 10;
    }
    
    Vector *vec = (Vector*)malloc(sizeof(Vector));
    if (vec == NULL) 
    {
        exit(EXIT_FAILURE);
    }
    
    vec->capacity = initial_capacity;
    vec->size = 0;
    vec->data = (KeyVal*)calloc(initial_capacity, sizeof(KeyVal));
    
    if (vec->data == NULL) 
    {
        free(vec);
        exit(EXIT_FAILURE);
    }
    
    return vec;
}

bool VectorIsEmpty(Vector *vec)
{
    return vec->size == 0ull;
}

size_t VectorSize(Vector *vec)
{
    return vec->size;
}

KeyVal VectorGet(Vector *vec, size_t index)
{
    if (index >= vec->size)
    {
        fprintf(stderr, "Index out of range\n");
        KeyVal err = {-1, 1};
        return err;
    }
    else
    {
        return vec->data[index];
    }
}
void VectorSet(Vector *vec, size_t index, KeyVal value)
{
    if (index >= vec->size)
    {
        fprintf(stderr, "Index out of range\n");
    }
    else
    {
        vec->data[index] = value; 
    }
}

bool VectorPushBack(Vector *vec, KeyVal value)
{
    if (vec == NULL) 
    {
        return false;
    }
    
    if (vec->size >= vec->capacity) 
    {
        VectorResize(vec, vec->size + 1);
    }
    
    vec->data[vec->size] = value;
    vec->size++;
    return true;
}

void VectorResize(Vector *vec, size_t size) 
{
    if (size <= vec->capacity) 
    {
        vec->size = size;
        return;
    }
    size_t maxCapacity = SIZE_MAX / sizeof(KeyVal);
    size_t potentialCapacity = vec->capacity * 2;
    
    if (vec->capacity > maxCapacity / 2) 
    {
        potentialCapacity = maxCapacity;
    }
    if (size > potentialCapacity) 
    {
        potentialCapacity = size;  
    }
    
    KeyVal *buffer = (KeyVal*)realloc(vec->data, potentialCapacity * sizeof(KeyVal));
    if (buffer == NULL) 
    {
        exit(EXIT_FAILURE);
    }
    
    vec->data = buffer;
    vec->capacity = potentialCapacity;
}

bool VectorIsEqual(Vector *vec1, Vector *vec2) 
{
    if (vec1->size == vec2->size) 
    {
        for (size_t i = 0; i < vec1->size; ++i) 
        {
            if ((vec1->data[i].key != vec2->data[i].key) || (vec1->data[i].val != vec2->data[i].val)) 
            {
                return false;
            }
        }

        return true;
    }

    return false;
}

void VectorDestroy(Vector **vec) 
{
    if (vec == NULL || *vec == NULL) 
    {
        return;
    }
    
    free((*vec)->data);   
    free(*vec);
    *vec = NULL;
}


void usage(char* program_name)
{
    printf("Usage :[%s]\n", program_name);
}

void radixSort(Vector* v, size_t n)
{
    if (n < 2) 
    {
        return;
    }

    int max = 0;
    for (size_t i = 0; i < n; i++)
    {
        if (v->data[i].key > max) 
        {
            max = v->data[i].key;
        }
    }

    Vector* output = VectorCreate(n);
    output->size = n;

    for (int exp = 1; max / exp > 0; exp *= 10)
    {
        size_t count[10] = {0};
        for (size_t i = 0; i < n; i++)
        {
            count[(v->data[i].key / exp) % 10]++;
        }
        for (size_t d = 1; d < 10; d++)
        {
            count[d] += count[d - 1];
        }

        for (int i = (int)n - 1; i >= 0; i--)
        {
            size_t digit = (v->data[i].key / exp) % 10;
            output->data[count[digit] - 1] = v->data[i];
            count[digit]--;
        }

        for (size_t i = 0; i < n; i++)
        {
            v->data[i] = output->data[i];
        }
    }

    VectorDestroy(&output);
}
int main(int argc, char** argv)
{
    if (argc != 1)
    {
        usage(argv[0]);
        return 1;
    }

    Vector* v = VectorCreate(100);

    char first;
    int num;
    char suffix[3];
    unsigned long long value;

    while (scanf(" %c %d %2s %llu", &first, &num, suffix, &value) == 4) 
    {
        KeyVal data;
        data.key = (suffix[1] - 'A') + (suffix[0] - 'A') * 26 + (num % 10) * 26 * 26 + ((num / 10) % 10) * 26 * 26 * 10 + (num / 100) * 26 * 26 * 10 * 10 + (first - 'A') * 26 * 26 * 10 * 10 * 10;
        data.val = value;
        VectorPushBack(v, data);
    }

    radixSort(v, v->size);

    for (size_t i = 0; i < v->size; i++)
    {
        char frst = (v->data[i].key / (26 * 26 * 1000)) + 'A';
        int num = ((v->data[i].key / (26 * 26)) % 1000);
        char scnd = (v->data[i].key % (26 * 26)) / 26 + 'A';
        char thrd = (v->data[i].key % 26) + 'A';
        printf("%c %03d %c%c\t%llu\n", frst, num, scnd, thrd, v->data[i].val);
    }
    VectorDestroy(&v);

    return 0;
}
