#include "reflect.h"

int main() {
    typedef struct {
        int32_t id;
    } ID;

    ID acc = {0};

    // Регистрация метаданных структуры
    static const RefField account_fields[] = {
        REF_FIELD_INT32(ID, id),
    };

    static const RefStruct idMeta = REF_STRUCT_DEF(ID, account_fields);

    // Имитация заполнения из CSV или JSON по именам полей
    const RefField *f;
    if ((f = ref_find_field(&idMeta, "id")))       ref_set_from_str(&acc, f, "42");

    ref_print(&acc, &idMeta);

    // Автоматическая очистка всех char * полей
    ref_free_fields(&acc, &idMeta);
}