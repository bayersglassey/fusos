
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

#define FUS_INT_REAL_MAX (UINT_MAX - FUS_VALUE_INT)
#define FUS_INT_ZERO (FUS_INT_REAL_MAX / 2)
#define FUS_INT_MIN (-FUS_INT_ZERO)
#define FUS_INT_MAX (FUS_INT_REAL_MAX - FUS_INT_ZERO)

#define FUS_GET_SYM_I(value) ((value) - FUS_VALUE_SYM)
#define FUS_GET_BOX_I(value) ((value) - FUS_VALUE_BOX)
#define FUS_GET_INT(value) ((value) - FUS_VALUE_INT)


typedef unsigned int fus_int_t;
typedef unsigned int fus_type_t;
typedef unsigned int fus_value_t;
typedef unsigned int fus_index_t;
typedef unsigned int fus_len_t;
typedef unsigned int fus_refcount_t;

struct fus_box {
    fus_type_t type;
    fus_refcount_t refcount;
    fus_index_t live_i; /* index of the "live" version of this box */
};



fus_index_t fus_get_box_i(fus_value_t value);
fus_box_t *fus_get_box(fus_vm_t *vm, fus_value_t value);
fus_type_t fus_get_type(fus_vm_t *vm, fus_value_t value);
