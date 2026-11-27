/**
 * @file print.h
 * @brief Symbol table display interface.
 *
 * Defines column headers, formatting constants and functions
 * for displaying symbols and their runtime values.
 */

#include"sym_table.h"
#include"environment.h"

/** @brief Header of the identifier column. */
#define ID_HEADER "Identifiant"

/** @brief Header of the symbol format column. */
#define FORMAT_HEADER "Format"

/** @brief Header of the symbol alias column. */
#define ALIAS_HEADER "Alias"

/** @brief Header of the symbol type column. */
#define TYPE_HEADER "Type"

/** @brief Header of the runtime value column. */
#define VALUE_HEADER "Valeur"

/** @brief Maximum buffer size for formatting runtime values. */
#define VALUE_BUFFER_SIZE 4096

/**
 * @brief Defines the column indices of the symbol table.
 */
enum {
    COL_NAME,    /**< Symbol identifier column. */
    COL_FORMAT,  /**< Symbol declaration format column. */
    COL_ALIAS,   /**< Symbol alias column. */
    COL_TYPE,    /**< Symbol type column. */
    COL_VALUE,   /**< Runtime value column. */
    COL_COUNT    /**< Total number of columns. */
};

/**
 * @brief Displays the symbol table and associated runtime values.
 *
 * Traverses all symbol table buckets and retrieves runtime
 * values from the supplied execution environment using aliases.
 *
 * Column widths are calculated dynamically according to the
 * headers and formatted contents of each column.
 *
 * @param t Symbol table to display.
 * @param env Execution environment containing runtime values.
 *
 * @note If t is NULL, no output is produced.
 * @note If env is NULL or a runtime value cannot be found,
 * the corresponding value is displayed as "<undefined>".
 * @note Output is written to the standard output stream.
 */
void print_table(SymTable *t, Env *env);