%{
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

#include "ast.h"
#include "sym_table.h"
#include "typecheck.h"
#include "eval.h"
#include "errors.h"
#include "print.h"

typedef struct yy_buffer_state *YY_BUFFER_STATE;

extern YY_BUFFER_STATE yy_scan_string(const char *str);
extern void yy_delete_buffer(YY_BUFFER_STATE buffer);

int  yylex(void);
void yyerror(const char *s);
extern FILE *yyin;

int quit_flag = 0;

static SymTable *root_table;
static SymTable *cur_table; 

static Env *root_env;

extern int yylineno;
extern int token_column;

%}

%union {
    int num;
    char* str;
    double decimal;
    int boolean;
    struct ASTNode *ast;
    struct Type *id_type;
}


%token <num> NUM
%token <str> ID
%token <decimal> DECIMAL

%token <boolean> BOOLEAN
%token TYPECONST CONST
%token <str> SYS_FUNC

%token QUIT SYMBOLS DELETE

%token INT BOOLEAN_T DOUBLE
%token PLUS MINUS DEVIDE MULT POW LIST SUM
%token AND OR NOT
%token ASSIGNE
%token EQEQ NOTEQEQ GE LE GRATER LOWER
%token LPAREN RPAREN
%token NEWLINE LEX_ERROR


%type <ast> program instr assigne_t
%type <ast> expr factor arg_list
%type <id_type> type_n
%type <str> basic_op bin_op

%start program
%define parse.error verbose

%%

program
    : instr NEWLINE                         { 
        ASTNode *root = $1;
        typecheck(root, root_table);
        if (!type_equal(root->type, type_error)) {
            eval(root, root_env);
            result_output(root, root_env);
        }
        freeAST(root);
    }
    | SYMBOLS NEWLINE                       {
        print_table(root_table, root_env);
    }
    | DELETE ID NEWLINE                     {
        const char *id_name = $2;
        SymEntry *entry = lookup_symbol(root_table, id_name);

        if (entry == NULL) {
            printf("Symbole not found \"%s\"\n", id_name);
        } else {
            env_remove(root_env, entry->alias);
            remove_symbol(root_table, id_name);
            printf("Removed %s\n", id_name);
        }
        
    }
    | QUIT NEWLINE                          { 
        quit_flag = 1;
        printf("good night world!\n");
    }
    | error NEWLINE {
        yyerrok;
    }
    ;

instr 
    : assigne_t                             { $$ = $1; }
    | expr                                  { $$ = $1; }
    ;

assigne_t
    : TYPECONST type_n ID ASSIGNE expr      {
        $$ = makeAssign($3, $5, TYPECONST_SYM, $2);
        $$->row = yylineno;
        $$->col = token_column;
    }
    | TYPECONST ID ASSIGNE expr      {
        $$ = makeAssign($2, $4, TYPECONST_SYM, type_void);
        $$->row = yylineno;
        $$->col = token_column;
    }
    | CONST type_n ID ASSIGNE expr          { 
        $$ = makeAssign($3, $5, CONST_SYM, $2);
        $$->row = yylineno;
        $$->col = token_column;
    }
    | CONST ID ASSIGNE expr          { 
        $$ = makeAssign($2, $4, CONST_SYM, type_void);
        $$->row = yylineno;
        $$->col = token_column;
    }
    | type_n ID ASSIGNE expr                { 
        $$ = makeAssign($2, $4, DEFAULT_SYM, $1);
        $$->row = yylineno;
        $$->col = token_column;
    }
    | ID ASSIGNE expr                       { 
        $$ = makeAssign($1, $3, DEFAULT_SYM, type_void);
        $$->row = yylineno;
        $$->col = token_column;
    }
    | ID ID ASSIGNE expr {
        token_column = 1;
        report_error(ERROR_SYNTAX, yylineno, token_column,
                     "Mot-clé inconnu '%s'. Vouliez-vous écrire 'const' ou 'typeconst' ?",
                     $1);
        free($1);
        free($2);
        freeAST($4);
        YYERROR;
    }
    ;

type_n
    : INT                                   { $$ = type_int; }
    | BOOLEAN_T                             { $$ = type_boolean; }
    | DOUBLE                                { $$ = type_double; }
    ;

expr
    : SYS_FUNC expr                         { 
                                              $$ = makeSysFunc($1, $2);
                                              $$->row = yylineno;
                                              $$->col = token_column;
                                            }
    | LIST arg_list                         { 
                                              $$ = makeList($2); 
                                              $$->row = yylineno;
                                              $$->col = token_column;
                                            }
    | basic_op arg_list                     { 
                                              $$ = makeBasicOp($1, $2); 
                                              $$->row = yylineno;
                                              $$->col = token_column;
                                            }
    | bin_op expr expr                      { 
                                              $$ = makeBinOp($1, $2, $3);
                                              $$->row = yylineno;
                                              $$->col = token_column;
                                            }
    | factor                                { $$ = $1; }
    ;   

