#include"print.h"

const char* sym_format_to_string(SymFormat format) {
    switch (format) {
        case DEFAULT_SYM:   return "";
        case CONST_SYM:     return "CONST";
        case TYPECONST_SYM: return "TYPECONST";
        default:            return "<Error>";
    }
}

void value_to_string(const Value *v, char *buffer, size_t size) {
    if (size == 0)
        return;

    if (v == NULL) {
        snprintf(buffer, size, "<undefined>");
        return;
    }

    switch (v->kind) {
        case VAL_INT:
            snprintf(buffer, size, "%d", v->data.i);
            return;

        case VAL_DOUBLE:
            snprintf(buffer, size, "%g", v->data.d);
            return;

        case VAL_BOOLEAN:
            snprintf(buffer, size, "%s",
                     v->data.boolean ? "true" : "false");
            return;

        case VAL_VOID:
            snprintf(buffer, size, "void");
            return;

        case VAL_LIST_INT:
        case VAL_LIST_DOUBLE:
        case VAL_LIST_BOOLEAN:
            break;

        default:
            snprintf(buffer, size, "<error>");
            return;
    }

    /* Format list elements */
    size_t offset = 0;

    buffer[offset++] = '[';
    buffer[offset] = '\0';

    for (int i = 0; i < v->data.list.size; i++) {
        if (offset >= size - 1)
            return;

        const char *separator = i == 0 ? "" : ", ";
        int written = 0;

        switch (v->kind) {
            case VAL_LIST_INT:
                written = snprintf(
                    buffer + offset, size - offset,
                    "%s%d", separator,
                    ((int *)v->data.list.elements)[i]);
                break;

            case VAL_LIST_DOUBLE:
                written = snprintf(
                    buffer + offset, size - offset,
                    "%s%g", separator,
                    ((double *)v->data.list.elements)[i]);
                break;

            case VAL_LIST_BOOLEAN:
                written = snprintf(
                    buffer + offset, size - offset,
                    "%s%s", separator,
                    ((int *)v->data.list.elements)[i]
                        ? "true" : "false");
                break;

            default:
                return;
        }

        if (written < 0 || (size_t)written >= size - offset)
            return;

        offset += written;
    }

    snprintf(buffer + offset, size - offset, "]");
}


static void print_separator(const size_t *widths, size_t count) {
    putchar('+');

    for (size_t i = 0; i < count; i++) {
        for (size_t j = 0; j < widths[i] + 2;    j++) {
            putchar('-');
        }

        putchar('+');
    }

    putchar('\n');
}

int intlen(int n) {
    int rep;

    if (n == 0) {
        rep = 1;
    } else {
        rep = 1;
        while (n > 10) {
            rep++;
            n /= 10;
        }
    }

    return rep;
}

void print_table(SymTable *t, Env *env) {
    if (t == NULL)
        return;

    const char *headers[COL_COUNT] = {
        ID_HEADER,
        FORMAT_HEADER,
        ALIAS_HEADER,
        TYPE_HEADER,
        VALUE_HEADER
    };

    size_t widths[COL_COUNT];

    char value_buffer[VALUE_BUFFER_SIZE];
    char alias_buffer[32];

    /* Initialize column widths */
    for (int i = 0; i < COL_COUNT; i++) {
        widths[i] = strlen(headers[i]);
    }

    /* Calculate column widths */
    for (int i = 0; i < TABLE_SIZE; i++) {
        for (SymEntry *entry = t->buckets[i];
             entry != NULL;
             entry = entry->next) {

            Value *value = env
                ? env_lookup(env, entry->alias)
                : NULL;

            value_to_string(value, value_buffer,
                            sizeof(value_buffer));

            snprintf(alias_buffer, sizeof(alias_buffer),
                     "%d", entry->alias);

            const char *columns[COL_COUNT] = {
                entry->name,
                sym_format_to_string(entry->format),
                alias_buffer,
                type_to_string(entry->type),
                value_buffer
            };

            for (int j = 0; j < COL_COUNT; j++) {
                size_t length = strlen(columns[j]);

                if (length > widths[j])
                    widths[j] = length;
            }
        }
    }

    /* Print header */
    print_separator(widths, COL_COUNT);

    putchar('|');

    for (int i = 0; i < COL_COUNT; i++) {
        printf(" %-*s |", (int)widths[i], headers[i]);
    }

    putchar('\n');

    print_separator(widths, COL_COUNT);

    /* Print symbols and their values */
    for (int i = 0; i < TABLE_SIZE; i++) {
        for (SymEntry *entry = t->buckets[i];
             entry != NULL;
             entry = entry->next) {

            Value *value = env
                ? env_lookup(env, entry->alias)
                : NULL;

            value_to_string(value, value_buffer,
                            sizeof(value_buffer));

            snprintf(alias_buffer, sizeof(alias_buffer),
                     "%d", entry->alias);

            const char *columns[COL_COUNT] = {
                entry->name,
                sym_format_to_string(entry->format),
                alias_buffer,
                type_to_string(entry->type),
                value_buffer
            };

            putchar('|');

            for (int j = 0; j < COL_COUNT; j++) {
                printf(" %-*s |",
                       (int)widths[j], columns[j]);
            }

            putchar('\n');
        }
    }

    print_separator(widths, COL_COUNT);
}