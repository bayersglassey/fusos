

struct fus_sym {
    char *name;
};

struct fus_var {
    fus_index_t sym_i;
    fus_value_t value;
};

struct fus_framelet {
    int dummy;
};

struct fus_frame {
    fus_len_t stack_len;
    fus_len_t vars_len;
    fus_len_t codestack_len;
    fus_value_t stack[FUS_STACK_MAX];
    fus_var_t vars[FUS_VARS_MAX];
    fus_framelet_t framelets[FUS_FRAMELETS_MAX];
};

struct fus_vm {
    fus_len_t syms_len;
    fus_len_t boxes_len;
    fus_len_t frames_len;
    fus_sym_t syms[FUS_SYMS_MAX];
    fus_box_t boxes[FUS_BOXES_MAX];
    fus_frame_t frames[FUS_FRAMES_MAX];
};

