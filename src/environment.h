
/**
 * @file environment.h
 * @brief Runtime values, variables and execution environments.
 *
 * Defines runtime value types, value conversion operations,
 * variable storage and environment management.
 */

#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include<stdlib.h>
#include<stdio.h>

/** @brief Accesses the number of elements in a variable's list. */
#define LIST_LEN value.data.list.size

/** @brief Accesses the element buffer of a variable's list. */
#define LIST_TAB value.data.list.elements

/** @brief Accesses an integer list element from a Value. */
#define VALUE_TAB_INT(v, i)      ((int*) v.data.list.elements)[i]

/** @brief Accesses a boolean list element from a Value. */
#define VALUE_TAB_BOOLEAN(v, i)  ((int*) v.data.list.elements)[i]

/** @brief Accesses a double list element from a Value. */
#define VALUE_TAB_DOUBLE(v, i)   ((double*) v.data.list.elements)[i]

/** @brief Accesses an integer list element from a Variable pointer. */
#define LIST_TAB_INT(a, i)      ((int*) a->LIST_TAB)[i]

/** @brief Accesses a boolean list element from a Variable pointer. */
#define LIST_TAB_BOOLEAN(a, i)  ((int*) a->LIST_TAB)[i]

/** @brief Accesses a double list element from a Variable pointer. */
#define LIST_TABLE_DOUBLE(a, i) ((double*) a->LIST_TAB)[i]


/**
 * @brief Represents the supported runtime value types.
 */
typedef enum {
    VAL_INT,          /**< Integer value. */
    VAL_DOUBLE,       /**< Double-precision floating-point value. */
    VAL_BOOLEAN,      /**< Boolean value. */
    VAL_VOID,         /**< Absence of a value. */
    VAL_LIST_INT,     /**< List of integer values. */
    VAL_LIST_DOUBLE,  /**< List of double values. */
    VAL_LIST_BOOLEAN  /**< List of boolean values. */
} ValueKind;


/**
 * @brief Represents a runtime value.
 *
 * Stores either a primitive value or a dynamically allocated
 * list of elements. The kind field determines which union
 * member is valid.
 */
typedef struct Value {
    ValueKind kind; /**< Runtime type of the value. */

    union {
        int i;       /**< Integer value. */
        double d;    /**< Double value. */
        int boolean; /**< Boolean value. */

        struct {
            int size;       /**< Number of elements in the list. */
            void* elements; /**< Dynamically allocated element buffer. */
        } list;             /**< List value. */

    } data; /**< Value data associated with the runtime type. */

} Value;


/**
 * @brief Represents a variable stored in an execution environment.
 *
 * Variables are identified by unique aliases and organized
 * as a singly linked list.
 */
typedef struct Variable {
    int alias;             /**< Variable identifier. */
    Value value;           /**< Current runtime value. */
    struct Variable* next; /**< Next variable in the environment. */
} Variable;


/**
 * @brief Represents an execution environment.
 *
 * Contains a linked list of local variables and an optional
 * reference to a parent environment.
 *
 * @note Variable lookup currently operates only on local variables.
 */
typedef struct Env {
    Variable *variables; /**< First variable in the environment. */
    struct Env *parent;  /**< Parent environment, or NULL. */
} Env;


/**
 * @brief Creates a copy of a runtime value.
 *
 * Primitive values are copied directly. List values are copied
 * into a newly allocated element buffer.
 *
 * @param v Value to copy.
 * @return Independent copy of the supplied value.
 *
 * @pre v must not be NULL.
 * @note The caller is responsible for managing the copied list buffer.
 */
Value copy_value(Value *v);


/**
 * @brief Converts an integer value to a double value in place.
 *
 * @param v Value to convert.
 * @pre v must reference a value of kind VAL_INT.
 * @post The value kind is VAL_DOUBLE.
 */
void value_int_to_double(Value *v);


/**
 * @brief Converts a double value to an integer value in place.
 *
 * The fractional part is discarded by truncation toward zero.
 *
 * @param v Value to convert.
 * @pre v must reference a value of kind VAL_DOUBLE.
 * @pre The truncated value must be representable as an int.
 * @post The value kind is VAL_INT.
 */
void value_double_to_int(Value *v);


/**
 * @brief Converts a boolean value to an integer value in place.
 *
 * @param v Value to convert.
 * @pre v must reference a value of kind VAL_BOOLEAN.
 * @post The value kind is VAL_INT.
 */
void value_boolean_to_int(Value *v);


/**
 * @brief Converts an integer value to a boolean value in place.
 *
 * @param v Value to convert.
 * @pre v must reference a value of kind VAL_INT.
 * @post The value kind is VAL_BOOLEAN.
 */
void value_int_to_boolean(Value *v);


/**
 * @brief Converts an integer list to a double list in place.
 *
 * Allocates a new double element buffer, converts each integer
 * element and releases the original element buffer.
 *
 * @param v List value to convert.
 * @pre v must reference a value of kind VAL_LIST_INT.
 * @post The value kind is VAL_LIST_DOUBLE.
 * @post The number of elements remains unchanged.
 *
 * @note Terminates the program if memory allocation fails.
 */
void value_list_i_to_list_d(Value *v);


/**
 * @brief Creates an empty execution environment.
 *
 * @param parent Parent environment, or NULL for a root environment.
 * @return Pointer to the newly allocated environment.
 *
 * @note Terminates the program if memory allocation fails.
 */
Env* create_env(Env *parent);


/**
 * @brief Destroys an execution environment.
 *
 * Releases all local variables, their dynamically allocated
 * list values and the environment itself.
 *
 * @param env Environment to destroy.
 * @pre env must not be NULL.
 *
 * @note The parent environment is not destroyed.
 */
void destroy_env(Env *env);


/**
 * @brief Declares a variable in the local environment.
 *
 * Creates a new variable and inserts it at the beginning
 * of the environment's variable list.
 *
 * @param env Target environment.
 * @param alias Identifier of the variable.
 * @param v Initial runtime value.
 *
 * @note Ownership of dynamically allocated value data is
 * transferred to the environment.
 * @note Existing aliases are not checked for duplicates.
 */
void env_declare(Env *env, int alias, Value v);


/**
 * @brief Searches for a variable in the local environment.
 *
 * @param env Environment to search.
 * @param alias Identifier of the requested variable.
 * @return Pointer to the stored value, or NULL if not found.
 *
 * @note Parent environments are not searched.
 * @note The returned pointer refers to environment-owned data.
 */
Value* env_lookup(Env *env, int alias);


/**
 * @brief Updates an existing variable in the local environment.
 *
 * Releases the previous list buffer, if applicable, before
 * replacing the stored value.
 *
 * @param env Target environment.
 * @param alias Identifier of the variable to update.
 * @param v New runtime value.
 *
 * @pre The new value must not share ownership of the previous
 * dynamically allocated element buffer.
 *
 * @note If the variable does not exist, no operation is performed.
 * @note Ownership of dynamically allocated value data is transferred
 * to the environment only if the variable is found.
 */
void env_set(Env *env, int alias, Value v);


/**
 * @brief Removes a variable from the local environment.
 *
 * Detaches the variable from the linked list and releases
 * its allocated resources.
 *
 * @param env Target environment.
 * @param alias Identifier of the variable to remove.
 *
 * @pre env must not be NULL.
 * @pre The environment must contain at least one variable.
 *
 * @note If the variable is not found, no operation is performed.
 * @note Parent environments are not searched.
 */
void env_remove(Env *env, int alias);

#endif /* ENVIRONMENT_H */
