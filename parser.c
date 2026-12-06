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
#include "util.h"

void yyerror(const char *message);

#define yylex getToken

static int parseHadError;
static TreeNode *savedTree;   /* raiz da arvore, devolvida por parseProgram */

/* cria um no de operacao binaria: a op b */
static TreeNode *newOpNode(int op, TreeNode *a, TreeNode *b, int line)
{
    TreeNode *t = newExpNode(OpK, line);
    t->attr.op = op;
    t->child[0] = a;
    t->child[1] = b;
    return t;
}

#line 97 "parser.c"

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
  YYSYMBOL_params = 40,                    /* params  */
  YYSYMBOL_param_lista = 41,               /* param_lista  */
  YYSYMBOL_param = 42,                     /* param  */
  YYSYMBOL_composto_decl = 43,             /* composto_decl  */
  YYSYMBOL_local_declaracoes = 44,         /* local_declaracoes  */
  YYSYMBOL_statement_lista = 45,           /* statement_lista  */
  YYSYMBOL_statement = 46,                 /* statement  */
  YYSYMBOL_expressao_decl = 47,            /* expressao_decl  */
  YYSYMBOL_selecao_decl = 48,              /* selecao_decl  */
  YYSYMBOL_iteracao_decl = 49,             /* iteracao_decl  */
  YYSYMBOL_retorno_decl = 50,              /* retorno_decl  */
  YYSYMBOL_expressao = 51,                 /* expressao  */
  YYSYMBOL_var = 52,                       /* var  */
  YYSYMBOL_simples_expressao = 53,         /* simples_expressao  */
  YYSYMBOL_relacional = 54,                /* relacional  */
  YYSYMBOL_soma_expressao = 55,            /* soma_expressao  */
  YYSYMBOL_soma = 56,                      /* soma  */
  YYSYMBOL_termo = 57,                     /* termo  */
  YYSYMBOL_mult = 58,                      /* mult  */
  YYSYMBOL_fator = 59,                     /* fator  */
  YYSYMBOL_ativacao = 60,                  /* ativacao  */
  YYSYMBOL_args = 61,                      /* args  */
  YYSYMBOL_arg_lista = 62                  /* arg_lista  */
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
#define YYLAST   112

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  32
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  31
/* YYNRULES -- Number of rules.  */
#define YYNRULES  67
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  109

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
       0,    80,    80,    84,    85,    86,    87,    91,    92,    96,
     100,   105,   114,   115,   119,   129,   130,   134,   135,   139,
     144,   152,   161,   162,   166,   167,   171,   172,   173,   174,
     175,   176,   180,   181,   185,   191,   201,   210,   214,   222,
     228,   232,   237,   246,   250,   254,   255,   256,   257,   258,
     259,   263,   267,   271,   272,   276,   280,   284,   285,   289,
     290,   291,   292,   300,   309,   310,   314,   315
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
  "var_declaracao", "tipo_especificador", "fun_declaracao", "params",
  "param_lista", "param", "composto_decl", "local_declaracoes",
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

