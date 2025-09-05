
/* Maximum number of various kinds of thing in the VM.
So we can just allocate a single VM object, and then do our
own memory management within that. */
#define FUS_BOXES_MAX (1024 * 1024)
#define FUS_VALUES_MAX (1024 * 1024)
#define FUS_FRAMES_MAX 256
#define FUS_STACK_MAX 16
#define FUS_VARS_MAX 16
#define FUS_FRAMELETS_MAX 16

/* ERRCODES */
#define FUS_ERRCODE_OK            0
#define FUS_ERRCODE_NO_MEM        1
#define FUS_ERRCODE_OUT_OF_BOUNDS 2
#define FUS_ERRCODE_INT_OVERFLOW  3
#define FUS_ERRCODE_NOT_FOUND     4

/* BASETYPES */
#define FUS_BASETYPE_ERR   0
#define FUS_BASETYPE_NULL  1
#define FUS_BASETYPE_BOOL  2
#define FUS_BASETYPE_INT   3
#define FUS_BASETYPE_SYM   4
#define FUS_BASETYPE_STR   5
#define FUS_BASETYPE_ARR   6
#define FUS_BASETYPE_OBJ   7
#define FUS_BASETYPE_FUN   8

/* BASETYPE UTILS */
#define FUS_BASETYPE_IS_BOXED(basetype) ( \
    (basetype) == FUS_BASETYPE_SYM || \
    (basetype) == FUS_BASETYPE_STR || \
    (basetype) == FUS_BASETYPE_ARR || \
    (basetype) == FUS_BASETYPE_OBJ || \
    (basetype) == FUS_BASETYPE_FUN \
)

/* VALUES */
#define FUS_VALUE_ERR  0
#define FUS_VALUE_NULL 1
#define FUS_VALUE_T    2
#define FUS_VALUE_F    3
#define FUS_VALUE_BOX  4
#define FUS_VALUE_INT  (FUS_VALUE_BOX + FUS_BOXES_MAX)

/* INT LIMITS */
/* NOTE: We are avoiding the standard library, so instead of just including
<limits.h> and using UINT_MAX, we roll our own (FUS_INT_UINT_MAX). */
#define FUS_INT_UINT_MAX (unsigned int)(-1)
#define FUS_INT_REAL_MAX (FUS_INT_UINT_MAX - FUS_VALUE_INT)
#define FUS_INT_ZERO (FUS_INT_REAL_MAX / 2)
#define FUS_INT_MIN (-FUS_INT_ZERO)
#define FUS_INT_MAX (FUS_INT_REAL_MAX - FUS_INT_ZERO)

/* VALUE UTILS */
#define FUS_VALUE_TO_BOX_I(value) ((value) - FUS_VALUE_BOX)
#define FUS_VALUE_TO_UINT(value) ((value) - FUS_VALUE_INT)
#define FUS_UINT_TO_INT(u) ((signed int)(u) - FUS_INT_ZERO)
#define FUS_VALUE_TO_INT(value) FUS_UINT_TO_INT(FUS_VALUE_TO_UINT(value))
#define FUS_VALUE_FROM_BOX_I(box_i) ((box_i) + FUS_VALUE_BOX)
#define FUS_VALUE_FROM_UINT(u) ((u) + FUS_VALUE_INT)
#define FUS_UINT_FROM_INT(i) ((unsigned int)(i) + FUS_INT_ZERO)
#define FUS_VALUE_FROM_INT(i) FUS_VALUE_FROM_UINT(FUS_UINT_FROM_INT(i))

/* Like a NULL pointer in C, an index of NONE is used to return
memory allocation errors etc.
This should be fine so long as the various FUS_*_MAX constants are
all less than FUS_INDEX_NONE. */
#define FUS_INDEX_NONE FUS_INT_UINT_MAX

/* FRAMELET TYPES */
#define FUS_FRAMELET_TYPE_IF
#define FUS_FRAMELET_TYPE_DO
/* etc... */

/* LOW-LEVEL BOOL */
/* We could just include <stdbool.h>, but if we're gonna try to avoid
standard libs, we might as well go all the way.
But we could also do this: typedef fus_bool_t _Bool; */
typedef unsigned int fus_bool_t;
#define fus_true 1
#define fus_false 0
#define fus_nullptr 0

typedef unsigned int fus_basetype_t;
typedef unsigned int fus_value_t;
typedef unsigned int fus_index_t;
typedef unsigned int fus_len_t;
typedef unsigned int fus_refcount_t;
typedef unsigned int fus_errcode_t;
typedef unsigned int fus_framelet_type_t;

typedef int fus_int_t;

/* Boxed values live in... boxes, of course */
typedef struct fus_box {
    fus_basetype_t basetype;
    fus_refcount_t refcount;
    union {
        struct fus_sym {
            fus_index_t str_i; /* index of boxed str */
        } sym;
        struct fus_arr {
            fus_index_t data_i; /* index in vm->values */
            fus_len_t data_len; /* number of vm->values */
            fus_len_t elems_len; /* number of elems */
            fus_len_t elem_size; /* size of an elem in bytes */
        } arr;
        struct fus_obj {
            fus_index_t keys_i; /* index of boxed arr */
            fus_index_t vals_i; /* index of boxed arr */
        } obj;
        struct fus_fun {
            /* This struct is way too big for this union...
            Maybe we should store this stuff in data?.. */
            fus_len_t args_in;
            fus_len_t args_out;
            fus_index_t sig;
                /* signature, e.g. (arr maybe(int) -> maybe(int)) */
            fus_index_t code_i; /* index of boxed arr */
            fus_index_t module_i;
                /* index of module where this fun was defined */
        } fun;
    } u;
} fus_box_t;

typedef struct fus_sym {
    fus_index_t str_i; /* index of str box */
} fus_sym_t;

typedef struct fus_var {
    fus_index_t sym_i;
    fus_value_t value;
} fus_var_t;

typedef struct fus_framelet {
    fus_framelet_type_t type;
    fus_index_t code_i;
        /* index of code's arr box */
    fus_index_t inst_i;
        /* index of instruction within code */
} fus_framelet_t;

typedef struct fus_frame {
    fus_len_t stack_len;
    fus_len_t vars_len;
    fus_len_t framelets_len;
    fus_value_t stack[FUS_STACK_MAX];
    fus_var_t vars[FUS_VARS_MAX];
    fus_framelet_t framelets[FUS_FRAMELETS_MAX];
} fus_frame_t;

typedef struct fus_vm {
    fus_errcode_t errcode;
    fus_len_t syms_len;
    fus_len_t boxes_len;
    fus_len_t values_len;
    fus_len_t frames_len;
    fus_sym_t syms[FUS_SYMS_MAX];
    fus_box_t boxes[FUS_BOXES_MAX];
    fus_value_t values[FUS_VALUES_MAX];
    fus_frame_t frames[FUS_FRAMES_MAX];
} fus_vm_t;


