/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser.y"

#include <stdio.h>
#include <stdlib.h>

#include "globals.h"
#include "scan.h"
#include "symtab.h"
#include "util.h"

void yyerror(const char *message);

#define yylex getToken

static const char *currentScope = "global";
static int parseHadError;
static TreeNode *savedTree;   /* raiz da arvore, devolvida por parseProgram */

static void recordSymbol(const Identifier *identifier, ExpType type,
                         int isArray, int isFunction, const char *scope)
{
    char typeName[32];
    const char *baseType = type == Integer ? "int" : "void";

    snprintf(typeName, sizeof(typeName), "%s%s%s", baseType,
             isArray ? "[]" : "", isFunction ? " function" : "");
    st_insert(identifier->name, typeName, scope, identifier->line);
}

/* cria um no de operacao binaria: a op b */
static TreeNode *newOpNode(int op, TreeNode *a, TreeNode *b, int line)
{
    TreeNode *t = newExpNode(OpK, line);
    t->attr.op = op;
    t->child[0] = a;
    t->child[1] = b;
    return t;
}

#line 110 "parser.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* ENDFILE  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ERROR = 3,                      /* ERROR  */
  YYSYMBOL_ELSE = 4,                       /* ELSE  */
  YYSYMBOL_IF = 5,                         /* IF  */
  YYSYMBOL_INT = 6,                        /* INT  */
  YYSYMBOL_RETURN = 7,                     /* RETURN  */
  YYSYMBOL_VOID = 8,                       /* VOID  */
  YYSYMBOL_WHILE = 9,                      /* WHILE  */
  YYSYMBOL_ID = 10,                        /* ID  */
  YYSYMBOL_NUM = 11,                       /* NUM  */
  YYSYMBOL_PLUS = 12,                      /* PLUS  */
  YYSYMBOL_MINUS = 13,                     /* MINUS  */
  YYSYMBOL_TIMES = 14,                     /* TIMES  */
  YYSYMBOL_OVER = 15,                      /* OVER  */
  YYSYMBOL_LT = 16,                        /* LT  */
  YYSYMBOL_LE = 17,                        /* LE  */
  YYSYMBOL_GT = 18,                        /* GT  */
  YYSYMBOL_GE = 19,                        /* GE  */
  YYSYMBOL_EQ = 20,                        /* EQ  */
  YYSYMBOL_NE = 21,                        /* NE  */
  YYSYMBOL_ASSIGN = 22,                    /* ASSIGN  */
  YYSYMBOL_SEMI = 23,                      /* SEMI  */
  YYSYMBOL_COMMA = 24,                     /* COMMA  */
  YYSYMBOL_LPAREN = 25,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 26,                    /* RPAREN  */
  YYSYMBOL_LBRACKET = 27,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 28,                  /* RBRACKET  */
  YYSYMBOL_LBRACE = 29,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 30,                    /* RBRACE  */
  YYSYMBOL_IF_WITHOUT_ELSE = 31,           /* IF_WITHOUT_ELSE  */
  YYSYMBOL_YYACCEPT = 32,                  /* $accept  */
  YYSYMBOL_programa = 33,                  /* programa  */
  YYSYMBOL_declaracao_lista = 34,          /* declaracao_lista  */
  YYSYMBOL_declaracao = 35,                /* declaracao  */
  YYSYMBOL_id = 36,                        /* id  */
  YYSYMBOL_var_declaracao = 37,            /* var_declaracao  */
  YYSYMBOL_tipo_especificador = 38,        /* tipo_especificador  */
  YYSYMBOL_fun_declaracao = 39,            /* fun_declaracao  */
  YYSYMBOL_40_1 = 40,                      /* $@1  */
  YYSYMBOL_params = 41,                    /* params  */
  YYSYMBOL_param_lista = 42,               /* param_lista  */
  YYSYMBOL_param = 43,                     /* param  */
  YYSYMBOL_composto_decl = 44,             /* composto_decl  */
  YYSYMBOL_local_declaracoes = 45,         /* local_declaracoes  */
  YYSYMBOL_statement_lista = 46,           /* statement_lista  */
  YYSYMBOL_statement = 47,                 /* statement  */
  YYSYMBOL_expressao_decl = 48,            /* expressao_decl  */
  YYSYMBOL_selecao_decl = 49,              /* selecao_decl  */
  YYSYMBOL_iteracao_decl = 50,             /* iteracao_decl  */
  YYSYMBOL_retorno_decl = 51,              /* retorno_decl  */
  YYSYMBOL_expressao = 52,                 /* expressao  */
  YYSYMBOL_var = 53,                       /* var  */
  YYSYMBOL_simples_expressao = 54,         /* simples_expressao  */
  YYSYMBOL_relacional = 55,                /* relacional  */
  YYSYMBOL_soma_expressao = 56,            /* soma_expressao  */
  YYSYMBOL_soma = 57,                      /* soma  */
  YYSYMBOL_termo = 58,                     /* termo  */
  YYSYMBOL_mult = 59,                      /* mult  */
  YYSYMBOL_fator = 60,                     /* fator  */
  YYSYMBOL_ativacao = 61,                  /* ativacao  */
  YYSYMBOL_args = 62,                      /* args  */
  YYSYMBOL_arg_lista = 63                  /* arg_lista  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  11
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   108

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  32
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  32
/* YYNRULES -- Number of rules.  */
#define YYNRULES  68
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  110

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   286


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    93,    93,    97,    98,    99,   100,   104,   105,   109,
     113,   119,   129,   130,   135,   134,   150,   151,   155,   156,
     160,   166,   175,   184,   185,   189,   190,   194,   195,   196,
     197,   198,   199,   203,   204,   208,   214,   224,   233,   237,
     245,   251,   255,   260,   269,   273,   277,   278,   279,   280,
     281,   282,   286,   290,   294,   295,   299,   303,   307,   308,
     312,   313,   314,   315,   323,   332,   333,   337,   338
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "ENDFILE", "error", "\"invalid token\"", "ERROR", "ELSE", "IF", "INT",
  "RETURN", "VOID", "WHILE", "ID", "NUM", "PLUS", "MINUS", "TIMES", "OVER",
  "LT", "LE", "GT", "GE", "EQ", "NE", "ASSIGN", "SEMI", "COMMA", "LPAREN",
  "RPAREN", "LBRACKET", "RBRACKET", "LBRACE", "RBRACE", "IF_WITHOUT_ELSE",
  "$accept", "programa", "declaracao_lista", "declaracao", "id",
  "var_declaracao", "tipo_especificador", "fun_declaracao", "$@1",
  "params", "param_lista", "param", "composto_decl", "local_declaracoes",
  "statement_lista", "statement", "expressao_decl", "selecao_decl",
  "iteracao_decl", "retorno_decl", "expressao", "var", "simples_expressao",
  "relacional", "soma_expressao", "soma", "termo", "mult", "fator",
  "ativacao", "args", "arg_lista", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-61)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-18)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
      23,   -16,   -61,   -61,    26,    27,   -61,   -61,    32,   -61,
     -61,   -61,    30,   -61,   -61,   -14,   -61,   -61,    -6,    22,
     -61,    -6,   -19,    31,    43,   -61,    67,    49,   -61,   -61,
      24,    41,    -6,    -6,    46,    -6,   -61,   -61,   -61,   -61,
     -61,   -61,   -61,   -61,    -6,    -6,   -61,   -61,    -6,    47,
      32,    50,    51,   -61,   -61,   -61,    56,    53,    61,   -61,
     -61,   -61,    25,    49,   -61,    44,    62,    54,   -61,    -6,
     -61,    64,   -61,   -61,   -61,   -61,   -61,    54,   -61,    32,
      11,   -14,    70,    65,     0,    69,   -61,   -61,   -61,   -61,
     -61,   -61,   -61,   -61,    72,   -61,    -6,   -61,    73,    -6,
     -61,    71,   -61,    74,    45,    45,    94,   -61,    45,   -61
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,    12,    13,     0,     0,     4,     7,     0,     8,
       6,     1,     0,     3,     9,    14,     5,    10,     0,     0,
      63,     0,    42,     0,    61,    41,    45,    53,    57,    62,
       0,     0,    66,     0,     0,     0,    54,    55,    47,    46,
      48,    49,    50,    51,     0,     0,    58,    59,     0,    13,
       0,     0,    16,    19,    60,    68,     0,    65,     0,    11,
      40,    61,    44,    52,    56,    20,     0,     0,    64,     0,
      43,     0,    24,    15,    18,    67,    21,    26,    23,     0,
       0,     0,     0,     0,     0,     0,    34,    22,    28,    25,
      27,    29,    30,    31,     0,    32,     0,    38,     0,     0,
      33,     0,    39,     0,     0,     0,    35,    37,     0,    36
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -61,   -61,   -61,    96,    -7,    28,   -28,   -61,   -61,   -61,
     -61,    35,    33,   -61,   -61,   -60,   -61,   -61,   -61,   -61,
     -18,    13,   -61,   -61,    59,   -61,    63,   -61,    58,   -61,
     -61,   -61
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     4,     5,     6,    22,     7,     8,     9,    19,    51,
      52,    53,    88,    77,    80,    89,    90,    91,    92,    93,
      94,    24,    25,    44,    26,    45,    27,    48,    28,    29,
      56,    57
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      23,    15,    50,    31,    14,    20,    32,    10,    33,    17,
      14,    20,    82,    18,    55,    58,    83,    60,    84,    21,
      85,    14,    20,    97,     1,    21,    11,    -2,    12,     2,
       2,     3,    49,     2,    86,     3,    21,    36,    37,    50,
      72,    87,    14,    65,   106,   107,    82,    30,   109,    79,
      83,    75,    84,    16,    85,    14,    20,    61,    61,    34,
       2,    61,     3,    46,    47,    35,    98,    54,    86,    59,
      21,    71,    81,   -17,    72,    67,    66,    69,   101,    36,
      37,   103,    68,    38,    39,    40,    41,    42,    43,    70,
      96,    72,    76,    95,    99,   100,   102,   104,   108,    73,
     105,    13,    74,    62,     0,    78,    64,     0,    63
};