#define YYPACT_NINF (-60)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-17)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
      45,    -8,   -60,   -60,    43,    41,   -60,   -60,    50,   -60,
     -60,   -60,    44,   -60,   -60,     2,   -60,   -60,    10,    29,
      46,    50,    47,    63,   -60,   -60,    29,     8,    52,    49,
     -60,    65,    51,   -60,   -60,    48,    59,    55,    64,    29,
      29,    66,    29,   -60,   -60,   -60,   -60,   -60,   -60,   -60,
     -60,    29,    29,   -60,   -60,    29,    67,   -60,   -60,   -60,
     -60,   -60,    68,    69,    70,   -60,   -60,   -60,    56,    51,
     -60,   -60,    55,   -60,    29,   -60,   -60,    50,     1,   -60,
     -14,    73,    72,    -6,    74,   -60,   -60,   -60,   -60,   -60,
     -60,   -60,   -60,    77,   -60,    29,   -60,    78,    29,   -60,
      76,   -60,    79,    27,    27,    87,   -60,    27,   -60
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,    12,    13,     0,     0,     4,     7,     0,     8,
       6,     1,     0,     3,     9,     0,     5,    10,     0,     0,
      13,     0,     0,    15,    18,    62,     0,    41,     0,    60,
      40,    44,    52,    56,    61,    19,     0,     0,     0,    65,
       0,     0,     0,    53,    54,    46,    45,    47,    48,    49,
      50,     0,     0,    57,    58,     0,     0,    23,    14,    17,
      59,    67,     0,    64,     0,    11,    39,    60,    43,    51,
      55,    20,    25,    63,     0,    42,    22,     0,     0,    66,
       0,     0,     0,     0,     0,    33,    21,    27,    24,    26,
      28,    29,    30,     0,    31,     0,    37,     0,     0,    32,
       0,    38,     0,     0,     0,    34,    36,     0,    35
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -60,   -60,   -60,    98,    -7,    20,   -15,   -60,   -60,   -60,
      37,    71,   -60,   -60,   -59,   -60,   -60,   -60,   -60,   -19,
       7,   -60,   -60,    53,   -60,    54,   -60,    57,   -60,   -60,
     -60
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     4,     5,     6,    27,     7,     8,     9,    22,    23,
      24,    87,    72,    78,    88,    89,    90,    91,    92,    93,
      29,    30,    51,    31,    52,    32,    55,    33,    34,    62,
      63
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      28,    15,    81,    21,    14,    25,    82,    38,    83,    17,
      84,    14,    25,    19,    35,    10,     2,    96,    20,    26,
      61,    64,    21,    66,    85,    17,    26,    18,    81,    19,
      57,    86,    82,    39,    83,    40,    84,    14,    25,    14,
      25,    -2,    12,    11,   105,   106,     1,     2,   108,     3,
      85,     2,    26,     3,    26,    79,    57,    77,    67,    67,
      14,     2,    67,     3,    97,    53,    54,    16,    43,    44,
      80,    42,   -16,    36,    59,    56,   100,    43,    44,   102,
      41,    45,    46,    47,    48,    49,    50,    37,    57,    65,
      60,   107,    76,    74,    73,    71,    94,    95,    75,    98,
      99,   101,   103,    13,    68,   104,    69,    58,     0,     0,
       0,     0,    70
};

