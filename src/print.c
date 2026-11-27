/**
 * @file print.c
 * @brief Implementation of symbol table and runtime value formatting.
 *
 * Provides functions for converting symbol formats and runtime
 * values into readable strings and displaying symbol table
 * contents as a dynamically sized ASCII table.
 */

#include"print.h"

/**
 * @brief Converts a symbol declaration format to a string.
 *
 * @param format Symbol declaration format.
 * @return String representation of the supplied format.
 *
 * @retval "" Default mutable symbol.
 * @retval "CONST" Constant symbol.
 * @retval "TYPECONST" Symbol with a fixed type.
 * @retval "<Error>" Unsupported symbol format.
 *
 * @note The returned string must not be modified or freed.
 */
const char* sym_format_to_string(SymFormat format) {
    switch (format) {
        case DEFAULT_SYM:   return "";
        case CONST_SYM:     return "CONST";
        case TYPECONST_SYM: return "TYPECONST";
        default:            return "<Error>";
    }
}

/**
 * @brief Formats a runtime value into a character buffer.
 *
 * Supports integer, double, boolean, void and list values.
 * Lists are represented using square brackets with elements
 * separated by commas.
 *
 * @param v Runtime value to format, or NULL if undefined.
 * @param buffer Destination character buffer.
 * @param size Total capacity of the destination buffer in bytes.
 *
 * @pre buffer must reference writable memory when size is nonzero.
 * @pre For list values, size must be at least 2.
 * @pre List values must contain a valid element buffer.
 *
 * @note If size is zero, no output is written.
 * @note If v is NULL, "<undefined>" is written.
 * @note Unsupported value kinds are represented as "<error>".
 * @warning The representation may be truncated if the destination
 * buffer is too small. Truncated lists may omit the closing bracket.
 */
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


/**
 * @brief Prints a horizontal ASCII table separator.
 *
 * Generates a separator using plus signs and hyphens.
 * Each column includes two additional characters for padding.
 *
 * @param widths Array containing the width of each column.
 * @param count Number of columns.
 *
 * @pre widths must contain at least count elements.
 * @note Output is written to the standard output stream.
 */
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

/**
 * @brief Estimates the number of decimal digits in an integer.
 *
 * Repeatedly divides the supplied integer by ten to determine
 * its decimal length.
 *
 * @param n Integer to process.
 * @return Estimated number of decimal digits.
 *
 * @warning Negative integers are not handled correctly.
 * @warning The current implementation undercounts positive
 * integers whose leading digits are 10, including 10 and 100.
 */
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