static const yytype_int8 yycheck[] =
{
      18,     8,    30,    21,    10,    11,    25,    23,    27,    23,
      10,    11,     1,    27,    32,    33,     5,    35,     7,    25,
       9,    10,    11,    23,     1,    25,     0,     0,     1,     6,
       6,     8,     8,     6,    23,     8,    25,    12,    13,    67,
      29,    30,    10,    50,   104,   105,     1,    25,   108,    77,
       5,    69,     7,    23,     9,    10,    11,    44,    45,    28,
       6,    48,     8,    14,    15,    22,    84,    26,    23,    23,
      25,    27,    79,    26,    29,    24,    26,    24,    96,    12,
      13,    99,    26,    16,    17,    18,    19,    20,    21,    28,
      25,    29,    28,    23,    25,    23,    23,    26,     4,    66,
      26,     5,    67,    44,    -1,    77,    48,    -1,    45
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     1,     6,     8,    33,    34,    35,    37,    38,    39,
      23,     0,     1,    35,    10,    36,    23,    23,    27,    40,
      11,    25,    36,    52,    53,    54,    56,    58,    60,    61,
      25,    52,    25,    27,    28,    22,    12,    13,    16,    17,
      18,    19,    20,    21,    55,    57,    14,    15,    59,     8,
      38,    41,    42,    43,    26,    52,    62,    63,    52,    23,
      52,    53,    56,    58,    60,    36,    26,    24,    26,    24,
      28,    27,    29,    44,    43,    52,    28,    45,    37,    38,
      46,    36,     1,     5,     7,     9,    23,    30,    44,    47,
      48,    49,    50,    51,    52,    23,    25,    23,    52,    25,
      23,    52,    23,    52,    26,    26,    47,    47,     4,    47
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    32,    33,    34,    34,    34,    34,    35,    35,    36,
      37,    37,    38,    38,    40,    39,    41,    41,    42,    42,
      43,    43,    44,    45,    45,    46,    46,    47,    47,    47,
      47,    47,    47,    48,    48,    49,    49,    50,    51,    51,
      52,    52,    53,    53,    54,    54,    55,    55,    55,    55,
      55,    55,    56,    56,    57,    57,    58,    58,    59,    59,
      60,    60,    60,    60,    61,    62,    62,    63,    63
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     3,     2,     1,     1,     1,
       3,     6,     1,     1,     0,     7,     1,     1,     3,     1,
       2,     4,     4,     2,     0,     2,     0,     1,     1,     1,
       1,     1,     2,     2,     1,     5,     7,     5,     2,     3,
       3,     1,     1,     4,     3,     1,     1,     1,     1,     1,
       1,     1,     3,     1,     1,     1,     3,     1,     1,     1,
       3,     1,     1,     1,     4,     1,     0,     3,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  switch (yykind)
    {
    case YYSYMBOL_ID: /* ID  */
#line 87 "parser.y"
            { free(((*yyvaluep).identifier).name); }
#line 1063 "parser.c"
        break;

    case YYSYMBOL_declaracao_lista: /* declaracao_lista  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1069 "parser.c"
        break;

    case YYSYMBOL_declaracao: /* declaracao  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1075 "parser.c"
        break;

    case YYSYMBOL_id: /* id  */
#line 87 "parser.y"
            { free(((*yyvaluep).identifier).name); }
#line 1081 "parser.c"
        break;

    case YYSYMBOL_var_declaracao: /* var_declaracao  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1087 "parser.c"
        break;

    case YYSYMBOL_fun_declaracao: /* fun_declaracao  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1093 "parser.c"
        break;

    case YYSYMBOL_params: /* params  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1099 "parser.c"
        break;

    case YYSYMBOL_param_lista: /* param_lista  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1105 "parser.c"
        break;

    case YYSYMBOL_param: /* param  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1111 "parser.c"
        break;

    case YYSYMBOL_composto_decl: /* composto_decl  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1117 "parser.c"
        break;

    case YYSYMBOL_local_declaracoes: /* local_declaracoes  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1123 "parser.c"
        break;

    case YYSYMBOL_statement_lista: /* statement_lista  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1129 "parser.c"
        break;

    case YYSYMBOL_statement: /* statement  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1135 "parser.c"
        break;

    case YYSYMBOL_expressao_decl: /* expressao_decl  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1141 "parser.c"
        break;

    case YYSYMBOL_selecao_decl: /* selecao_decl  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1147 "parser.c"
        break;

    case YYSYMBOL_iteracao_decl: /* iteracao_decl  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1153 "parser.c"
        break;

    case YYSYMBOL_retorno_decl: /* retorno_decl  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1159 "parser.c"
        break;

    case YYSYMBOL_expressao: /* expressao  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1165 "parser.c"
        break;

    case YYSYMBOL_var: /* var  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1171 "parser.c"
        break;

    case YYSYMBOL_simples_expressao: /* simples_expressao  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1177 "parser.c"
        break;

    case YYSYMBOL_soma_expressao: /* soma_expressao  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1183 "parser.c"
        break;

    case YYSYMBOL_termo: /* termo  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1189 "parser.c"
        break;

    case YYSYMBOL_fator: /* fator  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1195 "parser.c"
        break;

    case YYSYMBOL_ativacao: /* ativacao  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1201 "parser.c"
        break;

    case YYSYMBOL_args: /* args  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1207 "parser.c"
        break;

    case YYSYMBOL_arg_lista: /* arg_lista  */
#line 88 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1213 "parser.c"
        break;

      default:
        break;
    }
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= ENDFILE)
    {
      yychar = ENDFILE;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* programa: declaracao_lista  */
#line 93 "parser.y"
                     { savedTree = (yyvsp[0].node); }
#line 1508 "parser.c"
    break;

  case 3: /* declaracao_lista: declaracao_lista declaracao  */
#line 97 "parser.y"
                                { (yyval.node) = appendSibling((yyvsp[-1].node), (yyvsp[0].node)); }
#line 1514 "parser.c"
    break;

  case 4: /* declaracao_lista: declaracao  */
#line 98 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 1520 "parser.c"
    break;

  case 5: /* declaracao_lista: declaracao_lista error SEMI  */
#line 99 "parser.y"
                                  { yyerrok; (yyval.node) = (yyvsp[-2].node); }
#line 1526 "parser.c"
    break;

  case 6: /* declaracao_lista: error SEMI  */
#line 100 "parser.y"
                 { yyerrok; (yyval.node) = NULL; }
#line 1532 "parser.c"
    break;

  case 7: /* declaracao: var_declaracao  */
#line 104 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1538 "parser.c"
    break;

  case 8: /* declaracao: fun_declaracao  */
#line 105 "parser.y"
                     { (yyval.node) = (yyvsp[0].node); }
#line 1544 "parser.c"
    break;

  case 9: /* id: ID  */
#line 109 "parser.y"
       { (yyval.identifier) = (yyvsp[0].identifier); }
#line 1550 "parser.c"
    break;

  case 10: /* var_declaracao: tipo_especificador id SEMI  */
#line 114 "parser.y"
    {
        recordSymbol(&(yyvsp[-1].identifier), (yyvsp[-2].type), 0, 0, currentScope);
        (yyval.node) = newDeclNode(VarK, (yyvsp[-2].type), (yyvsp[-1].identifier).line);
        (yyval.node)->attr.name = (yyvsp[-1].identifier).name;
    }
#line 1560 "parser.c"
    break;

  case 11: /* var_declaracao: tipo_especificador id LBRACKET expressao RBRACKET SEMI  */
#line 120 "parser.y"
    {
        recordSymbol(&(yyvsp[-4].identifier), (yyvsp[-5].type), 1, 0, currentScope);
        (yyval.node) = newDeclNode(ArrVarK, (yyvsp[-5].type), (yyvsp[-4].identifier).line);
        (yyval.node)->attr.name = (yyvsp[-4].identifier).name;
        (yyval.node)->child[0] = (yyvsp[-2].node);
    }
#line 1571 "parser.c"
    break;

  case 12: /* tipo_especificador: INT  */
#line 129 "parser.y"
        { (yyval.type) = Integer; }
#line 1577 "parser.c"
    break;

  case 13: /* tipo_especificador: VOID  */
#line 130 "parser.y"
           { (yyval.type) = Void; }
#line 1583 "parser.c"
    break;

  case 14: /* $@1: %empty  */
#line 135 "parser.y"
    {
        recordSymbol(&(yyvsp[0].identifier), (yyvsp[-1].type), 0, 1, "global");
        currentScope = (yyvsp[0].identifier).name;
    }
#line 1592 "parser.c"
    break;

  case 15: /* fun_declaracao: tipo_especificador id $@1 LPAREN params RPAREN composto_decl  */
#line 140 "parser.y"
    {
        currentScope = "global";
        (yyval.node) = newDeclNode(FunK, (yyvsp[-6].type), (yyvsp[-5].identifier).line);
        (yyval.node)->attr.name = (yyvsp[-5].identifier).name;
        (yyval.node)->child[0] = (yyvsp[-2].node);
        (yyval.node)->child[1] = (yyvsp[0].node);
    }
#line 1604 "parser.c"
    break;

  case 16: /* params: param_lista  */
#line 150 "parser.y"
                { (yyval.node) = (yyvsp[0].node); }
#line 1610 "parser.c"
    break;

  case 17: /* params: VOID  */
#line 151 "parser.y"
           { (yyval.node) = NULL; }
#line 1616 "parser.c"
    break;

  case 18: /* param_lista: param_lista COMMA param  */
#line 155 "parser.y"
                            { (yyval.node) = appendSibling((yyvsp[-2].node), (yyvsp[0].node)); }
#line 1622 "parser.c"
    break;

  case 19: /* param_lista: param  */
#line 156 "parser.y"
            { (yyval.node) = (yyvsp[0].node); }
#line 1628 "parser.c"
    break;

  case 20: /* param: tipo_especificador id  */
#line 161 "parser.y"
    {
        recordSymbol(&(yyvsp[0].identifier), (yyvsp[-1].type), 0, 0, currentScope);
        (yyval.node) = newDeclNode(ParamK, (yyvsp[-1].type), (yyvsp[0].identifier).line);
        (yyval.node)->attr.name = (yyvsp[0].identifier).name;
    }
#line 1638 "parser.c"
    break;

  case 21: /* param: tipo_especificador id LBRACKET RBRACKET  */
#line 167 "parser.y"
    {
        recordSymbol(&(yyvsp[-2].identifier), (yyvsp[-3].type), 1, 0, currentScope);
        (yyval.node) = newDeclNode(ArrParamK, (yyvsp[-3].type), (yyvsp[-2].identifier).line);
        (yyval.node)->attr.name = (yyvsp[-2].identifier).name;
    }
#line 1648 "parser.c"
    break;

  case 22: /* composto_decl: LBRACE local_declaracoes statement_lista RBRACE  */
#line 176 "parser.y"
    {
        (yyval.node) = newStmtNode(CompoundK, (yylsp[-3]).first_line);
        (yyval.node)->child[0] = (yyvsp[-2].node);
        (yyval.node)->child[1] = (yyvsp[-1].node);
    }
#line 1658 "parser.c"
    break;

  case 23: /* local_declaracoes: local_declaracoes var_declaracao  */
#line 184 "parser.y"
                                     { (yyval.node) = appendSibling((yyvsp[-1].node), (yyvsp[0].node)); }
#line 1664 "parser.c"
    break;

  case 24: /* local_declaracoes: %empty  */
#line 185 "parser.y"
             { (yyval.node) = NULL; }
#line 1670 "parser.c"
    break;

  case 25: /* statement_lista: statement_lista statement  */
#line 189 "parser.y"
                              { (yyval.node) = appendSibling((yyvsp[-1].node), (yyvsp[0].node)); }
#line 1676 "parser.c"
    break;

  case 26: /* statement_lista: %empty  */
#line 190 "parser.y"
             { (yyval.node) = NULL; }
#line 1682 "parser.c"
    break;

  case 27: /* statement: expressao_decl  */
#line 194 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1688 "parser.c"
    break;

  case 28: /* statement: composto_decl  */
#line 195 "parser.y"
                    { (yyval.node) = (yyvsp[0].node); }
#line 1694 "parser.c"
    break;

  case 29: /* statement: selecao_decl  */
#line 196 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1700 "parser.c"
    break;

  case 30: /* statement: iteracao_decl  */
#line 197 "parser.y"
                    { (yyval.node) = (yyvsp[0].node); }
#line 1706 "parser.c"
    break;

  case 31: /* statement: retorno_decl  */
#line 198 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1712 "parser.c"
    break;

  case 32: /* statement: error SEMI  */
#line 199 "parser.y"
                 { yyerrok; (yyval.node) = NULL; }
#line 1718 "parser.c"
    break;

  case 33: /* expressao_decl: expressao SEMI  */
#line 203 "parser.y"
                   { (yyval.node) = (yyvsp[-1].node); }
#line 1724 "parser.c"
    break;

  case 34: /* expressao_decl: SEMI  */
#line 204 "parser.y"
           { (yyval.node) = NULL; }
#line 1730 "parser.c"
    break;

  case 35: /* selecao_decl: IF LPAREN expressao RPAREN statement  */
#line 209 "parser.y"
    {
        (yyval.node) = newStmtNode(IfK, (yylsp[-4]).first_line);
        (yyval.node)->child[0] = (yyvsp[-2].node);
        (yyval.node)->child[1] = (yyvsp[0].node);
    }
#line 1740 "parser.c"
    break;

  case 36: /* selecao_decl: IF LPAREN expressao RPAREN statement ELSE statement  */
#line 215 "parser.y"
    {
        (yyval.node) = newStmtNode(IfK, (yylsp[-6]).first_line);
        (yyval.node)->child[0] = (yyvsp[-4].node);
        (yyval.node)->child[1] = (yyvsp[-2].node);
        (yyval.node)->child[2] = (yyvsp[0].node);
    }
#line 1751 "parser.c"
    break;

  case 37: /* iteracao_decl: WHILE LPAREN expressao RPAREN statement  */
#line 225 "parser.y"
    {
        (yyval.node) = newStmtNode(WhileK, (yylsp[-4]).first_line);
        (yyval.node)->child[0] = (yyvsp[-2].node);
        (yyval.node)->child[1] = (yyvsp[0].node);
    }
#line 1761 "parser.c"
    break;

  case 38: /* retorno_decl: RETURN SEMI  */
#line 234 "parser.y"
    {
        (yyval.node) = newStmtNode(ReturnK, (yylsp[-1]).first_line);
    }
#line 1769 "parser.c"
    break;

  case 39: /* retorno_decl: RETURN expressao SEMI  */
#line 238 "parser.y"
    {
        (yyval.node) = newStmtNode(ReturnK, (yylsp[-2]).first_line);
        (yyval.node)->child[0] = (yyvsp[-1].node);
    }
#line 1778 "parser.c"
    break;

  case 40: /* expressao: var ASSIGN expressao  */
#line 246 "parser.y"
    {
        (yyval.node) = newExpNode(AssignK, (yylsp[-1]).first_line);
        (yyval.node)->child[0] = (yyvsp[-2].node);
        (yyval.node)->child[1] = (yyvsp[0].node);
    }
#line 1788 "parser.c"
    break;

  case 41: /* expressao: simples_expressao  */
#line 251 "parser.y"
                        { (yyval.node) = (yyvsp[0].node); }
#line 1794 "parser.c"
    break;

  case 42: /* var: id  */
#line 256 "parser.y"
    {
        (yyval.node) = newExpNode(IdK, (yyvsp[0].identifier).line);
        (yyval.node)->attr.name = (yyvsp[0].identifier).name;
    }
#line 1803 "parser.c"
    break;

  case 43: /* var: id LBRACKET expressao RBRACKET  */
#line 261 "parser.y"
    {
        (yyval.node) = newExpNode(ArrIdK, (yyvsp[-3].identifier).line);
        (yyval.node)->attr.name = (yyvsp[-3].identifier).name;
        (yyval.node)->child[0] = (yyvsp[-1].node);
    }
#line 1813 "parser.c"
    break;

  case 44: /* simples_expressao: soma_expressao relacional soma_expressao  */
#line 270 "parser.y"
    {
        (yyval.node) = newOpNode((yyvsp[-1].op), (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-1]).first_line);
    }