static const yytype_int8 yycheck[] =
{
      19,     8,     1,    18,    10,    11,     5,    26,     7,    23,
       9,    10,    11,    27,    21,    23,     6,    23,     8,    25,
      39,    40,    37,    42,    23,    23,    25,    25,     1,    27,
      29,    30,     5,    25,     7,    27,     9,    10,    11,    10,
      11,     0,     1,     0,   103,   104,     1,     6,   107,     8,
      23,     6,    25,     8,    25,    74,    29,    72,    51,    52,
      10,     6,    55,     8,    83,    14,    15,    23,    12,    13,
      77,    22,    26,    26,    37,    27,    95,    12,    13,    98,
      28,    16,    17,    18,    19,    20,    21,    24,    29,    23,
      26,     4,    72,    24,    26,    28,    23,    25,    28,    25,
      23,    23,    26,     5,    51,    26,    52,    36,    -1,    -1,
      -1,    -1,    55
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     1,     6,     8,    33,    34,    35,    37,    38,    39,
      23,     0,     1,    35,    10,    36,    23,    23,    25,    27,
       8,    38,    40,    41,    42,    11,    25,    36,    51,    52,
      53,    55,    57,    59,    60,    36,    26,    24,    51,    25,
      27,    28,    22,    12,    13,    16,    17,    18,    19,    20,
      21,    54,    56,    14,    15,    58,    27,    29,    43,    42,
      26,    51,    61,    62,    51,    23,    51,    52,    55,    57,
      59,    28,    44,    26,    24,    28,    37,    38,    45,    51,
      36,     1,     5,     7,     9,    23,    30,    43,    46,    47,
      48,    49,    50,    51,    23,    25,    23,    51,    25,    23,
      51,    23,    51,    26,    26,    46,    46,     4,    46
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    32,    33,    34,    34,    34,    34,    35,    35,    36,
      37,    37,    38,    38,    39,    40,    40,    41,    41,    42,
      42,    43,    44,    44,    45,    45,    46,    46,    46,    46,
      46,    46,    47,    47,    48,    48,    49,    50,    50,    51,
      51,    52,    52,    53,    53,    54,    54,    54,    54,    54,
      54,    55,    55,    56,    56,    57,    57,    58,    58,    59,
      59,    59,    59,    60,    61,    61,    62,    62
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     3,     2,     1,     1,     1,
       3,     6,     1,     1,     6,     1,     1,     3,     1,     2,
       4,     4,     2,     0,     2,     0,     1,     1,     1,     1,
       1,     2,     2,     1,     5,     7,     5,     2,     3,     3,
       1,     1,     4,     3,     1,     1,     1,     1,     1,     1,
       1,     3,     1,     1,     1,     3,     1,     1,     1,     3,
       1,     1,     1,     4,     1,     0,     3,     1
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
#line 74 "parser.y"
            { free(((*yyvaluep).identifier).name); }
#line 1051 "parser.c"
        break;

    case YYSYMBOL_declaracao_lista: /* declaracao_lista  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1057 "parser.c"
        break;

    case YYSYMBOL_declaracao: /* declaracao  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1063 "parser.c"
        break;

    case YYSYMBOL_id: /* id  */
#line 74 "parser.y"
            { free(((*yyvaluep).identifier).name); }
#line 1069 "parser.c"
        break;

    case YYSYMBOL_var_declaracao: /* var_declaracao  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1075 "parser.c"
        break;

    case YYSYMBOL_fun_declaracao: /* fun_declaracao  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1081 "parser.c"
        break;

    case YYSYMBOL_params: /* params  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1087 "parser.c"
        break;

    case YYSYMBOL_param_lista: /* param_lista  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1093 "parser.c"
        break;

    case YYSYMBOL_param: /* param  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1099 "parser.c"
        break;

    case YYSYMBOL_composto_decl: /* composto_decl  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1105 "parser.c"
        break;

    case YYSYMBOL_local_declaracoes: /* local_declaracoes  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1111 "parser.c"
        break;

    case YYSYMBOL_statement_lista: /* statement_lista  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1117 "parser.c"
        break;

    case YYSYMBOL_statement: /* statement  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1123 "parser.c"
        break;

    case YYSYMBOL_expressao_decl: /* expressao_decl  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1129 "parser.c"
        break;

    case YYSYMBOL_selecao_decl: /* selecao_decl  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1135 "parser.c"
        break;

    case YYSYMBOL_iteracao_decl: /* iteracao_decl  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1141 "parser.c"
        break;

    case YYSYMBOL_retorno_decl: /* retorno_decl  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1147 "parser.c"
        break;

    case YYSYMBOL_expressao: /* expressao  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1153 "parser.c"
        break;

    case YYSYMBOL_var: /* var  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1159 "parser.c"
        break;

    case YYSYMBOL_simples_expressao: /* simples_expressao  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1165 "parser.c"
        break;

    case YYSYMBOL_soma_expressao: /* soma_expressao  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1171 "parser.c"
        break;

    case YYSYMBOL_termo: /* termo  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1177 "parser.c"
        break;

    case YYSYMBOL_fator: /* fator  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1183 "parser.c"
        break;

    case YYSYMBOL_ativacao: /* ativacao  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1189 "parser.c"
        break;

    case YYSYMBOL_args: /* args  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1195 "parser.c"
        break;

    case YYSYMBOL_arg_lista: /* arg_lista  */
#line 75 "parser.y"
            { freeTree(((*yyvaluep).node)); }
#line 1201 "parser.c"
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
#line 80 "parser.y"
                     { savedTree = (yyvsp[0].node); endLine = (yylsp[0]).last_line; }
#line 1496 "parser.c"
    break;

  case 3: /* declaracao_lista: declaracao_lista declaracao  */
#line 84 "parser.y"
                                { (yyval.node) = appendSibling((yyvsp[-1].node), (yyvsp[0].node)); }
#line 1502 "parser.c"
    break;

  case 4: /* declaracao_lista: declaracao  */
#line 85 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 1508 "parser.c"
    break;

  case 5: /* declaracao_lista: declaracao_lista error SEMI  */
#line 86 "parser.y"
                                  { yyerrok; (yyval.node) = (yyvsp[-2].node); }
#line 1514 "parser.c"
    break;

  case 6: /* declaracao_lista: error SEMI  */
#line 87 "parser.y"
                 { yyerrok; (yyval.node) = NULL; }
#line 1520 "parser.c"
    break;

  case 7: /* declaracao: var_declaracao  */
#line 91 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1526 "parser.c"
    break;

  case 8: /* declaracao: fun_declaracao  */
#line 92 "parser.y"
                     { (yyval.node) = (yyvsp[0].node); }
#line 1532 "parser.c"
    break;

  case 9: /* id: ID  */
#line 96 "parser.y"
       { (yyval.identifier) = (yyvsp[0].identifier); }
#line 1538 "parser.c"
    break;

  case 10: /* var_declaracao: tipo_especificador id SEMI  */
#line 101 "parser.y"
    {
        (yyval.node) = newDeclNode(VarK, (yyvsp[-2].type), (yyvsp[-1].identifier).line);
        (yyval.node)->attr.name = (yyvsp[-1].identifier).name;
    }
#line 1547 "parser.c"
    break;

  case 11: /* var_declaracao: tipo_especificador id LBRACKET expressao RBRACKET SEMI  */
#line 106 "parser.y"
    {
        (yyval.node) = newDeclNode(ArrVarK, (yyvsp[-5].type), (yyvsp[-4].identifier).line);
        (yyval.node)->attr.name = (yyvsp[-4].identifier).name;
        (yyval.node)->child[0] = (yyvsp[-2].node);
    }
#line 1557 "parser.c"
    break;

  case 12: /* tipo_especificador: INT  */
#line 114 "parser.y"
        { (yyval.type) = Integer; }
#line 1563 "parser.c"
    break;

  case 13: /* tipo_especificador: VOID  */
#line 115 "parser.y"
           { (yyval.type) = Void; }
#line 1569 "parser.c"
    break;

  case 14: /* fun_declaracao: tipo_especificador id LPAREN params RPAREN composto_decl  */
#line 120 "parser.y"
    {
        (yyval.node) = newDeclNode(FunK, (yyvsp[-5].type), (yyvsp[-4].identifier).line);
        (yyval.node)->attr.name = (yyvsp[-4].identifier).name;
        (yyval.node)->child[0] = (yyvsp[-2].node);
        (yyval.node)->child[1] = (yyvsp[0].node);
    }
#line 1580 "parser.c"
    break;

  case 15: /* params: param_lista  */
#line 129 "parser.y"
                { (yyval.node) = (yyvsp[0].node); }
#line 1586 "parser.c"
    break;

  case 16: /* params: VOID  */
#line 130 "parser.y"
           { (yyval.node) = NULL; }
#line 1592 "parser.c"
    break;

  case 17: /* param_lista: param_lista COMMA param  */
#line 134 "parser.y"
                            { (yyval.node) = appendSibling((yyvsp[-2].node), (yyvsp[0].node)); }
#line 1598 "parser.c"
    break;

  case 18: /* param_lista: param  */
#line 135 "parser.y"
            { (yyval.node) = (yyvsp[0].node); }
#line 1604 "parser.c"
    break;

  case 19: /* param: tipo_especificador id  */
#line 140 "parser.y"
    {
        (yyval.node) = newDeclNode(ParamK, (yyvsp[-1].type), (yyvsp[0].identifier).line);
        (yyval.node)->attr.name = (yyvsp[0].identifier).name;
    }
#line 1613 "parser.c"
    break;

  case 20: /* param: tipo_especificador id LBRACKET RBRACKET  */
#line 145 "parser.y"
    {
        (yyval.node) = newDeclNode(ArrParamK, (yyvsp[-3].type), (yyvsp[-2].identifier).line);
        (yyval.node)->attr.name = (yyvsp[-2].identifier).name;
    }
#line 1622 "parser.c"
    break;

  case 21: /* composto_decl: LBRACE local_declaracoes statement_lista RBRACE  */
#line 153 "parser.y"
    {
        (yyval.node) = newStmtNode(CompoundK, (yylsp[-3]).first_line);
        (yyval.node)->child[0] = (yyvsp[-2].node);
        (yyval.node)->child[1] = (yyvsp[-1].node);
    }
#line 1632 "parser.c"
    break;

  case 22: /* local_declaracoes: local_declaracoes var_declaracao  */
#line 161 "parser.y"
                                     { (yyval.node) = appendSibling((yyvsp[-1].node), (yyvsp[0].node)); }
#line 1638 "parser.c"
    break;

  case 23: /* local_declaracoes: %empty  */
#line 162 "parser.y"
             { (yyval.node) = NULL; }
#line 1644 "parser.c"
    break;

  case 24: /* statement_lista: statement_lista statement  */
#line 166 "parser.y"
                              { (yyval.node) = appendSibling((yyvsp[-1].node), (yyvsp[0].node)); }
#line 1650 "parser.c"
    break;

  case 25: /* statement_lista: %empty  */
#line 167 "parser.y"
             { (yyval.node) = NULL; }
#line 1656 "parser.c"
    break;

  case 26: /* statement: expressao_decl  */
#line 171 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1662 "parser.c"
    break;

  case 27: /* statement: composto_decl  */
#line 172 "parser.y"
                    { (yyval.node) = (yyvsp[0].node); }
#line 1668 "parser.c"
    break;

  case 28: /* statement: selecao_decl  */
#line 173 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1674 "parser.c"
    break;

  case 29: /* statement: iteracao_decl  */
#line 174 "parser.y"
                    { (yyval.node) = (yyvsp[0].node); }
#line 1680 "parser.c"
    break;

  case 30: /* statement: retorno_decl  */
#line 175 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1686 "parser.c"
    break;

  case 31: /* statement: error SEMI  */
#line 176 "parser.y"
                 { yyerrok; (yyval.node) = NULL; }
#line 1692 "parser.c"
    break;

  case 32: /* expressao_decl: expressao SEMI  */
#line 180 "parser.y"
                   { (yyval.node) = (yyvsp[-1].node); }
#line 1698 "parser.c"
    break;

  case 33: /* expressao_decl: SEMI  */
#line 181 "parser.y"
           { (yyval.node) = NULL; }
#line 1704 "parser.c"
    break;

  case 34: /* selecao_decl: IF LPAREN expressao RPAREN statement  */
#line 186 "parser.y"
    {
        (yyval.node) = newStmtNode(IfK, (yylsp[-4]).first_line);
        (yyval.node)->child[0] = (yyvsp[-2].node);
        (yyval.node)->child[1] = (yyvsp[0].node);
    }
#line 1714 "parser.c"
    break;

  case 35: /* selecao_decl: IF LPAREN expressao RPAREN statement ELSE statement  */
#line 192 "parser.y"
    {
        (yyval.node) = newStmtNode(IfK, (yylsp[-6]).first_line);
        (yyval.node)->child[0] = (yyvsp[-4].node);
        (yyval.node)->child[1] = (yyvsp[-2].node);
        (yyval.node)->child[2] = (yyvsp[0].node);
    }
#line 1725 "parser.c"
    break;

  case 36: /* iteracao_decl: WHILE LPAREN expressao RPAREN statement  */
#line 202 "parser.y"
    {
        (yyval.node) = newStmtNode(WhileK, (yylsp[-4]).first_line);
        (yyval.node)->child[0] = (yyvsp[-2].node);
        (yyval.node)->child[1] = (yyvsp[0].node);
    }
#line 1735 "parser.c"
    break;

  case 37: /* retorno_decl: RETURN SEMI  */
#line 211 "parser.y"
    {
        (yyval.node) = newStmtNode(ReturnK, (yylsp[-1]).first_line);
    }
#line 1743 "parser.c"
    break;

  case 38: /* retorno_decl: RETURN expressao SEMI  */
#line 215 "parser.y"
    {
        (yyval.node) = newStmtNode(ReturnK, (yylsp[-2]).first_line);
        (yyval.node)->child[0] = (yyvsp[-1].node);
    }
#line 1752 "parser.c"
    break;

  case 39: /* expressao: var ASSIGN expressao  */
#line 223 "parser.y"
    {
        (yyval.node) = newExpNode(AssignK, (yylsp[-1]).first_line);
        (yyval.node)->child[0] = (yyvsp[-2].node);
        (yyval.node)->child[1] = (yyvsp[0].node);
    }
#line 1762 "parser.c"
    break;

  case 40: /* expressao: simples_expressao  */
#line 228 "parser.y"
                        { (yyval.node) = (yyvsp[0].node); }
#line 1768 "parser.c"
    break;

  case 41: /* var: id  */
#line 233 "parser.y"
    {
        (yyval.node) = newExpNode(IdK, (yyvsp[0].identifier).line);
        (yyval.node)->attr.name = (yyvsp[0].identifier).name;
    }
#line 1777 "parser.c"
    break;

  case 42: /* var: id LBRACKET expressao RBRACKET  */
#line 238 "parser.y"
    {
        (yyval.node) = newExpNode(ArrIdK, (yyvsp[-3].identifier).line);
        (yyval.node)->attr.name = (yyvsp[-3].identifier).name;
        (yyval.node)->child[0] = (yyvsp[-1].node);
    }
#line 1787 "parser.c"
    break;

  case 43: /* simples_expressao: soma_expressao relacional soma_expressao  */
#line 247 "parser.y"
    {
        (yyval.node) = newOpNode((yyvsp[-1].op), (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-1]).first_line);
    }
