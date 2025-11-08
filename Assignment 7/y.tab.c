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
#line 1 "ctype.y"

    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    #define SIZE 4096

    char* Int    =          "int";
    char* Long   =          "long";
    char* Float  =          "float";
    char* Double =          "double";
    char* Struct =          "struct";

    char* i      =          "int";
    char* l      =          "lng";
    char* f      =          "flt";
    char* d      =          "dbl";

    char* I      =          "INT";
    char* L      =          "LONG";
    char* F      =          "FLOAT";
    char* D      =          "DOUBLE";
    char* S      =          "STRUCT";
    char* A      =          "ARRAY"; 

    const int ADDR_INTCONST = 0;
    const int ADDR_FLTCONST = 1;
    const int ADDR_TEMP     = 2;
    const int ADDR_OFFSET   = 3;
    const int ADDR_TOFFSET  = 4;

    int yylex();
    void yyerror(char*);
    int global_width[SIZE] = {0};
    int global_n_struct = 0;
    int global_n_temp = 1;

    typedef struct  tt_tuple {
        char* category;
        int dimension;
        int type_index;
        int width;
        char* type;
        char* name;
    } tt_tuple;

    typedef struct TT {
        tt_tuple table[SIZE];
        int size;
    } TT;
    TT typeTable = {{}, 0};

    typedef struct st_tuple {
        char* name;
        int offset;
        int type_index; 
    } st_tuple;

    typedef struct ST {
        st_tuple table[SIZE];
        int type_index;
        int size;
    } ST;
    ST symbolTable[SIZE] = {0};

    typedef struct type_spec {
        char* category;
        int width;
        int st_id;
        int reference;
        char* type;
        char* struct_name;
        char* id;
    } type_spec;

    typedef struct addr {
        int category;
        union value{
            int ival;
            double dval;
        } value;
        int reference;

    } addr;

    void STstore(ST* table, char* id, int type_index, int st_id);
    int STsearch(ST* table, char* id);
    void STprint(ST* STtable, TT* TTtable);
    void TTstore(TT* table, tt_tuple tuple);
    int TTsearch(TT* table, char* type);
    void TTupdateWidth(TT* table, char* type, int width);
    int TTsearchByStruct(TT* table, char* struct_name);
    void TTprint(TT* table);

    char* strCat(char* a, char* b);

    int handleLoad(addr* source);
    int handleTypeConversion(addr* target, addr* source);
    int handleEvaluation(addr* target, addr* source, char operation);
    void handleAssign(addr* target, addr* source);