#line 1821 "parser.c"
    break;

  case 45: /* simples_expressao: soma_expressao  */
#line 273 "parser.y"
                     { (yyval.node) = (yyvsp[0].node); }
#line 1827 "parser.c"
    break;

  case 46: /* relacional: LE  */
#line 277 "parser.y"
         { (yyval.op) = LE; }
#line 1833 "parser.c"
    break;

  case 47: /* relacional: LT  */
#line 278 "parser.y"
         { (yyval.op) = LT; }
#line 1839 "parser.c"
    break;

  case 48: /* relacional: GT  */
#line 279 "parser.y"
         { (yyval.op) = GT; }
#line 1845 "parser.c"
    break;

  case 49: /* relacional: GE  */
#line 280 "parser.y"
         { (yyval.op) = GE; }
#line 1851 "parser.c"
    break;

  case 50: /* relacional: EQ  */
#line 281 "parser.y"
         { (yyval.op) = EQ; }
#line 1857 "parser.c"
    break;

  case 51: /* relacional: NE  */
#line 282 "parser.y"
         { (yyval.op) = NE; }
#line 1863 "parser.c"
    break;

  case 52: /* soma_expressao: soma_expressao soma termo  */
#line 287 "parser.y"
    {
        (yyval.node) = newOpNode((yyvsp[-1].op), (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-1]).first_line);
    }