#line 1795 "parser.c"
    break;

  case 44: /* simples_expressao: soma_expressao  */
#line 250 "parser.y"
                     { (yyval.node) = (yyvsp[0].node); }
#line 1801 "parser.c"
    break;

  case 45: /* relacional: LE  */
#line 254 "parser.y"
         { (yyval.op) = LE; }
#line 1807 "parser.c"
    break;

  case 46: /* relacional: LT  */
#line 255 "parser.y"
         { (yyval.op) = LT; }
#line 1813 "parser.c"
    break;

  case 47: /* relacional: GT  */
#line 256 "parser.y"
         { (yyval.op) = GT; }
#line 1819 "parser.c"
    break;

  case 48: /* relacional: GE  */
#line 257 "parser.y"
         { (yyval.op) = GE; }
#line 1825 "parser.c"
    break;

  case 49: /* relacional: EQ  */
#line 258 "parser.y"
         { (yyval.op) = EQ; }
#line 1831 "parser.c"
    break;

  case 50: /* relacional: NE  */
#line 259 "parser.y"
         { (yyval.op) = NE; }
#line 1837 "parser.c"
    break;

  case 51: /* soma_expressao: soma_expressao soma termo  */
#line 264 "parser.y"
    {
        (yyval.node) = newOpNode((yyvsp[-1].op), (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-1]).first_line);
    }