basic_op
    : PLUS                                  { $$ = "+"; }
    | MINUS                                 { $$ = "-"; }
    | MULT                                  { $$ = "*"; }
    | AND                                   { $$ = "and"; }
    | OR                                    { $$ = "or"; }
    ;

bin_op
    : POW                                   { $$ = "^"; }
    | DEVIDE                                { $$ = "/"; }
    | EQEQ                                  { $$ = "=="; }
    | NOTEQEQ                               { $$ = "!="; }
    | GE                                    { $$ = ">="; }
    | LE                                    { $$ = "<="; }
    | GRATER                                { $$ = ">"; }
    | LOWER                                 { $$ = "<"; }
    ;

factor
    : LPAREN expr RPAREN                    { $$ = $2; }
    | ID                                    { 
                                              $$ = makeId($1);
                                              $$->row = yylineno;
                                              $$->col = token_column;
                                            }
    | NUM                                   { $$ = makeNum($1);}
    | DECIMAL                               { $$ = makeDecimal($1); }
    | BOOLEAN                               { $$ = makeBoolean($1); }
    ;

arg_list
    : expr                                  { 
        $$ = $1; 
        $$->row = yylineno;
        $$->col = token_column;
    }
    | expr arg_list                         { 
        $$ = $1;
        $$->next = $2;
        $$->row = yylineno;
        $$->col = token_column;
    }
    ;

%%

void yyerror(const char *s) {
    if (lexical_error_occurred) {
        return;
    }

    if (strstr(s, "expecting RPAREN") != NULL) {
        report_error(ERROR_SYNTAX, yylineno, token_column,
                     "Parenthèse fermante attendue ')'");
    } else if (strstr(s, "expecting ASSIGNE") != NULL) {
        report_error(ERROR_SYNTAX, yylineno, token_column,
                     "Opérateur d'affectation attendu '='");
    } else if (strstr(s, "expecting ID") != NULL) {
        report_error(ERROR_SYNTAX, yylineno, token_column,
                     "Identifiant attendu");
    } else {
        report_error(ERROR_SYNTAX, yylineno, token_column,
                     "%s", s);
    }
}

/**
 * @brief Prints command-line usage information.
 * @param program Program executable name.
 */
static void print_usage(const char *program) {
    printf("Usage : %s [OPTIONS]\n", program);
    printf("\nOptions :\n");
    printf("  -c, --coercitif       Active la conversion implicite des types\n");
    printf("  -n, --non-coercitif   Désactive la conversion implicite des types (défaut)\n");
    printf("  -h, --help            Affiche cette aide\n");
}

/**
 * @brief Parses command-line arguments and configures coercion mode.
 * @param argc Number of command-line arguments.
 * @param argv Command-line argument array.
 * @return 0 to start the interpreter, 1 for help, -1 on error.
 */
static int parse_arguments(int argc, char **argv) {
    static const struct option long_options[] = {
        {"coerce",    no_argument, NULL, 'c'},
        {"coercitif",     no_argument, NULL, 'c'},
        {"non-coerce",    no_argument, NULL, 'n'},
        {"non-coercitif", no_argument, NULL, 'n'},
        {"help",          no_argument, NULL, 'h'},
        {NULL,            0,           NULL,  0 }
    };

    int opt;

    coercion_mode = MODE_NON_COERCITIF;

    while ((opt = getopt_long(argc, argv, "cnh", long_options, NULL)) != -1) {
        switch (opt) {
            case 'c':
                coercion_mode = MODE_COERCITIF;
                break;

            case 'n':
                coercion_mode = MODE_NON_COERCITIF;
                break;

            case 'h':
                print_usage(argv[0]);
                return 1;

            default:
                print_usage(argv[0]);
                return -1;
        }
    }

    if (optind < argc) {
        fprintf(stderr, "Argument inattendu : %s\n", argv[optind]);
        print_usage(argv[0]);
        return -1;
    }

    return 0;
}


int main(int argc, char **argv) {
    char input[4096];
    int r = 0;

    int arg_result = parse_arguments(argc, argv);

    if (arg_result == 1) {
        return EXIT_SUCCESS;
    }

    if (arg_result == -1) {
        return EXIT_FAILURE;
    }

    root_table = create_table(NULL);
    cur_table = root_table;

    root_env = create_env(NULL);

    while (!quit_flag) {
        printf(">>> ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        lexical_error_occurred = 0;

        YY_BUFFER_STATE buffer = yy_scan_string(input);
        r = yyparse();
        yy_delete_buffer(buffer);

        if (r != 0) {
            fprintf(stderr,
                "Analyse interrompue (code %d).\n", r);
        }
    }

    free_table(root_table);
    destroy_env(root_env);

    return r;
}