#line 1871 "parser.c"
    break;

  case 53: /* soma_expressao: termo  */
#line 290 "parser.y"
            { (yyval.node) = (yyvsp[0].node); }
#line 1877 "parser.c"
    break;

  case 54: /* soma: PLUS  */
#line 294 "parser.y"
            { (yyval.op) = PLUS; }
#line 1883 "parser.c"
    break;

  case 55: /* soma: MINUS  */
#line 295 "parser.y"
            { (yyval.op) = MINUS; }
#line 1889 "parser.c"
    break;

  case 56: /* termo: termo mult fator  */
#line 300 "parser.y"
    {
        (yyval.node) = newOpNode((yyvsp[-1].op), (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-1]).first_line);
    }
#line 1897 "parser.c"
    break;

  case 57: /* termo: fator  */
#line 303 "parser.y"
            { (yyval.node) = (yyvsp[0].node); }
#line 1903 "parser.c"
    break;

  case 58: /* mult: TIMES  */
#line 307 "parser.y"
           { (yyval.op) = TIMES; }
#line 1909 "parser.c"
    break;

  case 59: /* mult: OVER  */
#line 308 "parser.y"
           { (yyval.op) = OVER; }
#line 1915 "parser.c"
    break;

  case 60: /* fator: LPAREN expressao RPAREN  */
