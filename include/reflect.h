#ifndef REFLECT_H
#define REFLECT_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

// Поддерживаемые типы данных
typedef enum {
    REF_INT32,
    REF_INT64,
    REF_DOUBLE,
    REF_BOOL,
    REF_STR_BUF, // char field[N]
    REF_STR_PTR  // char *field
} RefType;

// Метаданные одного поля
typedef struct {
    const char *name; // Имя поля в C (или внешнее имя)
    RefType type;     // Тип поля
    size_t offset;    // Смещение (offsetof)
    size_t size;      // Размер поля (sizeof)
} RefField;

// Метаданные всей структуры
typedef struct {
    const char *struct_name;
    size_t struct_size;
    const RefField *fields;
    size_t field_count;
} RefStruct;

// Удобные макросы для регистрации полей с проверкой типов на этапе компиляции
#define REF_FIELD_INT32(st, f)   { #f, REF_INT32,   offsetof(st, f), sizeof(((st *)0)->f) }
#define REF_FIELD_INT64(st, f)   { #f, REF_INT64,   offsetof(st, f), sizeof(((st *)0)->f) }
#define REF_FIELD_DOUBLE(st, f)  { #f, REF_DOUBLE,  offsetof(st, f), sizeof(((st *)0)->f) }
#define REF_FIELD_BOOL(st, f)    { #f, REF_BOOL,    offsetof(st, f), sizeof(((st *)0)->f) }
#define REF_FIELD_STR_BUF(st, f) { #f, REF_STR_BUF, offsetof(st, f), sizeof(((st *)0)->f) }
#define REF_FIELD_STR_PTR(st, f) { #f, REF_STR_PTR, offsetof(st, f), sizeof(((st *)0)->f) }

#define REF_STRUCT_DEF(st, fields_arr) { \
    .struct_name = #st, \
    .struct_size = sizeof(st), \
    .fields = (fields_arr), \
    .field_count = sizeof(fields_arr) / sizeof((fields_arr)[0]) \
}

const RefField *ref_find_field(const RefStruct *meta, const char *name);
bool ref_set_from_str(void *instance, const RefField *field, const char *val_str);
void ref_free_fields(void *instance, const RefStruct *meta);
void ref_print(const void *instance, const RefStruct *meta);

#endif