#line 174 "y.tab.c"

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

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    ID = 258,                      /* ID  */
    INTCONST = 259,                /* INTCONST  */
    FLTCONST = 260,                /* FLTCONST  */
    VOID = 261,                    /* VOID  */
    INT = 262,                     /* INT  */
    LNG = 263,                     /* LNG  */
    FLT = 264,                     /* FLT  */
    DBL = 265,                     /* DBL  */
    STRCT = 266                    /* STRCT  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define ID 258
#define INTCONST 259
#define FLTCONST 260
#define VOID 261
#define INT 262
#define LNG 263
#define FLT 264
#define DBL 265
#define STRCT 266

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 104 "ctype.y"

    char* id;
    char* type;
    int intconst;
    double fltconst;
    struct type_spec* spec;
    struct addr* addr;

#line 258 "y.tab.c"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ID = 3,                         /* ID  */
  YYSYMBOL_INTCONST = 4,                   /* INTCONST  */
  YYSYMBOL_FLTCONST = 5,                   /* FLTCONST  */
  YYSYMBOL_VOID = 6,                       /* VOID  */
  YYSYMBOL_INT = 7,                        /* INT  */
  YYSYMBOL_LNG = 8,                        /* LNG  */
  YYSYMBOL_FLT = 9,                        /* FLT  */
  YYSYMBOL_DBL = 10,                       /* DBL  */
  YYSYMBOL_STRCT = 11,                     /* STRCT  */
  YYSYMBOL_12_ = 12,                       /* ';'  */
  YYSYMBOL_13_ = 13,                       /* '{'  */
  YYSYMBOL_14_ = 14,                       /* '}'  */
  YYSYMBOL_15_ = 15,                       /* ','  */
  YYSYMBOL_16_ = 16,                       /* '['  */
  YYSYMBOL_17_ = 17,                       /* ']'  */
  YYSYMBOL_18_ = 18,                       /* '='  */
  YYSYMBOL_19_ = 19,                       /* '+'  */
  YYSYMBOL_20_ = 20,                       /* '-'  */
  YYSYMBOL_21_ = 21,                       /* '*'  */
  YYSYMBOL_22_ = 22,                       /* '/'  */
  YYSYMBOL_23_ = 23,                       /* '%'  */
  YYSYMBOL_24_ = 24,                       /* '('  */
  YYSYMBOL_25_ = 25,                       /* ')'  */
  YYSYMBOL_26_ = 26,                       /* '.'  */
  YYSYMBOL_YYACCEPT = 27,                  /* $accept  */
  YYSYMBOL_PROG = 28,                      /* PROG  */
  YYSYMBOL_P0 = 29,                        /* P0  */
  YYSYMBOL_P1 = 30,                        /* P1  */
  YYSYMBOL_DECLIST = 31,                   /* DECLIST  */
  YYSYMBOL_DECL = 32,                      /* DECL  */
  YYSYMBOL_W1 = 33,                        /* W1  */
  YYSYMBOL_D0 = 34,                        /* D0  */
  YYSYMBOL_D1 = 35,                        /* D1  */
  YYSYMBOL_D2 = 36,                        /* D2  */
  YYSYMBOL_D3 = 37,                        /* D3  */
  YYSYMBOL_D4 = 38,                        /* D4  */
  YYSYMBOL_BASIC = 39,                     /* BASIC  */
  YYSYMBOL_VARLIST = 40,                   /* VARLIST  */
  YYSYMBOL_VAR = 41,                       /* VAR  */
  YYSYMBOL_DIM = 42,                       /* DIM  */
  YYSYMBOL_V0 = 43,                        /* V0  */
  YYSYMBOL_V2 = 44,                        /* V2  */
  YYSYMBOL_V3 = 45,                        /* V3  */
  YYSYMBOL_V4 = 46,                        /* V4  */
  YYSYMBOL_STMTLIST = 47,                  /* STMTLIST  */
  YYSYMBOL_STMT = 48,                      /* STMT  */
  YYSYMBOL_ASGN = 49,                      /* ASGN  */
  YYSYMBOL_E0 = 50,                        /* E0  */
  YYSYMBOL_EXPR = 51,                      /* EXPR  */
  YYSYMBOL_TERM = 52,                      /* TERM  */
  YYSYMBOL_FACTOR = 53,                    /* FACTOR  */
  YYSYMBOL_ITEM = 54,                      /* ITEM  */
  YYSYMBOL_S1 = 55,                        /* S1  */
  YYSYMBOL_S2 = 56,                        /* S2  */
  YYSYMBOL_SMPLITEM = 57,                  /* SMPLITEM  */
  YYSYMBOL_AREF = 58                       /* AREF  */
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
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   66

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  27
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  32
/* YYNRULES -- Number of rules.  */
#define YYNRULES  53
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  83

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   266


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
       2,     2,     2,     2,     2,     2,     2,    23,     2,     2,
      24,    25,    21,    19,    15,    20,    26,    22,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    12,
       2,    18,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    16,     2,    17,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    13,     2,    14,     2,     2,     2,     2,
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
       5,     6,     7,     8,     9,    10,    11
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   126,   126,   128,   130,   139,   146,   149,   150,   153,
     156,   161,   167,   171,   194,   212,   230,   240,   241,   242,
     243,   246,   253,   256,   269,   292,   295,   297,   310,   312,
     323,   324,   327,   329,   333,   352,   374,   396,   399,   421,
     443,   465,   484,   495,   505,   507,   511,   512,   541,   543,
     555,   566,   569,   605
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
  "\"end of file\"", "error", "\"invalid token\"", "ID", "INTCONST",
  "FLTCONST", "VOID", "INT", "LNG", "FLT", "DBL", "STRCT", "';'", "'{'",
  "'}'", "','", "'['", "']'", "'='", "'+'", "'-'", "'*'", "'/'", "'%'",
  "'('", "')'", "'.'", "$accept", "PROG", "P0", "P1", "DECLIST", "DECL",
  "W1", "D0", "D1", "D2", "D3", "D4", "BASIC", "VARLIST", "VAR", "DIM",
  "V0", "V2", "V3", "V4", "STMTLIST", "STMT", "ASGN", "E0", "EXPR", "TERM",
  "FACTOR", "ITEM", "S1", "S2", "SMPLITEM", "AREF", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-41)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-49)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
     -41,     5,     8,   -41,   -41,   -41,   -41,   -41,    28,     4,
     -41,   -41,    21,   -41,     8,    40,   -41,    40,    43,   -41,
     -41,    13,   -41,     8,    17,   -41,   -41,   -15,    44,    -6,
     -41,   -41,    34,   -41,    -3,   -41,    33,   -41,    35,    46,
     -41,   -41,    40,   -41,   -41,   -41,    -3,    22,    14,   -41,
      27,    44,    -3,    -3,    37,   -41,    45,   -11,    -3,    -3,
      47,    -3,    -3,    -3,   -41,     3,     7,   -41,   -41,    40,
     -41,    14,    14,   -41,   -41,   -41,   -41,   -41,   -41,    -6,
      18,   -41,   -41
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     0,     1,    17,    18,    19,    20,     0,    16,
       6,    12,    15,    31,     0,     0,    13,     0,     2,     5,
      27,     0,    22,     0,     0,    30,    32,     0,     0,    29,
       7,    26,    16,    10,    48,    49,    50,    46,    51,     0,
      23,    25,     0,    11,    42,    43,    48,    34,    37,    41,
      44,     0,    48,    48,     0,    21,    14,     0,    48,    48,
       0,    48,    48,    48,    47,     0,     0,    28,     8,     0,
      45,    35,    36,    33,    38,    39,    40,    53,    52,    29,
       0,    24,     9
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -41,   -41,   -41,   -41,    32,    42,   -41,   -41,   -41,   -41,
     -41,   -41,   -41,   -17,    16,   -19,   -41,   -41,   -41,   -41,
     -41,   -41,   -41,   -41,   -40,   -14,   -23,    48,   -41,   -41,
      10,   -41
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     1,     2,    13,     9,    10,    56,    15,    23,    69,
      17,    14,    11,    21,    22,    40,    42,    29,    79,    41,
      18,    25,    26,    60,    47,    48,    49,    50,    28,    51,
      37,    38
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      24,    44,    45,    34,    -4,     3,    57,    -4,    58,    59,
      39,    35,    65,    66,    70,     4,     5,     6,     7,     8,
      77,    46,    58,    59,    78,    30,    58,    59,    31,    33,
      82,    12,    31,    31,    16,    61,    62,    63,    74,    75,
      76,    58,    59,    20,    71,    72,   -48,    36,    43,    52,
      54,    53,    80,    35,    67,    32,    19,    68,    55,    73,
      81,    64,     0,     0,     0,     0,    27
};