#line 312 "parser.y"
                            { (yyval.node) = (yyvsp[-1].node); }
#line 1921 "parser.c"
    break;

  case 61: /* fator: var  */
#line 313 "parser.y"
          { (yyval.node) = (yyvsp[0].node); }
#line 1927 "parser.c"
    break;

  case 62: /* fator: ativacao  */
#line 314 "parser.y"
               { (yyval.node) = (yyvsp[0].node); }
#line 1933 "parser.c"
    break;

  case 63: /* fator: NUM  */
#line 316 "parser.y"
    {
        (yyval.node) = newExpNode(ConstK, (yylsp[0]).first_line);
        (yyval.node)->attr.val = (yyvsp[0].number);
    }
#line 1942 "parser.c"
    break;

  case 64: /* ativacao: id LPAREN args RPAREN  */
#line 324 "parser.y"
    {
        (yyval.node) = newExpNode(CallK, (yyvsp[-3].identifier).line);
        (yyval.node)->attr.name = (yyvsp[-3].identifier).name;
        (yyval.node)->child[0] = (yyvsp[-1].node);
    }
#line 1952 "parser.c"
    break;

  case 65: /* args: arg_lista  */
#line 332 "parser.y"
              { (yyval.node) = (yyvsp[0].node); }
#line 1958 "parser.c"
    break;

  case 66: /* args: %empty  */
#line 333 "parser.y"
             { (yyval.node) = NULL; }
#line 1964 "parser.c"
    break;

  case 67: /* arg_lista: arg_lista COMMA expressao  */
#line 337 "parser.y"
                              { (yyval.node) = appendSibling((yyvsp[-2].node), (yyvsp[0].node)); }
#line 1970 "parser.c"
    break;

  case 68: /* arg_lista: expressao  */
#line 338 "parser.y"
                { (yyval.node) = (yyvsp[0].node); }
#line 1976 "parser.c"
    break;


#line 1980 "parser.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= ENDFILE)
        {
          /* Return failure if at end of input.  */
          if (yychar == ENDFILE)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 341 "parser.y"


int parseProgram(TreeNode **tree)
{
    int status;

    parseHadError = 0;
    savedTree = NULL;
    status = yyparse();
    *tree = savedTree;
    return parseHadError ? 1 : status;
}

void yyerror(const char *message)
{
    (void)message;
    parseHadError = 1;
    if (yychar == ERROR)
        return;

    fprintf(stderr, "ERRO SINTÁTICO: %s LINHA: %d\n", tokenString, lineno);
}