#line 1845 "parser.c"
    break;

  case 52: /* soma_expressao: termo  */
#line 267 "parser.y"
            { (yyval.node) = (yyvsp[0].node); }
#line 1851 "parser.c"
    break;

  case 53: /* soma: PLUS  */
#line 271 "parser.y"
            { (yyval.op) = PLUS; }
#line 1857 "parser.c"
    break;

  case 54: /* soma: MINUS  */
#line 272 "parser.y"
            { (yyval.op) = MINUS; }
#line 1863 "parser.c"
    break;

  case 55: /* termo: termo mult fator  */
#line 277 "parser.y"
    {
        (yyval.node) = newOpNode((yyvsp[-1].op), (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-1]).first_line);
    }
#line 1871 "parser.c"
    break;

  case 56: /* termo: fator  */
#line 280 "parser.y"
            { (yyval.node) = (yyvsp[0].node); }
#line 1877 "parser.c"
    break;

  case 57: /* mult: TIMES  */
#line 284 "parser.y"
           { (yyval.op) = TIMES; }
#line 1883 "parser.c"
    break;

  case 58: /* mult: OVER  */
#line 285 "parser.y"
           { (yyval.op) = OVER; }
#line 1889 "parser.c"
    break;

  case 59: /* fator: LPAREN expressao RPAREN  */