static const yytype_int8 yycheck[] =
{
      17,     4,     5,    18,     0,     0,    46,     3,    19,    20,
      16,    26,    52,    53,    25,     7,     8,     9,    10,    11,
      17,    24,    19,    20,    17,    12,    19,    20,    15,    12,
      12,     3,    15,    15,    13,    21,    22,    23,    61,    62,
      63,    19,    20,     3,    58,    59,     3,     3,    14,    16,
       4,    16,    69,    26,    17,    23,    14,    12,    42,    12,
      79,    51,    -1,    -1,    -1,    -1,    18
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    28,    29,     0,     7,     8,     9,    10,    11,    31,
      32,    39,     3,    30,    38,    34,    13,    37,    47,    32,
       3,    40,    41,    35,    40,    48,    49,    54,    55,    44,
      12,    15,    31,    12,    18,    26,     3,    57,    58,    16,
      42,    46,    43,    14,     4,     5,    24,    51,    52,    53,
      54,    56,    16,    16,     4,    41,    33,    51,    19,    20,
      50,    21,    22,    23,    57,    51,    51,    17,    12,    36,
      25,    52,    52,    12,    53,    53,    53,    17,    17,    45,
      40,    42,    12
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    27,    28,    29,    30,    31,    31,    32,    32,    32,
      32,    33,    34,    35,    36,    37,    38,    39,    39,    39,
      39,    40,    40,    41,    42,    42,    43,    44,    45,    46,
      47,    47,    48,    49,    50,    51,    51,    51,    52,    52,
      52,    52,    53,    53,    53,    53,    54,    54,    55,    56,
      57,    57,    58,    58
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     4,     0,     0,     3,     1,     4,     8,    10,
       5,     0,     0,     0,     0,     0,     0,     1,     1,     1,
       1,     4,     1,     3,     5,     1,     0,     0,     0,     0,
       2,     0,     1,     5,     0,     3,     3,     1,     3,     3,
       3,     1,     1,     1,     1,     3,     2,     4,     0,     0,
       1,     1,     4,     4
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




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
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
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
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
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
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

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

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

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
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
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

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

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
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


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* PROG: P0 DECLIST P1 STMTLIST  */
#line 126 "ctype.y"
                                                                {(yyval.spec) = (yyvsp[-2].spec);}
#line 1344 "y.tab.c"
    break;

  case 3: /* P0: %empty  */
#line 128 "ctype.y"
                                                                {type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->st_id = 0; (yyval.spec) = spec;}
#line 1350 "y.tab.c"
    break;

  case 4: /* P1: %empty  */
#line 130 "ctype.y"
                                                                {
                                                                    printf("+++ All declarations read\n");
                                                                    TTprint(&typeTable);
                                                                    printf("\n");
                                                                    for(int i = 0; i <= global_n_struct; i++){
                                                                        STprint(&symbolTable[i], &typeTable);
                                                                    }
                                                                }
#line 1363 "y.tab.c"
    break;

  case 5: /* DECLIST: DECLIST D4 DECL  */
#line 139 "ctype.y"
                                                                {
                                                                    int padding1 = (4 - (yyvsp[-2].spec)->width%4);
                                                                    padding1 = (padding1 == 4) ? 0 : padding1;
                                                                    int padding2 = (4 - (yyvsp[0].spec)->width%4);
                                                                    padding2 = (padding2 == 4) ? 0 : padding2;
                                                                    (yyval.spec)->width = (yyvsp[-2].spec)->width + (yyvsp[0].spec)->width + padding1 + padding2;
                                                                }
#line 1375 "y.tab.c"
    break;

  case 6: /* DECLIST: DECL  */
#line 146 "ctype.y"
                                                                {(yyval.spec)->width = (yyvsp[0].spec)->width;}
#line 1381 "y.tab.c"
    break;

  case 7: /* DECL: BASIC D0 VARLIST ';'  */
#line 149 "ctype.y"
                                                                {(yyval.spec)->width = (yyvsp[-1].spec)->width;}
#line 1387 "y.tab.c"
    break;

  case 8: /* DECL: STRCT ID '{' D1 DECLIST '}' W1 ';'  */
#line 150 "ctype.y"
                                                                {
                                                                    (yyval.spec)->width = (yyvsp[-3].spec)->width;
                                                                }
#line 1395 "y.tab.c"
    break;

  case 9: /* DECL: STRCT ID '{' D1 DECLIST '}' W1 D2 VARLIST ';'  */
#line 153 "ctype.y"
                                                                {
                                                                    (yyval.spec)->width = (yyvsp[-1].spec)->width;
                                                                }
#line 1403 "y.tab.c"
    break;

  case 10: /* DECL: STRCT ID D3 VARLIST ';'  */
#line 156 "ctype.y"
                                                                {
                                                                    (yyval.spec)->width = (yyvsp[-1].spec)->width;
                                                                }
#line 1411 "y.tab.c"
    break;

  case 11: /* W1: %empty  */
#line 161 "ctype.y"
                                                                {
                                                                    int width = (yyvsp[(-1) - (0)].spec)->width;
                                                                    char* struct_name = strdup((yyvsp[(-4) - (0)].id));
                                                                    TTupdateWidth(&typeTable, struct_name, width);
                                                                }
#line 1421 "y.tab.c"
    break;

  case 12: /* D0: %empty  */
#line 167 "ctype.y"
                                                                {
                                                                    (yyval.spec) = (yyvsp[0].spec);
                                                                }
#line 1429 "y.tab.c"
    break;

  case 13: /* D1: %empty  */
#line 171 "ctype.y"
                                                                {

                                                                    type_spec* spec = (yyvsp[(-3) - (0)].spec);
                                                                    type_spec* return_spec = (type_spec*)malloc(sizeof(type_spec));

                                                                    global_n_struct++;

                                                                    return_spec->width = spec->width;
                                                                    return_spec->st_id = global_n_struct;
                                                                    (yyval.spec) = return_spec;

                                                                    //Store in typeTable the newly declared structure
                                                                    char st_id[32];
                                                                    sprintf(st_id, "%d", global_n_struct);
                                                                    char* type = strCat(strCat(strCat("struct ", (yyvsp[(-1) - (0)].id)), " with symbol table "), st_id);
                                                                    char* name = strdup((yyvsp[(-1) - (0)].id));
                                                                    TTstore(&typeTable, (tt_tuple){S, 0, global_n_struct, 0, type, name});

                                                                    int type_index = TTsearchByStruct(&typeTable, (yyvsp[(-1) - (0)].id));
                                                                    symbolTable[global_n_struct].type_index = type_index;
                                                                    
                                                                }
#line 1456 "y.tab.c"
    break;

  case 14: /* D2: %empty  */
#line 194 "ctype.y"
                                                                {
                                                                    type_spec* spec = (yyvsp[(-2) - (0)].spec);
                                                                    type_spec* return_spec = (type_spec*)malloc(sizeof(type_spec));

                                                                    char st_id[32];
                                                                    sprintf(st_id, "%d", spec->st_id);
                                                                    char* type = strCat(strCat(strCat("struct ", (yyvsp[(-5) - (0)].id)), " with symbol table "), st_id);

                                                                    return_spec->category = S;
                                                                    return_spec->width = spec->width;
                                                                    return_spec->st_id = (yyvsp[(-7) - (0)].spec)->st_id;
                                                                    return_spec->type = strdup(type);
                                                                    return_spec->struct_name = (yyvsp[(-5) - (0)].id);
                                                                    (yyval.spec) = return_spec;


                                                                }
#line 1478 "y.tab.c"
    break;

  case 15: /* D3: %empty  */
#line 212 "ctype.y"
                                                                {
                                                                    //int TTsearchByStruct(TT* table, char* struct_name){
                                                                    type_spec* spec = (yyvsp[(-2) - (0)].spec);
                                                                    type_spec* return_spec = (type_spec*)malloc(sizeof(type_spec));
                                                                    char* type = (yyvsp[0].id);
                                                                    int type_index = TTsearchByStruct(&typeTable, type);
                                                                    if(type_index == -1){printf("Couldn't find struct with name %s\n", type);}
                                                                    else{
                                                                        return_spec->category = S;
                                                                        return_spec->width = typeTable.table[type_index].width;
                                                                        return_spec->type = strdup(typeTable.table[type_index].type);
                                                                        return_spec->st_id = (yyvsp[(-2) - (0)].spec)->st_id;
                                                                        return_spec->struct_name = (yyvsp[0].id);
                                                                    }
                                                                    (yyval.spec) = return_spec;

                                                                }
#line 1500 "y.tab.c"
    break;

  case 16: /* D4: %empty  */
#line 230 "ctype.y"
                                                                {
                                                                    type_spec* spec = (yyvsp[(-1) - (0)].spec);
                                                                    type_spec* return_spec = (type_spec*)malloc(sizeof(type_spec));

                                                                    return_spec->width = spec->width;
                                                                    return_spec->st_id = spec->st_id;
                                                                    return_spec->struct_name = spec->struct_name;
                                                                    (yyval.spec) = return_spec;
                                                                }
#line 1514 "y.tab.c"
    break;

  case 17: /* BASIC: INT  */
#line 240 "ctype.y"
                                                                {int st_id = (yyvsp[-1].spec)->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(int);    spec->category = I; spec->type = strdup(Int);       spec->id = strdup(""); spec->st_id = st_id; (yyval.spec) = spec;}
#line 1520 "y.tab.c"
    break;

  case 18: /* BASIC: LNG  */
#line 241 "ctype.y"
                                                                {int st_id = (yyvsp[-1].spec)->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(long);   spec->category = L; spec->type = strdup(Long);      spec->id = strdup(""); spec->st_id = st_id; (yyval.spec) = spec;}
#line 1526 "y.tab.c"
    break;

  case 19: /* BASIC: FLT  */
#line 242 "ctype.y"
                                                                {int st_id = (yyvsp[-1].spec)->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(float);  spec->category = F; spec->type = strdup(Float);     spec->id = strdup(""); spec->st_id = st_id; (yyval.spec) = spec;}
#line 1532 "y.tab.c"
    break;

  case 20: /* BASIC: DBL  */
#line 243 "ctype.y"
                                                                {int st_id = (yyvsp[-1].spec)->st_id; type_spec* spec = (type_spec*)malloc(sizeof(type_spec)); spec->width = sizeof(double); spec->category = D; spec->type = strdup(Double);    spec->id = strdup(""); spec->st_id = st_id; (yyval.spec) = spec;}
#line 1538 "y.tab.c"
    break;

  case 21: /* VARLIST: VARLIST ',' V0 VAR  */
#line 246 "ctype.y"
                                                                {
                                                                    int padding1 = (4 - (yyvsp[-3].spec)->width%4);
                                                                    padding1 = (padding1 == 4) ? 0 : padding1;
                                                                    int padding2 = (4 - (yyvsp[0].spec)->width%4);
                                                                    padding2 = (padding2 == 4) ? 0 : padding2;
                                                                    (yyval.spec)->width = (yyvsp[-3].spec)->width + (yyvsp[0].spec)->width + padding1 + padding2;
                                                                }
#line 1550 "y.tab.c"
    break;

  case 22: /* VARLIST: VAR  */
#line 253 "ctype.y"
                                                                {(yyval.spec) = (yyvsp[0].spec);}
#line 1556 "y.tab.c"
    break;

  case 23: /* VAR: ID V2 DIM  */
#line 256 "ctype.y"
                                                                {
                                                                    (yyval.spec) = (yyvsp[0].spec);

                                                                    //Save to symbol table and type table
                                                                    int type_index = TTsearch(&typeTable,(yyval.spec)->type);
                                                                    if(type_index == -1) { TTstore(&typeTable, (tt_tuple){A, 0, 0, (yyval.spec)->width, (yyval.spec)->type, strdup("")}); type_index = typeTable.size-1;}
                                                                    STstore(&symbolTable[(yyval.spec)->st_id], (yyval.spec)->id, type_index, (yyval.spec)->st_id);
                                                                    int padding = (4 - typeTable.table[type_index].width%4);
                                                                    padding = (padding == 4) ? 0 : padding;
                                                                    global_width[(yyval.spec)->st_id] = global_width[(yyval.spec)->st_id] + typeTable.table[type_index].width + padding;
                                                                }
#line 1572 "y.tab.c"
    break;

  case 24: /* DIM: '[' INTCONST ']' V3 DIM  */
#line 269 "ctype.y"
                                                                {
                                                                    type_spec *spec, *return_spec;
                                                                    return_spec = (type_spec*)malloc(sizeof(type_spec));
                                                                    spec = (yyvsp[0].spec);
                                                                    char* type = strdup(spec->type);
                                                                    char* id = strdup(spec->id);
                                                                    int size = spec->width*(yyvsp[-3].intconst);
                                                                    int st_id = spec->st_id;
                                                                    char num_str[32];
                                                                    sprintf(num_str, "%u", (yyvsp[-3].intconst));
                                                                    type = strCat(strCat(strCat(strCat("array(", num_str), ","), type), ")");   //"array(" + "size*width" + "," + "old_type" + ")"
                                                                    return_spec->category = A;
                                                                    return_spec->type = type;
                                                                    return_spec->width = size;
                                                                    return_spec->id = id;
                                                                    return_spec->st_id = st_id;
                                                                    return_spec->reference = typeTable.size;
                                                                    (yyval.spec) = return_spec;

                                                                    //Store in typeTable
                                                                    TTstore(&typeTable, (tt_tuple){(yyval.spec)->category, (yyvsp[-3].intconst), (yyvsp[0].spec)->reference, (yyval.spec)->width, (yyval.spec)->type, strdup("")});

                                                                }
#line 1600 "y.tab.c"
    break;

  case 25: /* DIM: V4  */
#line 292 "ctype.y"
                                                                {(yyval.spec) = (yyvsp[0].spec);}
#line 1606 "y.tab.c"
    break;

  case 26: /* V0: %empty  */
#line 295 "ctype.y"
                                                                {(yyval.spec) = (yyvsp[(-2) - (0)].spec);}
#line 1612 "y.tab.c"
    break;

  case 27: /* V2: %empty  */
#line 297 "ctype.y"
                                                                {
                                                                    type_spec *spec, *return_spec;
                                                                    return_spec = (type_spec*)malloc(sizeof(type_spec));
                                                                    spec = (yyvsp[(-1) - (0)].spec);
                                                                    return_spec->width = spec->width;
                                                                    return_spec->type = spec->type;
                                                                    return_spec->id = (yyvsp[0].id);
                                                                    return_spec->category = spec->category;
                                                                    return_spec->st_id = spec->st_id;
                                                                    return_spec->struct_name = spec->struct_name;
                                                                    (yyval.spec) = return_spec;
                                                                }
#line 1629 "y.tab.c"
    break;

  case 28: /* V3: %empty  */
#line 310 "ctype.y"
                                                                {(yyval.spec) = (yyvsp[(-3) - (0)].spec);}
#line 1635 "y.tab.c"
    break;

  case 29: /* V4: %empty  */
#line 312 "ctype.y"
                                                                {
                                                                    (yyval.spec) = (yyvsp[0].spec);
                                                                    if((yyval.spec)->category == I) (yyval.spec)->reference = 0;
                                                                    else if((yyval.spec)->category == L) (yyval.spec)->reference = 1;
                                                                    else if((yyval.spec)->category == F) (yyval.spec)->reference = 2;
                                                                    else if((yyval.spec)->category == D) (yyval.spec)->reference = 3;
                                                                    else if((yyval.spec)->category == S){
                                                                        (yyval.spec)->reference = TTsearchByStruct(&typeTable, (yyvsp[0].spec)->struct_name);
                                                                    }
                                                                }
#line 1650 "y.tab.c"
    break;

  case 30: /* STMTLIST: STMTLIST STMT  */
#line 323 "ctype.y"
                                                                {}
#line 1656 "y.tab.c"
    break;

  case 31: /* STMTLIST: %empty  */
#line 324 "ctype.y"
                                                                {}
#line 1662 "y.tab.c"
    break;

  case 32: /* STMT: ASGN  */
#line 327 "ctype.y"
                                                                {printf("\n");}
#line 1668 "y.tab.c"
    break;

  case 33: /* ASGN: ITEM '=' EXPR E0 ';'  */
#line 329 "ctype.y"
                                                                {
                                                                    handleAssign((yyvsp[-4].addr), (yyvsp[-1].addr));
                                                                }
#line 1676 "y.tab.c"
    break;

  case 34: /* E0: %empty  */
#line 333 "ctype.y"
                                                                {
                                                                    //This Marker handles possible type conversion

                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    int temp_conv = -1;
                                                                    if((yyvsp[(-2) - (0)].addr)->reference != (yyvsp[0].addr)->reference){
                                                                        temp_conv = handleTypeConversion((yyvsp[(-2) - (0)].addr), (yyvsp[0].addr));
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = (yyvsp[(-2) - (0)].addr)->reference;
                                                                    }

                                                                    if(temp_conv == -1){
                                                                        return_addr = (yyvsp[0].addr);
                                                                    }
                                                                    (yyval.addr) = return_addr;
                                                                }
#line 1699 "y.tab.c"
    break;

  case 35: /* EXPR: EXPR '+' TERM  */
#line 352 "ctype.y"
                                                                {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    //Handle possible type conversion
                                                                    int temp_conv = -1;
                                                                    if((yyvsp[-2].addr)->reference != (yyvsp[0].addr)->reference){
                                                                        temp_conv = handleTypeConversion((yyvsp[-2].addr), (yyvsp[0].addr));
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = (yyvsp[-2].addr)->reference;
                                                                    }

                                                                    //Handle evaluation
                                                                    int temp = handleEvaluation((yyvsp[-2].addr), (temp_conv == -1) ? (yyvsp[0].addr) : return_addr, '+');

                                                                    return_addr->category = ADDR_TEMP;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = (yyvsp[-2].addr)->reference;

                                                                    (yyval.addr) = return_addr;

                                                                }
#line 1726 "y.tab.c"
    break;

  case 36: /* EXPR: EXPR '-' TERM  */
#line 374 "ctype.y"
                                                                {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    //Handle possible type conversion
                                                                    int temp_conv = -1;
                                                                    if((yyvsp[-2].addr)->reference != (yyvsp[0].addr)->reference){
                                                                        temp_conv = handleTypeConversion((yyvsp[-2].addr), (yyvsp[0].addr));
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = (yyvsp[-2].addr)->reference;
                                                                    }

                                                                    //Handle evaluation
                                                                    int temp = handleEvaluation((yyvsp[-2].addr), (temp_conv == -1) ? (yyvsp[0].addr) : return_addr, '-');

                                                                    return_addr->category = ADDR_TEMP;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = (yyvsp[-2].addr)->reference;

                                                                    (yyval.addr) = return_addr;

                                                                }
#line 1753 "y.tab.c"
    break;

  case 37: /* EXPR: TERM  */
#line 396 "ctype.y"
                                                                {(yyval.addr) = (yyvsp[0].addr);}
#line 1759 "y.tab.c"
    break;

  case 38: /* TERM: TERM '*' FACTOR  */
#line 399 "ctype.y"
                                                                {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    //Handle possible type conversion
                                                                    int temp_conv = -1;
                                                                    if((yyvsp[-2].addr)->reference != (yyvsp[0].addr)->reference){
                                                                        temp_conv = handleTypeConversion((yyvsp[-2].addr), (yyvsp[0].addr));
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = (yyvsp[-2].addr)->reference;
                                                                    }

                                                                    //Handle evaluation
                                                                    int temp = handleEvaluation((yyvsp[-2].addr), (temp_conv == -1) ? (yyvsp[0].addr) : return_addr, '*');

                                                                    return_addr->category = ADDR_TEMP;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = (yyvsp[-2].addr)->reference;

                                                                    (yyval.addr) = return_addr;

                                                                }
#line 1786 "y.tab.c"
    break;

  case 39: /* TERM: TERM '/' FACTOR  */
#line 421 "ctype.y"
                                                                {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    //Handle possible type conversion
                                                                    int temp_conv = -1;
                                                                    if((yyvsp[-2].addr)->reference != (yyvsp[0].addr)->reference){
                                                                        temp_conv = handleTypeConversion((yyvsp[-2].addr), (yyvsp[0].addr));
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = (yyvsp[-2].addr)->reference;
                                                                    }

                                                                    //Handle evaluation
                                                                    int temp = handleEvaluation((yyvsp[-2].addr), (temp_conv == -1) ? (yyvsp[0].addr) : return_addr, '/');

                                                                    return_addr->category = ADDR_TEMP;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = (yyvsp[-2].addr)->reference;

                                                                    (yyval.addr) = return_addr;

                                                                }
#line 1813 "y.tab.c"
    break;

  case 40: /* TERM: TERM '%' FACTOR  */
#line 443 "ctype.y"
                                                                {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    //Handle possible type conversion
                                                                    int temp_conv = -1;
                                                                    if((yyvsp[-2].addr)->reference != (yyvsp[0].addr)->reference){
                                                                        temp_conv = handleTypeConversion((yyvsp[-2].addr), (yyvsp[0].addr));
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = (yyvsp[-2].addr)->reference;
                                                                    }

                                                                    //Handle evaluation
                                                                    int temp = handleEvaluation((yyvsp[-2].addr), (temp_conv == -1) ? (yyvsp[0].addr) : return_addr, '%');

                                                                    return_addr->category = ADDR_TEMP;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = (yyvsp[-2].addr)->reference;

                                                                    (yyval.addr) = return_addr;

                                                                }
#line 1840 "y.tab.c"
    break;

  case 41: /* TERM: FACTOR  */
#line 465 "ctype.y"
                                                                {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    //Handle possible load
                                                                    int temp_load = -1;
                                                                    int category = (yyvsp[0].addr)->category;
                                                                    if(category == ADDR_OFFSET || category == ADDR_TOFFSET){
                                                                        temp_load = handleLoad((yyvsp[0].addr));
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_load;
                                                                        return_addr->reference = (yyvsp[0].addr)->reference;
                                                                    }
                                                                    else {
                                                                        return_addr = (yyvsp[0].addr);
                                                                    }
                                                                    (yyval.addr) = return_addr;
                                                                }
#line 1862 "y.tab.c"
    break;

  case 42: /* FACTOR: INTCONST  */
#line 484 "ctype.y"
                                                                {

                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    return_addr->category = ADDR_INTCONST;
                                                                    return_addr->value.ival = (yyvsp[0].intconst);
                                                                    return_addr->reference = 0;

                                                                    (yyval.addr) = return_addr;

                                                                }
#line 1878 "y.tab.c"
    break;

  case 43: /* FACTOR: FLTCONST  */
#line 495 "ctype.y"
                                                                {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    return_addr->category = ADDR_FLTCONST;
                                                                    return_addr->value.dval = (yyvsp[0].fltconst);
                                                                    return_addr->reference = 3;

                                                                    (yyval.addr) = return_addr;

                                                                }
#line 1893 "y.tab.c"
    break;

  case 44: /* FACTOR: ITEM  */
#line 505 "ctype.y"
                                                                {(yyval.addr) = (yyvsp[0].addr);}
#line 1899 "y.tab.c"
    break;

  case 45: /* FACTOR: '(' EXPR ')'  */
#line 507 "ctype.y"
                                                                {(yyval.addr) = (yyvsp[-1].addr);}
#line 1905 "y.tab.c"
    break;

  case 46: /* ITEM: S1 SMPLITEM  */
#line 511 "ctype.y"
                                                                {(yyval.addr) = (yyvsp[0].addr);}
#line 1911 "y.tab.c"
    break;

  case 47: /* ITEM: ITEM '.' S2 SMPLITEM  */
#line 512 "ctype.y"
                                                                {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    int temp = global_n_temp;
                                                                    global_n_temp++;
                                                                    int offset_item = (yyvsp[-3].addr)->value.ival;
                                                                    int offset_smplitem = (yyvsp[0].addr)->value.ival;
                                                                    if((yyvsp[0].addr)->category == ADDR_TOFFSET){
                                                                        if((yyvsp[-3].addr)->category == ADDR_TOFFSET){
                                                                            printf("[int] t%-4d= t%d + t%d\n", temp, (yyvsp[-3].addr)->value.ival, (yyvsp[0].addr)->value.ival);
                                                                        }else if((yyvsp[-3].addr)->category == ADDR_OFFSET){
                                                                            printf("[int] t%-4d= %d + t%d\n", temp, (yyvsp[-3].addr)->value.ival, (yyvsp[0].addr)->value.ival);
                                                                        }
                                                                    }else if((yyvsp[0].addr)->category == ADDR_OFFSET){
                                                                        if((yyvsp[-3].addr)->category == ADDR_TOFFSET){
                                                                            printf("[int] t%-4d= t%d + %d\n", temp, (yyvsp[-3].addr)->value.ival, (yyvsp[0].addr)->value.ival);
                                                                        }else if((yyvsp[-3].addr)->category == ADDR_OFFSET){
                                                                            printf("[int] t%-4d= %d + t%d\n", temp, (yyvsp[-3].addr)->value.ival, (yyvsp[0].addr)->value.ival);
                                                                        }
                                                                    }

                                                                    return_addr->category = ADDR_TOFFSET;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = (yyvsp[0].addr)->reference;
                                                                    (yyval.addr) = return_addr;
                                                                }
#line 1942 "y.tab.c"
    break;

  case 48: /* S1: %empty  */
#line 541 "ctype.y"
                                                                {(yyval.intconst) = 0;}
#line 1948 "y.tab.c"
    break;

  case 49: /* S2: %empty  */
#line 543 "ctype.y"
                                                                {
                                                                    addr* prev_addr = (yyvsp[(-1) - (0)].addr);

                                                                    char* category = typeTable.table[prev_addr->reference].category;
                                                                    int type_index = prev_addr->reference;
                                                                    if(category != S){
                                                                        yyerror("Not a structure element\n");
                                                                    }
                                                                    (yyval.intconst) = type_index;
                                                                }
#line 1963 "y.tab.c"
    break;

  case 50: /* SMPLITEM: ID  */
#line 555 "ctype.y"
                                                                {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));
                                                                    int search_st_id = typeTable.table[(yyvsp[-1].intconst)].type_index;

                                                                    return_addr->category = ADDR_OFFSET;
                                                                    int st_ref = STsearch(&symbolTable[search_st_id], (yyvsp[0].id));
                                                                    return_addr->value.ival = symbolTable[search_st_id].table[st_ref].offset; 
                                                                    return_addr->reference = symbolTable[search_st_id].table[st_ref].type_index;

                                                                    (yyval.addr) = return_addr;
                                                                }
