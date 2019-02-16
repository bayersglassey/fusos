
#define FUS_SYMS_MAX 1024
#define FUS_BOXES_MAX (1024 * 1024)
#define FUS_FRAMES_MAX 256
#define FUS_STACK_MAX 16
#define FUS_VARS_MAX 16
#define FUS_FRAMELETS_MAX 16

#define FUS_NULL  0
#define FUS_BOOL  1
#define FUS_INT   2
#define FUS_SYM   3
#define FUS_STR   4
#define FUS_ARR   5
#define FUS_OBJ   6
#define FUS_FUN   7

#define FUS_VALUE_NULL 0
#define FUS_VALUE_T    1
#define FUS_VALUE_F    2
#define FUS_VALUE_SYM  3
#define FUS_VALUE_BOX  (FUS_VALUE_SYM + FUS_SYMS_MAX)
#define FUS_VALUE_INT  (FUS_VALUE_BOX + FUS_BOXES_MAX)

#define FUS_BOX_I(value) ((value) - FUS_VALUE_BOX)


typedef unsigned int fus_type_t;
typedef unsigned int fus_value_t;
typedef unsigned int fus_index_t;
typedef unsigned int fus_len_t;
typedef unsigned int fus_refcount_t;


typedef struct fus_sym {
    char *name;
} fus_sym_t;

typedef struct fus_box {
    fus_type_t type;
    fus_refcount_t refcount;
    fus_index_t live_i; /* index of the "live" version of this box */
} fus_box_t;

typedef struct fus_var {
    fus_index_t sym_i;
    fus_value_t value;
} fus_var_t;

typedef struct fus_framelet {
    int dummy;
} fus_framelet_t;

typedef struct fus_frame {
    fus_len_t stack_len;
    fus_len_t vars_len;
    fus_len_t codestack_len;
    fus_value_t stack[FUS_STACK_MAX];
    fus_var_t vars[FUS_VARS_MAX];
    fus_framelet_t framelets[FUS_FRAMELETS_MAX];
} fus_frame_t;

typedef struct fus_vm {
    fus_len_t syms_len;
    fus_len_t boxes_len;
    fus_len_t frames_len;
    fus_sym_t syms[FUS_SYMS_MAX];
    fus_box_t boxes[FUS_BOXES_MAX];
    fus_frame_t frames[FUS_FRAMES_MAX];
} fus_vm_t;



fus_index_t fus_get_box_i(fus_value_t value);
fus_box_t *fus_get_box(fus_vm_t *vm, fus_value_t value);
fus_type_t fus_get_type(fus_vm_t *vm, fus_value_t value);