#line 289 "parser.y"
                            { (yyval.node) = (yyvsp[-1].node); }
#line 1895 "parser.c"
    break;

  case 60: /* fator: var  */
#line 290 "parser.y"
          { (yyval.node) = (yyvsp[0].node); }
#line 1901 "parser.c"
    break;

  case 61: /* fator: ativacao  */
#line 291 "parser.y"
               { (yyval.node) = (yyvsp[0].node); }
#line 1907 "parser.c"
    break;

  case 62: /* fator: NUM  */
#line 293 "parser.y"
    {
        (yyval.node) = newExpNode(ConstK, (yylsp[0]).first_line);
        (yyval.node)->attr.val = (yyvsp[0].number);
    }
#line 1916 "parser.c"
    break;

  case 63: /* ativacao: id LPAREN args RPAREN  */
#line 301 "parser.y"
    {
        (yyval.node) = newExpNode(CallK, (yyvsp[-3].identifier).line);
        (yyval.node)->attr.name = (yyvsp[-3].identifier).name;
        (yyval.node)->child[0] = (yyvsp[-1].node);
    }
#line 1926 "parser.c"
    break;

  case 64: /* args: arg_lista  */
#line 309 "parser.y"
              { (yyval.node) = (yyvsp[0].node); }
#line 1932 "parser.c"
    break;

  case 65: /* args: %empty  */
#line 310 "parser.y"
             { (yyval.node) = NULL; }
#line 1938 "parser.c"
    break;

  case 66: /* arg_lista: arg_lista COMMA expressao  */
#line 314 "parser.y"
                              { (yyval.node) = appendSibling((yyvsp[-2].node), (yyvsp[0].node)); }
#line 1944 "parser.c"
    break;

  case 67: /* arg_lista: expressao  */
#line 315 "parser.y"
                { (yyval.node) = (yyvsp[0].node); }
#line 1950 "parser.c"
    break;


#line 1954 "parser.c"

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

#line 318 "parser.y"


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

    printf("ERRO SINTÁTICO: %s LINHA: %d\n", tokenString,
           yychar == ENDFILE ? yylloc.first_line : lineno);
}
