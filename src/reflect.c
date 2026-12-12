#define _POSIX_C_SOURCE 200809L
#include "reflect.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const RefField *ref_find_field(const RefStruct *meta, const char *name) {
    for (size_t i = 0; i < meta->field_count; i++) {
        if (strcmp(meta->fields[i].name, name) == 0) {
            return &meta->fields[i];
        }
    }
    return NULL;
}

bool ref_set_from_str(void *instance, const RefField *field, const char *val_str) {
    if (!instance || !field || !val_str) return false;

    char *ptr = (char *)instance + field->offset;
    char *endptr = NULL;

    switch (field->type) {
        case REF_INT32:
            *(int32_t *)ptr = (int32_t)strtol(val_str, &endptr, 10);
            return endptr != val_str;

        case REF_INT64:
            *(int64_t *)ptr = (int64_t)strtoll(val_str, &endptr, 10);
            return endptr != val_str;

        case REF_DOUBLE:
            *(double *)ptr = strtod(val_str, &endptr);
            return endptr != val_str;

        case REF_BOOL:
            if (strcmp(val_str, "true") == 0 || strcmp(val_str, "1") == 0) {
                *(bool *)ptr = true;
                return true;
            }
            if (strcmp(val_str, "false") == 0 || strcmp(val_str, "0") == 0) {
                *(bool *)ptr = false;
                return true;
            }
            return false;

        case REF_STR_BUF:
            snprintf(ptr, field->size, "%s", val_str);
            return true;

        case REF_STR_PTR: {
            char **str_ptr = (char **)ptr;
            free(*str_ptr);
            *str_ptr = strdup(val_str);
            return *str_ptr != NULL;
        }
    }
    return false;
}

void ref_free_fields(void *instance, const RefStruct *meta) {
    if (!instance || !meta) return;

    for (size_t i = 0; i < meta->field_count; i++) {
        if (meta->fields[i].type == REF_STR_PTR) {
            char **str_ptr = (char **)((char *)instance + meta->fields[i].offset);
            free(*str_ptr);
            *str_ptr = NULL;
        }
    }
}

void ref_print(const void *instance, const RefStruct *meta) {
    printf("%s {\n", meta->struct_name);
    for (size_t i = 0; i < meta->field_count; i++) {
        const RefField *f = &meta->fields[i];
        const char *ptr = (const char *)instance + f->offset;

        printf("  %s: ", f->name);
        switch (f->type) {
            case REF_INT32:   printf("%d\n", *(const int32_t *)ptr); break;
            case REF_INT64:   printf("%ld\n", *(const int64_t *)ptr); break;
            case REF_DOUBLE:  printf("%.2f\n", *(const double *)ptr); break;
            case REF_BOOL:    printf("%s\n", *(const bool *)ptr ? "true" : "false"); break;
            case REF_STR_BUF: printf("\"%s\"\n", ptr); break;
            case REF_STR_PTR: {
                const char *s = *(const char *const *)ptr;
                printf("%s\n", s ? s : "NULL");
                break;
            }
        }
    }
    printf("}\n");
}