#line 1979 "y.tab.c"
    break;

  case 51: /* SMPLITEM: AREF  */
#line 566 "ctype.y"
                                                                {(yyval.addr) = (yyvsp[0].addr);}
#line 1985 "y.tab.c"
    break;

  case 52: /* AREF: AREF '[' EXPR ']'  */
#line 569 "ctype.y"
                                                                {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));

                                                                    int type_index = (yyvsp[-3].addr)->reference;

                                                                    char* category = typeTable.table[(yyvsp[-1].addr)->reference].category;
                                                                    int temp_conv = -1;
                                                                    if(category != I){
                                                                        temp_conv = handleTypeConversion(&(addr){ADDR_TEMP, -1, 0}, (yyvsp[-1].addr));
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = 0;
                                                                    }

                                                                    // Handle instruction for finding address starting from base index;
                                                                    int width = typeTable.table[typeTable.table[type_index].type_index].width;
                                                                    int temp = global_n_temp;
                                                                    global_n_temp++;
                                                                    if(temp_conv != -1){
                                                                        printf("[int] t%-4d= %d * t%d\n", temp, width, temp_conv);
                                                                    }else{
                                                                        printf("[int] t%-4d= %d * %d\n", temp, width, (yyvsp[-1].addr)->value.ival);
                                                                    }

                                                                    // Handle instruction for finding the offset of the address
                                                                    int offset = (yyvsp[-3].addr)->value.ival;
                                                                    temp = global_n_temp;
                                                                    global_n_temp++;
                                                                    printf("[int] t%-4d= t%d + t%d\n", temp, offset, temp-1);

                                                                    return_addr->category = ADDR_TOFFSET;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = typeTable.table[type_index].type_index;
                                                                    (yyval.addr) = return_addr;

                                                                }
#line 2026 "y.tab.c"
    break;

  case 53: /* AREF: ID '[' EXPR ']'  */
#line 605 "ctype.y"
                                                                {
                                                                    addr* return_addr = (addr*)malloc(sizeof(addr));
                                                                    int search_st_id = typeTable.table[(yyvsp[-4].intconst)].type_index;

                                                                    int st_index = STsearch(&symbolTable[search_st_id], (yyvsp[-3].id));
                                                                    int type_index = symbolTable[search_st_id].table[st_index].type_index;

                                                                    if(typeTable.table[type_index].category != A){
                                                                        yyerror("Variable is not an array\n");
                                                                    }

                                                                    char* category = typeTable.table[(yyvsp[-1].addr)->reference].category;
                                                                    int temp_conv = -1;
                                                                    if(category != I){
                                                                        temp_conv = handleTypeConversion(&(addr){ADDR_TEMP, -1, 0}, (yyvsp[-1].addr));
                                                                        return_addr->category = ADDR_TEMP;
                                                                        return_addr->value.ival = temp_conv;
                                                                        return_addr->reference = 0;
                                                                    }

                                                                    // Handle instruction for finding address starting from base index;
                                                                    int width = typeTable.table[typeTable.table[type_index].type_index].width;
                                                                    int temp = global_n_temp;
                                                                    global_n_temp++;
                                                                    if(temp_conv != -1){
                                                                        printf("[int] t%-4d= %d * t%d\n", temp, width, temp_conv);
                                                                    }else{
                                                                        printf("[int] t%-4d= %d * %d\n", temp, width, (yyvsp[-1].addr)->value.ival);
                                                                    }

                                                                    // Handle instruction for doing the offset calculation of the array
                                                                    int offset = symbolTable[search_st_id].table[st_index].offset;
                                                                    temp = global_n_temp;
                                                                    global_n_temp++;
                                                                    printf("[int] t%-4d= %d + t%d\n", temp, offset, temp-1);

                                                                    

                                                                    return_addr->category = ADDR_TOFFSET;
                                                                    return_addr->value.ival = temp;
                                                                    return_addr->reference = typeTable.table[type_index].type_index;

                                                                    (yyval.addr) = return_addr;

                                                                }
#line 2076 "y.tab.c"
    break;


#line 2080 "y.tab.c"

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

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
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


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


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
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 652 "ctype.y"


void yyerror(char* msg){
    fprintf(stderr, "*** Error: %s\n", msg);
}
